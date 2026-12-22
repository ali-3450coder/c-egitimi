/* http.c - http.h'deki artimli ayristirici ve yanit insaci.
 *
 * Ayristirici SAF'tir (soket yok), bu yuzden tamamen birim-testlenebilir
 * (test_http.c). "\r\n\r\n" baslik sonlandiricisini bulur, istek satirini
 * tokenize eder ve keep-alive'a karar vermek icin basliklarda Content-Length
 * ile Connection'i tarar (HTTP/1.1 varsayilan kalici, "Connection: close" olmadikca).
 * M19.4 Bolum 5. [PLATFORM: tasinabilir ISO C17; yalniz strncasecmp POSIX] */
#define _POSIX_C_SOURCE 200809L
#include "http.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>

/* [val, end) araliginda sinirli Content-Length ayristirici. Basarida 0, hatada -1. */
static int parse_content_length(const char *val, const char *end, long *out)
{
    while (val < end && (*val == ' ' || *val == '\t')) { val++; }
    while (end > val && (end[-1] == ' ' || end[-1] == '\t')) { end--; }
    if (val >= end || !isdigit((unsigned char)*val)) {
        return -1; /* bos, isaretli veya rakam disi */
    }
    size_t vlen = (size_t)(end - val);
    char clbuf[32];
    if (vlen >= sizeof clbuf) {
        return -1;
    }
    memcpy(clbuf, val, vlen);
    clbuf[vlen] = '\0';

    errno = 0;
    char *ep = NULL;
    long cl = strtol(clbuf, &ep, 10);
    if (errno != 0 || ep != clbuf + vlen || cl < 0) {
        return -1;
    }
    *out = cl;
    return 0;
}

/* buf[0..len) icinde "\r\n\r\n" sonlandiricisini tasinabilir olarak ara.
 * Bulursa sonlandirici sonrasindaki ofseti, bulamazsa 0 doner. */
static size_t find_header_end(const char *buf, size_t len)
{
    if (len < 4) {
        return 0;
    }
    for (size_t i = 0; i <= len - 4; i++) {
        if (buf[i] == '\r' && buf[i + 1] == '\n' &&
            buf[i + 2] == '\r' && buf[i + 3] == '\n') {
            return i + 4;
        }
    }
    return 0;
}

/* Connection baslik degerini virgul/OWS sinirlarina gore tam token eslestir. */
static void parse_connection_header(const char *val, const char *end, int *keepalive)
{
    const char *cur = val;
    while (cur < end) {
        const char *comma = memchr(cur, ',', (size_t)(end - cur));
        const char *tok_end = (comma != NULL) ? comma : end;
        const char *t0 = cur;
        const char *t1 = tok_end;
        while (t0 < t1 && (*t0 == ' ' || *t0 == '\t')) { t0++; }
        while (t1 > t0 && (t1[-1] == ' ' || t1[-1] == '\t')) { t1--; }
        size_t tlen = (size_t)(t1 - t0);
        if (tlen == 5 && strncasecmp(t0, "close", 5) == 0) {
            *keepalive = 0;
        } else if (tlen == 10 && strncasecmp(t0, "keep-alive", 10) == 0) {
            *keepalive = 1;
        }
        cur = (comma != NULL) ? comma + 1 : end;
    }
}

int http_parse(const char *buf, size_t len, struct http_request *req)
{
    if (buf == NULL || req == NULL) {
        return -1;
    }
    size_t header_end = find_header_end(buf, len);
    if (header_end == 0) {
        return 0;                              /* baslik blogu henuz tam degil */
    }

    /* Istek satirini len sinirli olarak ayir; len otesine okuma yok. */
    const char *line_end = memchr(buf, '\r', header_end);
    const char *lf = memchr(buf, '\n', header_end);
    if (lf != NULL && (line_end == NULL || lf < line_end)) {
        line_end = lf;
    }
    size_t rllen = (line_end != NULL) ? (size_t)(line_end - buf) : header_end;
    if (rllen == 0 || rllen >= 512) {
        return -1;
    }
    /* Istek satirinda ciplak CR/LF veya gomulu NUL karakterini reddet. */
    if (line_end == NULL || *line_end != '\r' ||
        (size_t)(line_end - buf) + 1 >= header_end || line_end[1] != '\n') {
        return -1;
    }
    if (memchr(buf, '\0', rllen) != NULL || memchr(buf, '\t', rllen) != NULL) {
        return -1;
    }

    /* Tek boslukla ayrilmis tam 3 token: METHOD SP TARGET SP VERSION. */
    const char *sp1 = memchr(buf, ' ', rllen);
    if (sp1 == NULL || sp1 == buf) {
        return -1;
    }
    size_t mlen = (size_t)(sp1 - buf);
    if (mlen >= sizeof req->method) {
        return -1;
    }

    const char *pstart = sp1 + 1;
    size_t rem1 = (size_t)((buf + rllen) - pstart);
    const char *sp2 = memchr(pstart, ' ', rem1);
    if (sp2 == NULL || sp2 == pstart) {
        return -1;
    }
    size_t plen = (size_t)(sp2 - pstart);
    if (plen >= sizeof req->path) {
        return -1;                             /* yol sigmiyor: kirpmak yerine reddet */
    }

    const char *vstart = sp2 + 1;
    size_t vlen = (size_t)((buf + rllen) - vstart);
    if (vlen == 0 || vlen >= sizeof req->version ||
        memchr(vstart, ' ', vlen) != NULL) {
        return -1;                             /* eksik veya fazla 4. token */
    }

    memcpy(req->method, buf, mlen);
    req->method[mlen] = '\0';
    memcpy(req->path, pstart, plen);
    req->path[plen] = '\0';
    memcpy(req->version, vstart, vlen);
    req->version[vlen] = '\0';

    if (strcmp(req->version, "HTTP/1.1") != 0 && strcmp(req->version, "HTTP/1.0") != 0) {
        return -1;                             /* desteklenmeyen HTTP surumu */
    }

    /* Varsayilanlar: HTTP/1.1 kalicidir, HTTP/1.0 degildir. */
    req->keepalive      = (strcmp(req->version, "HTTP/1.1") == 0);
    req->content_length = -1;
    int saw_cl = 0;

    /* Ilk CRLF ile header_end arasindaki baslik satirlarini tara. */
    const char *hp = line_end + 2;
    while (hp < buf + header_end) {
        const char *eol = memchr(hp, '\r', (size_t)(buf + header_end - hp));
        if (eol == NULL || eol + 1 >= buf + header_end || eol[1] != '\n') {
            return -1;                         /* ciplak CR veya eksik CRLF */
        }
        size_t llen = (size_t)(eol - hp);
        if (memchr(hp, '\n', llen) != NULL || memchr(hp, '\0', llen) != NULL) {
            return -1;                         /* baslikta ciplak LF veya NUL */
        }
        if (llen == 0) {
            break;                             /* baslik sonu */
        }

        const char *colon = memchr(hp, ':', llen);
        if (colon == NULL || colon == hp) {
            return -1;                         /* gecersiz baslik satiri */
        }
        size_t name_len = (size_t)(colon - hp);
        /* RFC 9112 5.1: baslik adi ile ':' arasinda bosluk/tab yasak. */
        if (memchr(hp, ' ', name_len) != NULL || memchr(hp, '\t', name_len) != NULL) {
            return -1;
        }

        if (name_len == 14 && strncasecmp(hp, "Content-Length", 14) == 0) {
            if (saw_cl) {
                return -1;                     /* cift Content-Length */
            }
            saw_cl = 1;
            long cl = 0;
            if (parse_content_length(colon + 1, eol, &cl) != 0) {
                return -1;
            }
            req->content_length = cl;
        } else if (name_len == 17 && strncasecmp(hp, "Transfer-Encoding", 17) == 0) {
            return -1;                         /* CL.TE smuggling onlemek icin reddet */
        } else if (name_len == 10 && strncasecmp(hp, "Connection", 10) == 0) {
            parse_connection_header(colon + 1, eol, &req->keepalive);
        }
        hp = eol + 2;                          /* CRLF atla */
    }

    /* Govde bildirildiyse tamamini bekle (tasma-guvenli). */
    if (req->content_length > 0) {
        if ((size_t)req->content_length > SIZE_MAX - header_end) {
            return -1;
        }
        if ((size_t)req->content_length > len - header_end) {
            return 0;
        }
    }
    req->header_end = header_end;
    return 1;
}

int http_build_response(char *out, size_t cap,
                        int status, const char *reason,
                        const char *ctype, const char *body, size_t blen,
                        int keepalive, int head_only)
{
    int n = snprintf(out, cap,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: %s\r\n"
        "\r\n",
        status, reason, ctype, blen, keepalive ? "keep-alive" : "close");
    if (n < 0 || (size_t)n >= cap) {
        return -1;
    }
    if (head_only) {
        return n;                              /* yalniz basliklar, govde yok */
    }
    if (blen >= cap - (size_t)n || blen > (size_t)(INT_MAX - n)) {
        return -1;
    }
    if (blen > 0) {
        if (body == NULL) {
            return -1;
        }
        memcpy(out + (size_t)n, body, blen);
    }
    out[(size_t)n + blen] = '\0';
    return n + (int)blen;
}
