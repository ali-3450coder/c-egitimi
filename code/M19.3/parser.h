/* parser.h — msh: bir komut satirini, yonlendirmeler ve istege bagli sondaki '&'
 * ile bir komut pipeline'ina ayristirir. Token dizeleri cagiranin sagladigi bir
 * arena'ya (memkit, M19.1) kopyalanir; boylece bir satirin tum ayristirmasi tek
 * bir arena_reset() ile free edilir. M19.3a Bolum 5. [PLATFORM: tasinabilir ISO C17] */
#ifndef MSH_PARSER_H
#define MSH_PARSER_H

#include "arena.h"

#define MSH_MAX_ARGS 64
#define MSH_MAX_CMDS 16

/* Tek bir basit komut: argv + en fazla bir giris ve bir cikis yonlendirmesi. */
struct command {
    char *argv[MSH_MAX_ARGS + 1];   /* execvp icin NULL-sonlandirmali        */
    int   argc;
    char *infile;                   /* '<' hedefi, ya da NULL               */
    char *outfile;                  /* '>' / '>>' hedefi, ya da NULL        */
    int   append;                   /* '>>' ise 1 (O_APPEND), degilse 0     */
};

/* Bir pipeline: cmds[0] | cmds[1] | ... , istege bagli olarak arka planda. */
struct pipeline {
    struct command cmds[MSH_MAX_CMDS];
    int   ncmds;                    /* 0 "bos satir, yapacak sey yok" demek */
    int   background;               /* sondaki '&'                          */
};

/* 'line'i 'pl'ye ayristir; token dizeleri arena 'a'ya kopyalanir. Basaride 0
 * (bos satir icin pl->ncmds==0), ya da sozdizimi hatasinda -1 (mesaj stderr'e).
 * 'line' salt-okunurdur; icine hicbir sey geri yazilmaz. */
int parse_line(const char *line, struct pipeline *pl, struct arena *a);

#endif /* MSH_PARSER_H */
