/* sandbox_runner.c — Sv4: guvenilmez bir is yukunu seccomp izin-listesi altinda calistir.
 *
 * Yeniden-kullanilabilir desen (tarayicilar, CTF jail'leri, systemd
 * SystemCallFilter=):
 *   fork -> cocuk: PR_SET_NO_NEW_PRIVS -> minimal bir izin-listesi kur ->
 *   is yukunu calistir. Listedeki disindaki her syscall -> SIGSYS kill. Ebeveyn
 *   her is yukunun kaderini raporlar; boylece bir kotu is yuku bizi dusuremez.
 *
 * Iki is yuku siniri gosterir:
 *   good_workload: yalnizca write()  -> tamamlanir
 *   bad_workload : getpid() cagirir  -> engellenir -> SIGSYS
 *
 * Build: gcc -O2 sandbox_runner.c   [PLATFORM: Linux]
 * ETIK Bolum 12: benign, yerel, crash-safe. */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <linux/seccomp.h>
#include <linux/filter.h>
#include <linux/audit.h>
#include <sys/syscall.h>
#include <stddef.h>

#ifndef SECCOMP_RET_KILL_PROCESS
#define SECCOMP_RET_KILL_PROCESS 0x80000000U
#endif

/* Minimal izin-listesi: write, exit, exit_group. Diger her sey -> KILL. */
static int lock_down(void)
{
    struct sock_filter code[] = {
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS, (uint32_t)offsetof(struct seccomp_data, nr)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_write,      3, 0),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_exit_group, 2, 0),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_exit,       1, 0),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    struct sock_fprog prog = {
        .len = (unsigned short)(sizeof code / sizeof code[0]),
        .filter = code,
    };
    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) < 0) return -1;
    if (prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &prog) < 0) return -1;
    return 0;
}

static void good_workload(void)
{
    const char *m = "  [workload] wrote output (allowed syscall)\n";
    if (write(STDOUT_FILENO, m, strlen(m)) < 0) _exit(3);
}

static void bad_workload(void)
{
    const char *m = "  [workload] about to call a blocked syscall...\n";
    if (write(STDOUT_FILENO, m, strlen(m)) < 0) _exit(3);
    getpid();                          /* izin-listesinde degil -> SIGSYS */
    const char *b = "  [workload] REACHED past getpid (sandbox failed!)\n";
    if (write(STDOUT_FILENO, b, strlen(b)) < 0) _exit(3);
}

static void run_sandboxed(const char *name, void (*workload)(void))
{
    pid_t pid = fork();
    if (pid == 0) {
        if (lock_down() < 0) _exit(2);
        workload();
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    if (WIFSIGNALED(st))
        printf("%-6s: killed by signal %d (%s)\n", name, WTERMSIG(st),
               WTERMSIG(st) == SIGSYS ? "SIGSYS — syscall blocked" : "other");
    else
        printf("%-6s: exited %d (completed inside sandbox)\n", name, WEXITSTATUS(st));
}

int main(void)
{
    run_sandboxed("good", good_workload);
    run_sandboxed("bad",  bad_workload);
    return 0;
}
