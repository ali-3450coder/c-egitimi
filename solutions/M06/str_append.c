/* str_append.c - Sv3 cozumu: sabit bir buffer'a overflow-guvenli, her zaman
 * NUL ile sonlandirilmis string ekleme. src sigmayacaksa (dst'yi degistirmeden)
 * false dondurur. M06 Bolum 6. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

static bool str_append(char *dst, size_t dstsize, const char *src)
{
    size_t dlen = strlen(dst);
    if (dlen >= dstsize) {
        return false;                 /* bozuk: dst buf icinde sonlandirilmamis */
    }
    size_t slen = strlen(src);
    if (slen > dstsize - dlen - 1) {  /* overflow yok: toplama yapmadan karsilastir */
        return false;                 /* sigmazdi (NUL dahil) */
    }
    memcpy(dst + dlen, src, slen + 1);/* src'yi VE onun NUL sonlandiricisini kopyalar */
    return true;
}

int main(void)
{
    char buf[16] = "abc";
    bool ok;

    ok = str_append(buf, sizeof buf, "def");
    printf("append 'def'         : %s ('%s')\n", ok ? "ok" : "full", buf);

    ok = str_append(buf, sizeof buf, "longlonglong");   /* 6+12+1 > 16 */
    printf("append 'longlonglong': %s\n", ok ? "ok" : "full (rejected)");

    printf("buf still            : '%s'\n", buf);
    return 0;
}
