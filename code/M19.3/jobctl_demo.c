/* jobctl_demo.c — fg/bg'nin arkasindaki STOP/CONT mekanizmasi, izole halde.
 *
 * Bu, msh'in is kontrolunun dayandigi mekanizmadir; bir terminal OLMADAN
 * gosterilir (non-interactive ortamda da calisabilir): bir cocuk kendini SIGSTOP
 * ile durdurur; ebeveyn durusu waitpid(WUNTRACED) ile tespit eder, SIGCONT ile
 * surdurur, devami waitpid(WCONTINUED) ile gozler ve sonunda cikisi toplar.
 * Etkilesimli olarak Ctrl-Z, SIGTSTP (bir durus) gonderir ve `bg`/`fg` SIGCONT
 * gonderir - ayni durum makinesi. M19.3b Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <errno.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        /* cocuk */
        printf("child : running, stopping myself with SIGSTOP\n");
        fflush(stdout);
        raise(SIGSTOP);                       /* -> ebeveyn WIFSTOPPED gorur */
        printf("child : continued, doing a little work then exiting\n");
        fflush(stdout);
        struct timespec ts = { .tv_sec = 0, .tv_nsec = 50 * 1000 * 1000 };
        nanosleep(&ts, NULL);                 /* ebeveyn CONTINUED'i gozlesin */
        _exit(0);
    }

    /* ebeveyn: cocugu her durum degisikligi boyunca izle */
    int done = 0;
    while (!done) {
        int   st;
        pid_t w = waitpid(pid, &st, WUNTRACED | WCONTINUED);
        if (w < 0) {
            if (errno == EINTR) { continue; }
            perror("waitpid");
            return 1;
        }
        if (WIFSTOPPED(st)) {
            printf("parent: child STOPPED (sig %d) -> sending SIGCONT\n",
                   WSTOPSIG(st));
            kill(pid, SIGCONT);
        } else if (WIFCONTINUED(st)) {
            printf("parent: child CONTINUED\n");
        } else if (WIFEXITED(st)) {
            printf("parent: child EXITED (code %d)\n", WEXITSTATUS(st));
            done = 1;
        } else if (WIFSIGNALED(st)) {
            printf("parent: child KILLED (sig %d)\n", WTERMSIG(st));
            done = 1;
        }
    }
    printf("jobctl demo: OK\n");
    return 0;
}
