/* minish.c - M13.1 Bolum 11 MINI-PROJE: minimal bir shell.
 *
 * read -> tokenize -> fork -> execvp -> waitpid dongusu bir Unix shell'inin tum
 * ozudur ve bu modulu M12.4'e baglar (satiri tokenlestirme). Builtin'ler (cd, exit)
 * bir cocukta degil, shell surecinin KENDISINDE calismali - bir cocuktaki chdir
 * shell'i etkilemezdi. waitpid EINTR-guvenlidir. Deterministik, test edilebilir bir
 * gosterim icin interaktif stdin okumak yerine gomulu bir script calistiriyoruz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            minish.c -o minish
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAXARGS 16

static int tokenize(char *line, char **argv) {
    int n = 0;
    char *save = NULL;
    for (char *p = strtok_r(line, " \t\n", &save); p && n < MAXARGS - 1; p = strtok_r(NULL, " \t\n", &save))
        argv[n++] = p;
    argv[n] = NULL;
    return n;
}

/* Shell'in cikmasini istemek icin -1, aksi halde 0 doner. */
static int run(char **argv, int argc) {
    if (argc == 0) return 0;
    if (strcmp(argv[0], "exit") == 0) return -1;
    if (strcmp(argv[0], "cd") == 0) {                 /* builtin: surec-icinde calismali */
        const char *dir = (argc > 1) ? argv[1] : "/";
        if (chdir(dir) != 0) perror("cd");
        return 0;
    }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 0; }
    if (pid == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "minish: %s: command not found\n", argv[0]);
        _exit(127);
    }
    int st = 0;
    pid_t w;
    while ((w = waitpid(pid, &st, 0)) < 0 && errno == EINTR) { }   /* EINTR-guvenli */
    if (w > 0 && WIFEXITED(st)) printf("[exit %d]\n", WEXITSTATUS(st));
    return 0;
}

int main(void) {
    const char *script[] = {
        "echo hello world", "cd /tmp", "pwd", "false", "nosuchcmd_xyz", "exit",
    };
    for (size_t i = 0; i < sizeof script / sizeof script[0]; i++) {
        char line[128];
        snprintf(line, sizeof line, "%s", script[i]);
        printf("minish$ %s\n", script[i]);
        fflush(stdout);
        char *argv[MAXARGS];
        int argc = tokenize(line, argv);
        if (run(argv, argc) < 0) { printf("[exiting]\n"); break; }
    }
    return 0;
}
