/* log.h - M10 Bolum 11 mini-projesi: modulun fikirlerini birlestiren
 * production bir logging header'i - variadic makrolar [C99], __FILE__/__LINE__,
 * do{}while(0) tek-ifade sarmalama ve #if seviye filtreleme (boylece devre-disi
 * seviyeler HICBIR SEYE derlenir, sifir runtime maliyeti). Format string,
 * __VA_ARGS__'in icine katilir, boylece asla bos degildir -> GNU ', ##'
 * uzantisi gerekmez, -Wpedantic ile katiyen ISO C kalir.
 * M10 Bolum 11. [C99 variadic makrolar] */
#ifndef M10_LOG_H
#define M10_LOG_H

#include <stdio.h>

#define LOG_LEVEL_NONE  0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_INFO  2
#define LOG_LEVEL_DEBUG 3

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO        /* derleme-zamani esigi */
#endif

/* '...' her zaman en azindan format string'i tasir, boylece __VA_ARGS__ asla
 * bos olmaz (trailing-comma problemi GNU uzantilari olmadan onlenir). */
#define LOG_AT(level, tag, ...)                                       \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            fprintf(stderr, "[%s] %s:%d: ", (tag), __FILE__, __LINE__); \
            fprintf(stderr, __VA_ARGS__);                            \
            fputc('\n', stderr);                                     \
        }                                                            \
    } while (0)

#define LOG_ERROR(...) LOG_AT(LOG_LEVEL_ERROR, "ERROR", __VA_ARGS__)
#define LOG_INFO(...)  LOG_AT(LOG_LEVEL_INFO,  "INFO",  __VA_ARGS__)
#define LOG_DEBUG(...) LOG_AT(LOG_LEVEL_DEBUG, "DEBUG", __VA_ARGS__)

#endif /* M10_LOG_H */
