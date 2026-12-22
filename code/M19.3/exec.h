/* exec.h - bir pipeline'i is-kontrollu bir JOB (surec grubu) olarak calistirir.
 * Her pipeline'in cocuklari tek bir pgid'i paylasir; on-plandaki is (yalnizca
 * etkilesimli modda) tcsetpgrp ile terminale verilir. M13.1 (fork/exec, setpgid),
 * M09 (pipe/dup2), M19.3b (is kontrolu) koprusu. [PLATFORM: POSIX] */
#ifndef MSH_EXEC_H
#define MSH_EXEC_H

#include "parser.h"
#include "jobs.h"

/* Shell'in kontrol eden terminal fd'sini ve etkilesimli olup olmadigini kaydet. */
void exec_init(int shell_terminal, int interactive);

/* 'pl'yi calistir (metni 'cmdline', is tablosu icin saklanir). Son asamanin cikis
 * kodunu dondurur. Tek bir builtin shell icinde calisir ve *should_exit'i
 * ayarlayabilir; *exit_code onun durumunu tasir. */
int exec_pipeline(struct pipeline *pl, const char *cmdline,
                  int *should_exit, int *exit_code);

/* Bir isi on-planda (fg) ya da arka planda (bg) surdur. */
int shell_fg_job(struct job *j);
int shell_bg_job(struct job *j);

#endif /* MSH_EXEC_H */
