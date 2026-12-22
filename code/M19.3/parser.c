/* parser.c — msh icin tek-gecisli bir tokenizer + pipeline ayristirici.
 *
 * Gramer (M19.3a alt-kumesi; henuz quoting/globbing/degisken genisletme yok):
 *   line     := pipeline [ '&' ]
 *   pipeline := command ( '|' command )*
 *   command  := ( WORD | '<' WORD | '>' WORD | '>>' WORD )+
 * WORD'ler ve operatorler bosluklarla ayrilabilir ya da bitisik yazilabilir
 * (a>b). Token metni arena'ya kopyalanir; boylece 'line' asla degistirilmez. M19.3a Bolum 5. */
#include "parser.h"
#include <stdio.h>
#include <string.h>

/* Bir WORD'u bitiren karakter: bosluk ya da bir shell operatoru. */
static int is_delim(char c)
{
    return c == '\0' || c == ' ' || c == '\t' ||
           c == '|'  || c == '<' || c == '>' || c == '&';
}

/* [s, s+n)'yi arena'ya NUL-sonlandirmali bir dize olarak kopyala. Arena doluysa NULL. */
static char *arena_strndup(struct arena *a, const char *s, size_t n)
{
    char *d = arena_alloc(a, n + 1, 1);
    if (d != NULL) {
        memcpy(d, s, n);
        d[n] = '\0';
    }
    return d;
}

int parse_line(const char *line, struct pipeline *pl, struct arena *a)
{
    memset(pl, 0, sizeof *pl);
    pl->ncmds = 1;
    struct command *c = &pl->cmds[0];

    enum { R_NONE, R_IN, R_OUT, R_APP } redir = R_NONE;
    const char *p = line;

    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') { p++; continue; }

        if (*p == '|') {
            if (redir != R_NONE || c->argc == 0) {
                fprintf(stderr, "msh: syntax error near '|'\n");
                return -1;
            }
            if (pl->ncmds >= MSH_MAX_CMDS) {
                fprintf(stderr, "msh: too many pipeline stages\n");
                return -1;
            }
            c->argv[c->argc] = NULL;
            c = &pl->cmds[pl->ncmds++];
            p++;
            continue;
        }
        if (*p == '<') { redir = R_IN;  p++; continue; }
        if (*p == '>') {
            if (p[1] == '>') { redir = R_APP; p += 2; }
            else             { redir = R_OUT; p += 1; }
            continue;
        }
        if (*p == '&') {
            pl->background = 1;
            p++;
            while (*p == ' ' || *p == '\t') { p++; }
            if (*p != '\0') {
                fprintf(stderr, "msh: '&' must be the last token\n");
                return -1;
            }
            break;
        }

        /* bir WORD */
        const char *start = p;
        while (!is_delim(*p)) { p++; }
        char *tok = arena_strndup(a, start, (size_t)(p - start));
        if (tok == NULL) {
            fprintf(stderr, "msh: line too long (arena exhausted)\n");
            return -1;
        }
        if (redir == R_IN)       { c->infile  = tok; redir = R_NONE; }
        else if (redir == R_OUT) { c->outfile = tok; c->append = 0; redir = R_NONE; }
        else if (redir == R_APP) { c->outfile = tok; c->append = 1; redir = R_NONE; }
        else {
            if (c->argc >= MSH_MAX_ARGS) {
                fprintf(stderr, "msh: too many arguments\n");
                return -1;
            }
            c->argv[c->argc++] = tok;
        }
    }

    if (redir != R_NONE) {
        fprintf(stderr, "msh: syntax error: expected filename after redirection\n");
        return -1;
    }
    c->argv[c->argc] = NULL;

    /* Gercekten bos satir: calistiracak bir sey yok. */
    if (pl->ncmds == 1 && c->argc == 0 &&
        c->infile == NULL && c->outfile == NULL && pl->background == 0) {
        pl->ncmds = 0;
        return 0;
    }
    /* Her pipeline asamasinin bir komut sozcugu olmali. */
    for (int i = 0; i < pl->ncmds; i++) {
        if (pl->cmds[i].argc == 0) {
            fprintf(stderr, "msh: syntax error: empty command\n");
            return -1;
        }
    }
    return 0;
}
