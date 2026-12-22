/* jobs.h — msh is tablosu. Bir "is" (job) bir pipeline = bir surec grubudur
 * (pgid). Shell arka plan ve durmus isleri burada izler; tamamlanana kadar
 * calisan on-plan isleri saklanmaz (senkron biterler). M13.1 (surec gruplari)
 * ve M13.2 (SIGCHLD durum degisimleri) koprusu. M19.3b Bolum 5. [PLATFORM: POSIX] */
#ifndef MSH_JOBS_H
#define MSH_JOBS_H

#include <sys/types.h>
#include "parser.h"          /* MSH_MAX_CMDS */

enum job_state { JOB_RUNNING, JOB_STOPPED, JOB_DONE };

struct job {
    int            id;                    /* is numarasi, 1.. (%id)          */
    pid_t          pgid;                  /* isin surec-grubu id'si          */
    pid_t          pids[MSH_MAX_CMDS];    /* uye pid'ler                     */
    int            npids;
    int            nleft;                 /* henuz cikmamis pid'ler          */
    enum job_state state;
    int            background;            /* '&' ile ya da bg'lenmis         */
    char           cmd[256];              /* `jobs` icin komut satiri        */
    int            used;                  /* slot kullanimda                 */
};

void        jobs_init(void);
/* Yeni bir is kaydet; onu (taze bir id ile) doner, ya da tablo doluysa NULL. */
struct job *job_add(pid_t pgid, const pid_t *pids, int npids,
                    const char *cmd, int background);
struct job *job_find_by_id(int id);
struct job *job_find_by_pgid(pid_t pgid);
/* DONE olmayan en yeni is (argumansiz `fg`/`bg`'nin hedefi). */
struct job *job_current(void);

/* Bir waitpid() durumunun (ya da note_* primitiflerinin) surukledigi gecisler. */
void job_update(pid_t pid, int status);
void job_note_exit(pid_t pid);
void job_note_stop(pid_t pid);
void job_note_cont(pid_t pid);

void job_remove(struct job *j);
void jobs_print(void);                    /* `jobs` builtin'i               */
/* Biten arka plan islerini raporla+kaldir; prompt'ta cagir. */
void jobs_reap_report(void);
int  jobs_count(void);

#endif /* MSH_JOBS_H */
