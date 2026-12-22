/* exec.c — is-kontrollu pipeline calistirma (M19.3b, M19.3a'yi genisletir).
 *
 * Her pipeline bir surec grubu olur (ilk cocuk grup lideridir). Etkilesimli
 * olarak, on-plan grubu tcsetpgrp ile terminale verilir; boylece Ctrl-C/Ctrl-Z
 * alir; is durunca ya da bitince shell terminali geri alir. Arka plan ve durmus
 * isler is tablosunda izlenir. setpgid, bir yaristan kacinmak icin HEM ebeveynde
 * HEM cocukta cagrilir.
 *
 * [PLATFORM: POSIX] Not: tcsetpgrp / terminal devri bir kontrol eden terminal
 * ister; batch modda (tty yok) atlanir - background/jobs/fg/bg yine SIGCONT/
 * SIGSTOP ile calisir (non-interactive testlerde de kosar). M19.3b Bolum 5. */
#define _POSIX_C_SOURCE 200809L
#include "exec.h"
#include "builtins.h"
#include "signals.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>

static int g_shell_terminal = -1;
static int g_interactive    = 0;
static pid_t g_shell_pgid   = 0;

void exec_init(int shell_terminal, int interactive)
{
    g_shell_terminal = shell_terminal;
    g_interactive    = interactive;
    g_shell_pgid     = getpgrp();
}

static int apply_redirs(const struct command *c)
{
    if (c->infile != NULL) {
        int fd = open(c->infile, O_RDONLY);
        if (fd < 0) { perror(c->infile); return -1; }
        if (dup2(fd, STDIN_FILENO) < 0) { perror("dup2"); close(fd); return -1; }
        close(fd);
    }
    if (c->outfile != NULL) {
        int flags = O_WRONLY | O_CREAT | (c->append ? O_APPEND : O_TRUNC);
        int fd = open(c->outfile, flags, 0644);
        if (fd < 0) { perror(c->outfile); return -1; }
        if (dup2(fd, STDOUT_FILENO) < 0) { perror("dup2"); close(fd); return -1; }
        close(fd);
    }
    return 0;
}

static int status_to_code(int status)
{
    if (WIFEXITED(status))   { return WEXITSTATUS(status); }
    if (WIFSIGNALED(status)) { return 128 + WTERMSIG(status); }
    return 1;
}

/* 'pgid' surec grubunun (npids uye) bitmesini veya durmasini bekle.
 * Is durduysa (hala canli) 1, tumuyle bittiyse 0 doner; *last son asamanin
 * cikis kodunu tasir. reaped/nreaped NULL degilse stop oncesi cikan PID'ler
 * kaydedilir ki yeni is eklenirken nleft dogru azaltilabilsin. */
static int wait_for_pgid(pid_t pgid, const pid_t *pids, int npids, int *last,
                         pid_t *reaped, int *nreaped)
{
    int remaining = npids;
    *last = 0;
    if (nreaped != NULL) { *nreaped = 0; }
    while (remaining > 0) {
        int   st = 0;
        pid_t w = waitpid(-pgid, &st, WUNTRACED);
        if (w < 0) {
            if (errno == EINTR) { continue; }
            break;
        }
        if (WIFSTOPPED(st)) {
            job_note_stop(w);
            return 1;                    /* tum grup durdu */
        }
        job_note_exit(w);
        if (reaped != NULL && nreaped != NULL && *nreaped < npids) {
            reaped[(*nreaped)++] = w;
        }
        if (w == pids[npids - 1]) { *last = status_to_code(st); }
        remaining--;
    }
    return 0;
}

/* Tek bir builtin'i shell icinde calistir; yonlendirmeyi save/restore ile onurlandir. */
static int run_builtin_redirected(const struct command *c,
                                  int *should_exit, int *exit_code)
{
    int has_redir = (c->infile != NULL || c->outfile != NULL);
    int saved_in = -1, saved_out = -1;
    if (has_redir) {
        saved_in  = dup(STDIN_FILENO);
        saved_out = dup(STDOUT_FILENO);
        if (saved_in < 0 || saved_out < 0 || apply_redirs(c) < 0) {
            if (saved_in >= 0)  { close(saved_in); }
            if (saved_out >= 0) { close(saved_out); }
            return 1;
        }
    }
    int code = run_builtin(c, should_exit, exit_code);
    if (has_redir) {
        fflush(stdout);
        dup2(saved_in, STDIN_FILENO);
        dup2(saved_out, STDOUT_FILENO);
        close(saved_in);
        close(saved_out);
    }
    return code;
}

int exec_pipeline(struct pipeline *pl, const char *cmdline,
                  int *should_exit, int *exit_code)
{
    *should_exit = 0;
    *exit_code = 0;
    if (pl->ncmds == 0) {
        return 0;
    }
    if (pl->ncmds == 1 && is_builtin(pl->cmds[0].argv[0])) {
        return run_builtin_redirected(&pl->cmds[0], should_exit, exit_code);
    }

    int   prev_read = -1;
    pid_t pgid = 0;                       /* lider bilinene kadar 0 */
    pid_t pids[MSH_MAX_CMDS];
    int   npids = 0;

    for (int i = 0; i < pl->ncmds; i++) {
        int pipefd[2] = { -1, -1 };
        if (i < pl->ncmds - 1) {
            if (pipe(pipefd) < 0) {
                perror("pipe");
                if (prev_read != -1) { close(prev_read); }
                for (int k = 0; k < npids; k++) { kill(pids[k], SIGTERM); }
                for (int k = 0; k < npids; k++) {
                    int st = 0;
                    while (waitpid(pids[k], &st, 0) < 0 && errno == EINTR) {}
                }
                return 1;
            }
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            if (prev_read != -1) { close(prev_read); }
            if (pipefd[0] != -1) { close(pipefd[0]); }
            if (pipefd[1] != -1) { close(pipefd[1]); }
            for (int k = 0; k < npids; k++) { kill(pids[k], SIGTERM); }
            for (int k = 0; k < npids; k++) {
                int st = 0;
                while (waitpid(pids[k], &st, 0) < 0 && errno == EINTR) {}
            }
            return 1;
        }

        if (pid == 0) {
            /* cocuk: isin surec grubuna katil (yaris-guvenli: her ikisinde de set). */
            pid_t self = getpid();
            setpgid(self, pgid == 0 ? self : pgid);
            install_child_signals();      /* Ctrl-C/Ctrl-Z icin SIG_DFL'yi geri getir */

            if (prev_read != -1) { dup2(prev_read, STDIN_FILENO); close(prev_read); }
            if (pipefd[1] != -1) { dup2(pipefd[1], STDOUT_FILENO); close(pipefd[1]); }
            if (pipefd[0] != -1) { close(pipefd[0]); }
            if (apply_redirs(&pl->cmds[i]) < 0) { _exit(126); }

            execvp(pl->cmds[i].argv[0], pl->cmds[i].argv);
            fprintf(stderr, "msh: %s: %s\n",
                    pl->cmds[i].argv[0], strerror(errno));
            _exit(127);
        }

        /* ebeveyn: grubu kullanmadan once var olsun diye setpgid'i yansit. */
        if (pgid == 0) { pgid = pid; }
        setpgid(pid, pgid);

        if (prev_read != -1) { close(prev_read); }
        if (pipefd[1] != -1) { close(pipefd[1]); }
        prev_read = pipefd[0];
        pids[npids++] = pid;
    }
    if (prev_read != -1) { close(prev_read); }

    if (pl->background) {
        struct job *j = job_add(pgid, pids, npids, cmdline, 1);
        if (j != NULL) { printf("[%d] %d\n", j->id, (int)pgid); }
        return 0;
    }

    /* On-plan: terminali devret (yalnizca etkilesimli), bekle, geri al. */
    if (g_interactive) { tcsetpgrp(g_shell_terminal, pgid); }
    int last = 0;
    pid_t reaped[MSH_MAX_CMDS];
    int nreaped = 0;
    int stopped = wait_for_pgid(pgid, pids, npids, &last, reaped, &nreaped);
    if (g_interactive) { tcsetpgrp(g_shell_terminal, g_shell_pgid); }

    if (stopped) {
        struct job *j = job_add(pgid, pids, npids, cmdline, 0);
        if (j != NULL) {
            /* Grup durmadan once cikmis asamalarin sayisini dus. */
            for (int k = 0; k < nreaped; k++) {
                job_note_exit(reaped[k]);
            }
            j->state = JOB_STOPPED;
            printf("\n[%d]+ Stopped %s\n", j->id, cmdline);
        }
        return 148;                       /* 128 + SIGTSTP(20) */
    }
    *exit_code = last;
    return last;
}

int shell_fg_job(struct job *j)
{
    if (j == NULL) { fprintf(stderr, "fg: no such job\n"); return 1; }
    printf("%s\n", j->cmd);
    if (g_interactive) { tcsetpgrp(g_shell_terminal, j->pgid); }
    if (j->state == JOB_STOPPED) {
        kill(-j->pgid, SIGCONT);
        j->state = JOB_RUNNING;
    }
    int last = 0;
    int stopped = wait_for_pgid(j->pgid, j->pids, j->npids, &last, NULL, NULL);
    if (g_interactive) { tcsetpgrp(g_shell_terminal, g_shell_pgid); }
    if (stopped) {
        j->state = JOB_STOPPED;
        printf("\n[%d]+ Stopped %s\n", j->id, j->cmd);
        return 148;
    }
    job_remove(j);
    return last;
}

int shell_bg_job(struct job *j)
{
    if (j == NULL) { fprintf(stderr, "bg: no such job\n"); return 1; }
    if (j->state == JOB_STOPPED) {
        kill(-j->pgid, SIGCONT);
        j->state = JOB_RUNNING;
    }
    j->background = 1;
    printf("[%d] %s &\n", j->id, j->cmd);
    return 0;
}
