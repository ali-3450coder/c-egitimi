/* builtins.c — cd / pwd / exit (M19.3a) + jobs / fg / bg (M19.3b). Hepsi shell
 * surecinde calisir: cd/exit shell'i degistirir; jobs/fg/bg, yalnizca shell'in
 * sahip oldugu is tablosuna ve terminale dokunur. M19.3b Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include "builtins.h"
#include "jobs.h"
#include "exec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int is_builtin(const char *cmd)
{
    return strcmp(cmd, "cd")   == 0 || strcmp(cmd, "pwd") == 0 ||
           strcmp(cmd, "exit") == 0 || strcmp(cmd, "jobs") == 0 ||
           strcmp(cmd, "fg")   == 0 || strcmp(cmd, "bg") == 0;
}

/* Bir is argumanini coz: "%N" ya da "N", ya da atlanmissa mevcut is. */
static struct job *resolve_job(const struct command *c)
{
    if (c->argv[1] == NULL) {
        return job_current();
    }
    const char *s = c->argv[1];
    if (*s == '%') { s++; }
    int id = (int)strtol(s, NULL, 10);
    return job_find_by_id(id);
}

int run_builtin(const struct command *c, int *should_exit, int *exit_code)
{
    const char *cmd = c->argv[0];

    if (strcmp(cmd, "cd") == 0) {
        const char *dir = c->argv[1] ? c->argv[1] : getenv("HOME");
        if (dir == NULL) { fprintf(stderr, "cd: HOME not set\n"); return 1; }
        if (chdir(dir) != 0) {
            fprintf(stderr, "cd: %s: %s\n", dir, strerror(errno));
            return 1;
        }
        return 0;
    }

    if (strcmp(cmd, "pwd") == 0) {
        char buf[4096];
        if (getcwd(buf, sizeof buf) == NULL) { perror("pwd"); return 1; }
        printf("%s\n", buf);
        return 0;
    }

    if (strcmp(cmd, "jobs") == 0) {
        jobs_print();
        return 0;
    }

    if (strcmp(cmd, "fg") == 0) {
        return shell_fg_job(resolve_job(c));
    }

    if (strcmp(cmd, "bg") == 0) {
        return shell_bg_job(resolve_job(c));
    }

    /* exit [code] */
    *should_exit = 1;
    *exit_code = c->argv[1] ? (int)strtol(c->argv[1], NULL, 10) : 0;
    return *exit_code;
}
