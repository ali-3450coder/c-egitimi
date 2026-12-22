/* strbuilder.c - M06 Bolum 11 mini-projesi: sinirli, NUL ile sonlandirilmis
 * bir string builder. Her islem overflow'u reddeder ve buffer'i gecerli bir
 * C string'i olarak tutar. Bolum 8 savunmasinin somut hali. M06 Bolum 11. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>

struct sb {
    char  *buf;
    size_t cap;     /* buf'un NUL dahil toplam kapasitesi */
    size_t len;     /* mevcut string uzunlugu (NUL haric) */
};

static void sb_init(struct sb *s, char *buf, size_t cap)
{
    s->buf = buf;
    s->cap = cap;
    s->len = 0;
    if (cap > 0) {
        buf[0] = '\0';
    }
}

/* Bir literal string ekle; overflow olacaksa false (buffer degismez). */
static bool sb_add(struct sb *s, const char *str)
{
    size_t slen = strlen(str);
    if (slen > s->cap - s->len - 1) {     /* degismez kural: len < cap, underflow yok */
        return false;
    }
    memcpy(s->buf + s->len, str, slen + 1);
    s->len += slen;
    return true;
}

/* vsnprintf ile printf-tarzi ekleme; truncation olursa false (ve geri alinir). */
static bool sb_addf(struct sb *s, const char *fmt, ...)
{
    size_t avail = s->cap - s->len;       /* NUL dahil bos alan */
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(s->buf + s->len, avail, fmt, ap);
    va_end(ap);

    if (n < 0) {
        s->buf[s->len] = '\0';
        return false;
    }
    if ((size_t)n >= avail) {             /* kirpilacakti -> reddet */
        s->buf[s->len] = '\0';            /* eski uzunlukta sonlandiriciyi geri koy */
        return false;
    }
    s->len += (size_t)n;
    return true;
}

int main(void)
{
    char storage[16];
    struct sb s;
    bool ok;

    sb_init(&s, storage, sizeof storage);

    ok = sb_add(&s, "abc");
    printf("add  'abc'  : %s ('%s')\n", ok ? "ok" : "full", s.buf);

    ok = sb_addf(&s, "-%d-", 42);
    printf("addf '-%%d-' : %s ('%s')\n", ok ? "ok" : "full", s.buf);

    ok = sb_add(&s, "this-will-not-fit");
    printf("add  long   : %s ('%s')\n", ok ? "ok" : "full (rejected)", s.buf);
    return 0;
}
