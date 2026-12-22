/* fork_basic.c - fork() neredeyse birebir ayni bir cocuk surec olusturur. IKI KEZ
 * doner: cocukta 0, ebeveynde cocugun PID'i, basarisizlikta -1. Iki surec de ayni
 * noktadan ayri adres uzaylariyla devam eder (copy-on-write). Tamponlanmis metnin
 * cocukta cift basilmamasi icin fork'tan ONCE stdout'u flush ediyoruz (klasik bir
 * tuzak, Bolum 7). M13.1. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    printf("before fork: pid=%d\n", (int)getpid());
    fflush(stdout);                     /* yoksa cocuk tamponlanmis ciktiyi tekrar basar */

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {                     /* cocuk: fork() 0 dondurdu */
        printf("  child : pid=%d ppid=%d\n", (int)getpid(), (int)getppid());
        fflush(stdout);                 /* _exit stdio'yu flush etmez -> once kendi tamponumuzu flush et (Bolum 7) */
        _exit(0);                       /* _exit: miras alinan tamponlar icin atexit/flush yok */
    }

    printf("parent: pid=%d child=%d\n", (int)getpid(), (int)pid);
    waitpid(pid, NULL, 0);              /* cocugu reap et (zombie'den kacin, Bolum 5) */
    return 0;
}
