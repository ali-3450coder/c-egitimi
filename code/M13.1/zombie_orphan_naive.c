/* zombie_orphan_naive.c - NAIF: cocuklari yonetMEMENIN iki sonucu.
 *  ZOMBIE  : exit etmis ama wait() edilmemis bir cocuk, bir PID tutarak surec
 *            tablosunda <defunct> girdisi (state 'Z') olarak kalir. Yeterince
 *            sizdir, PID'leri tuketirsin (bir DoS, Bolum 8).
 *  ORPHAN  : ebeveyni once cikan bir cocuk yeniden-ebeveynlenir (init/PID 1'e ya da
 *            bir subreaper'a), boylece getppid()'si altindan degisir.
 * Cozum, her cocugu wait() etmektir (fork_basic.c / minish.c). M13.1.
 * [PLATFORM: Linux - /proc okur] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>

static void msleep(long ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

/* /proc/<pid>/stat'tan tek karakterlik state alanini oku. */
static char proc_state(pid_t pid) {
    char path[64];
    snprintf(path, sizeof path, "/proc/%d/stat", (int)pid);
    FILE *f = fopen(path, "r");
    if (!f) return '?';
    char buf[256], state = '?';
    if (fgets(buf, sizeof buf, f)) {
        char *rp = strrchr(buf, ')');         /* comm "(name)" seklinde; state onu izler */
        if (rp && rp[1] == ' ') state = rp[2];
    }
    fclose(f);
    return state;
}

int main(void) {
    /* --- zombie --- */
    pid_t z = fork();
    if (z < 0) { perror("fork"); return 1; }
    if (z == 0) _exit(0);                      /* cocuk hemen cikar */
    msleep(50);                                /* ebeveyn henuz wait etmiyor */
    printf("zombie demo: child %d state = '%c'  ('Z' = zombie/defunct)\n",
           (int)z, proc_state(z));
    waitpid(z, NULL, 0);                       /* reap -> zombie temizlendi */
    printf("            after waitpid: reaped, state now = '%c' (gone)\n",
           proc_state(z));

    /* --- orphan --- */
    fflush(stdout);                            /* fork'tan once flush: cocuk tamponumuzu miras almamali (Bolum 7) */
    pid_t a = fork();
    if (a == 0) {                              /* ortadaki surec */
        pid_t b = fork();
        if (b == 0) {                          /* torun */
            msleep(80);                        /* ebeveynimiz 'a'dan daha uzun yasa */
            printf("orphan demo: grandchild ppid now = %d (re-parented; 'a' exited)\n",
                   (int)getppid());
            fflush(stdout);                /* _exit stdio'yu flush etmez (Bolum 7) */
            _exit(0);
        }
        _exit(0);                              /* 'a' cikar, 'b'yi oksuz birakir */
    }
    waitpid(a, NULL, 0);
    msleep(150);                               /* torunun basmasina izin ver */
    return 0;
}
