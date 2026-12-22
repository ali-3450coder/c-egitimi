/* http.h - ehttp capstone: ARTIMLI (incremental) HTTP/1.1 istek ayristirici +
 * yanit insaci. "Artimli" cunku baytlar bloklamayan bir soket uzerinden keyfi
 * parcalar halinde gelir: http_parse() buyuyen tampon uzerinde tekrar tekrar
 * cagrilir ve istek tamamlanana kadar 0 (daha fazla gerek) doner. M15.1
 * (\r\n\r\n cerceveleme), M12.4 (istek satiri tokenizasyonu) kopruleri. M19.4 Bolum 5.
 * [PLATFORM: ayristirici icin tasinabilir ISO C17; sunucu Linux/epoll] */
#ifndef EHTTP_HTTP_H
#define EHTTP_HTTP_H

#include <stddef.h>

struct http_request {
    char   method[8];        /* GET / HEAD / POST ...                     */
    char   path[256];        /* istek hedefi                              */
    char   version[16];      /* HTTP/1.0 veya HTTP/1.1                     */
    long   content_length;   /* govde uzunlugu, Content-Length yoksa -1   */
    int    keepalive;        /* kalici baglanti mi?                       */
    size_t header_end;       /* "\r\n\r\n" hemen sonrasindaki ofset       */
};

/* buf[0..len) icinde biriken istegi ayristir. Doner:
 *   1  tam istek *req icine ayristirildi
 *   0  daha fazla bayt gerek (henuz baslik sonlandirici yok ya da govde eksik)
 *  -1  bozuk istek satiri                                               */
int http_parse(const char *buf, size_t len, struct http_request *req);

/* out[0..cap) icine bir yanit insa et. head_only ise Content-Length basligi
 * hala blen'i yansitir ama govde baytlari atlanir. Yazilan bayt sayisini doner,
 * sigmayacaksa -1. */
int http_build_response(char *out, size_t cap,
                        int status, const char *reason,
                        const char *ctype, const char *body, size_t blen,
                        int keepalive, int head_only);

#endif /* EHTTP_HTTP_H */
