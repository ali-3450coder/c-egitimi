/* fork_exec_wait.c - temel "bir program calistir" deseni, her shell'in kalbi:
 * fork() ile bir cocuk olustur, execvp() cocugun imajini yeni bir programla
 * degistirir, ebeveyn de onu waitpid()'ler ve exit status'unu cozer. exec yalnizca
 * BASARISIZ olursa doner (aksi halde cagiran imaj yok olur). M13.1. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        char *argv[] = { "echo", "hello from exec", NULL };
        execvp("echo", argv);           /* PATH'te arar; bu imaji degistirir */
        perror("execvp");               /* YALNIZCA exec basarisiz olursa ulasilir */
        _exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return 1; }

    if (WIFEXITED(status))
        printf("child exited normally, status=%d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("child killed by signal %d\n", WTERMSIG(status));
    return 0;
}
