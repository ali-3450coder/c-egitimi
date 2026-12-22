/* jobs.c — is tablosu. Tek global tablo (bir shell'in tam olarak bir tanesi
 * vardir). Durum degisimleri waitpid()'ten gelir: WIFEXITED/SIGNALED -> bir pid
 * gitti; WIFSTOPPED -> is durdu; WIFCONTINUED -> surdu. M19.3b Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include "jobs.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

#define MSH_MAX_JOBS 32

static struct job g_jobs[MSH_MAX_JOBS];
static int        g_next_id;

void jobs_init(void)
{
    memset(g_jobs, 0, sizeof g_jobs);
    g_next_id = 1;
}

struct job *job_add(pid_t pgid, const pid_t *pids, int npids,
                    const char *cmd, int background)
{
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used) {
            struct job *j = &g_jobs[i];
            memset(j, 0, sizeof *j);
            if (npids < 0) { npids = 0; }
            if (npids > MSH_MAX_CMDS) { npids = MSH_MAX_CMDS; }
            j->used       = 1;
            j->id         = g_next_id++;
            j->pgid       = pgid;
            j->npids      = npids;
            j->nleft      = npids;
            j->state      = JOB_RUNNING;
            j->background = background;
            for (int k = 0; k < npids; k++) {
                j->pids[k] = pids[k];
            }
            snprintf(j->cmd, sizeof j->cmd, "%s", cmd);
            return j;
        }
    }
    return NULL;
}

struct job *job_find_by_id(int id)
{
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (g_jobs[i].used && g_jobs[i].id == id) { return &g_jobs[i]; }
    }
    return NULL;
}

struct job *job_find_by_pgid(pid_t pgid)
{
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (g_jobs[i].used && g_jobs[i].pgid == pgid) { return &g_jobs[i]; }
    }
    return NULL;
}

struct job *job_current(void)
{
    struct job *best = NULL;
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (g_jobs[i].used && g_jobs[i].state != JOB_DONE) {
            if (best == NULL || g_jobs[i].id > best->id) { best = &g_jobs[i]; }
        }
    }
    return best;
}

/* 'pid' hangi ise ait? */
static struct job *job_of_pid(pid_t pid)
{
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used) { continue; }
        for (int k = 0; k < g_jobs[i].npids; k++) {
            if (g_jobs[i].pids[k] == pid) { return &g_jobs[i]; }
        }
    }
    return NULL;
}

void job_note_exit(pid_t pid)
{
    struct job *j = job_of_pid(pid);
    if (j == NULL) { return; }
    if (j->nleft > 0) { j->nleft--; }
    if (j->nleft == 0) { j->state = JOB_DONE; }
}

void job_note_stop(pid_t pid)
{
    struct job *j = job_of_pid(pid);
    if (j != NULL) { j->state = JOB_STOPPED; }
}

void job_note_cont(pid_t pid)
{
    struct job *j = job_of_pid(pid);
    if (j != NULL && j->state == JOB_STOPPED) { j->state = JOB_RUNNING; }
}

void job_update(pid_t pid, int status)
{
    if (WIFSTOPPED(status))        { job_note_stop(pid); }
    else if (WIFCONTINUED(status)) { job_note_cont(pid); }
    else if (WIFEXITED(status) || WIFSIGNALED(status)) { job_note_exit(pid); }
}

void job_remove(struct job *j)
{
    if (j != NULL) { j->used = 0; }
}

static const char *state_str(enum job_state s)
{
    switch (s) {
        case JOB_RUNNING: return "Running";
        case JOB_STOPPED: return "Stopped";
        case JOB_DONE:    return "Done";
        default:          return "?";
    }
}

void jobs_print(void)
{
    struct job *cur = job_current();
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used) { continue; }
        char mark = (&g_jobs[i] == cur) ? '+' : ' ';
        printf("[%d]%c %-8s %s\n",
               g_jobs[i].id, mark, state_str(g_jobs[i].state), g_jobs[i].cmd);
    }
}

void jobs_reap_report(void)
{
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (g_jobs[i].used && g_jobs[i].state == JOB_DONE) {
            printf("[%d]  Done     %s\n", g_jobs[i].id, g_jobs[i].cmd);
            g_jobs[i].used = 0;
        }
    }
}

int jobs_count(void)
{
    int n = 0;
    for (int i = 0; i < MSH_MAX_JOBS; i++) {
        if (g_jobs[i].used) { n++; }
    }
    return n;
}
