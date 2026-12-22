/* builtins.h - msh shell builtin'leri. Bir builtin SHELL surecinde calisir: cd/exit
 * shell'i degistirir veya bitirir (M13.1); jobs/fg/bg (M19.3b) is tablosunu ve
 * terminali yonetir - bunlara yalnizca shell sahiptir. M19.3 Bolum 5. [PLATFORM: POSIX] */
#ifndef MSH_BUILTINS_H
#define MSH_BUILTINS_H

#include "parser.h"

/* argv[0] bir shell builtin'i mi (cd / pwd / exit / jobs / fg / bg)? */
int is_builtin(const char *cmd);

/* Builtin'i calistir. Cikis kodunu dondurur. Eger 'exit' ise *should_exit=1
 * yapar ve *exit_code'u istenen duruma ayarlar. */
int run_builtin(const struct command *c, int *should_exit, int *exit_code);

#endif /* MSH_BUILTINS_H */
