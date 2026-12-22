/* parse_u32.c - Sv4 cozumu: production-grade string -> uint32_t.
 * Bos girdiyi, rakam-olmayanlari ve tasmayi reddeder. Guvenli girdi
 * ayristirmanin prototipi (M09). M02 Bolum 6. */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Basarida *out'a yazar ve true doner; aksi halde false doner ve *out'a
 * dokunmaz. Tasma, GERCEKLESMEDEN ONCE kontrol edilir. */
bool parse_u32(const char *s, uint32_t *out)
{
    if (s == NULL || *s == '\0') {
        return false;
    }
    uint32_t acc = 0;
    for (const char *p = s; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return false;                       /* rakam degil */
        }
        uint32_t digit = (uint32_t)(*p - '0');
        if (acc > (UINT32_MAX - digit) / 10u) { /* tasardi */
            return false;
        }
        acc = acc * 10u + digit;
    }
    *out = acc;
    return true;
}

int main(void)
{
    const char *ok[]  = {"0", "42", "4294967295"};
    const char *bad[] = {"4294967296", "12a", ""};
    uint32_t v = 0;

    for (size_t i = 0; i < 3; i++) {
        bool r = parse_u32(ok[i], &v);
        printf("parse_u32(\"%s\") -> %s (%u)\n", ok[i], r ? "OK" : "FAIL", v);
    }
    for (size_t i = 0; i < 3; i++) {
        printf("parse_u32(\"%s\") -> %s\n", bad[i],
               parse_u32(bad[i], &v) ? "OK" : "reject");
    }
    printf("parse_u32(NULL) -> %s\n", parse_u32(NULL, &v) ? "OK" : "reject");
    return 0;
}
