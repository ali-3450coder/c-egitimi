/* exit_status.c - bir cocugun status kelimesinin ne anlama geldigini cozmek. Bir
 * cocuk iki sekilde biter: exit(N) cagirdi (WIFEXITED dogru, WEXITSTATUS N'i verir)
 * ya da bir sinyalle olduruldu (WIFSIGNALED dogru, WTERMSIG sinyali verir).
 * waitpid()'den gelen status ham exit kodu DEGILDIR - bu makrolari kullanmalisin.
 * M13.1. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

static void child_that_exits(int code) {
    pid_t pid = fork();
    if (pid == 0) _exit(code);
    int st;
    waitpid(pid, &st, 0);
    if (WIFEXITED(st))
        printf("child exit(%d)  -> WIFEXITED, WEXITSTATUS=%d\n", code, WEXITSTATUS(st));
}

int main(void) {
    child_that_exits(0);
    child_that_exits(42);

    pid_t pid = fork();             /* bir sinyalden olen bir cocuk */
    if (pid == 0) { raise(SIGKILL); _exit(0); }   /* _exit calismadan once oldurulur */
    int st;
    waitpid(pid, &st, 0);
    if (WIFSIGNALED(st))
        printf("child killed       -> WIFSIGNALED, WTERMSIG=%d (SIGKILL=%d)\n",
               WTERMSIG(st), SIGKILL);
    return 0;
}
