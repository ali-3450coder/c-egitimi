/* spawn.c - M13.1 Bolum 6 Sv4: saglam bir surec spawner'i ve execvp'nin system()'i
 * neden yendigi.
 *
 * spawn() bir komutu fork + execvp ile eksiksiz bir hata yolu ve EINTR-guvenli bir
 * wait ile calistirir, normalize edilmis bir status doner. Guvenlik noktasi: execvp
 * argv'yi araya HIC shell koymadan yeni programa dogrudan gecirir, boylece bir
 * argumandaki shell metakarakterleri (';', '|', '$(...)') ETKISIZDIR - enjekte
 * edilecek bir sey yoktur. system()/popen() "/bin/sh -c <string>" calistirir ve
 * klasik bir OS command-injection deligidir (CWE-78, Bolum 8).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            spawn.c -o spawn
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>

/* Doner: cocugun exit kodu (0..255), oldurulmusse 128+signal, ya da basarisizlikta -1. */
static int spawn(char *const argv[]) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return -1; }
    if (pid == 0) {
        execvp(argv[0], argv);
        perror("execvp");
        _exit(127);
    }
    int st;
    while (waitpid(pid, &st, 0) < 0) {
        if (errno == EINTR) continue;
        perror("waitpid");
        return -1;
    }
    if (WIFEXITED(st))   return WEXITSTATUS(st);
    if (WIFSIGNALED(st)) return 128 + WTERMSIG(st);
    return -1;
}

int main(void) {
    char *c_true[]  = { "true", NULL };
    char *c_false[] = { "false", NULL };
    /* system("echo hi; rm -rf ...") ile shell rm'yi CALISTIRIRDI. execvp uzerinden
     * bu tum string echo'ya TEK bir literal argumandir - basilir, calistirilmaz. */
    char *c_inject[] = { "echo", "hi; rm -rf /tmp/important", NULL };

    printf("spawn 'true'   -> exit %d\n", spawn(c_true));
    printf("spawn 'false'  -> exit %d\n", spawn(c_false));
    printf("spawn echo with a shell-metachar argument (inert under execvp):\n  ");
    fflush(stdout);
    int e = spawn(c_inject);
    printf("  -> echo exit %d (the ';' and 'rm' were literal text, NOT executed)\n", e);
    return 0;
}
