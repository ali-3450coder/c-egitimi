/* span.c - Sv4 cozumu: sinir denetimli pointer+uzunluk gorunumu. Ham
 * pointer+indeks erisimini span_get/span_set ile degistirmek, sinir-disi
 * erisimi (M06/M16) bellek bozulmasi yerine dondurulen bir hataya cevirir.
 * M05 Bolum 6/Bolum 11. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

struct span {
    int   *data;
    size_t len;
};

/* Sinir denetimli okuma: aralik disinda false, *out'a dokunmadan. */
static bool span_get(struct span s, size_t i, int *out)
{
    if (i >= s.len) {
        return false;
    }
    *out = s.data[i];
    return true;
}

/* Sinir denetimli yazma: aralik disinda false. */
static bool span_set(struct span s, size_t i, int val)
{
    if (i >= s.len) {
        return false;
    }
    s.data[i] = val;
    return true;
}

int main(void)
{
    int buf[4] = {10, 20, 30, 40};
    struct span s = { buf, 4 };
    int v = 0;
    bool ok;

    /* Once cagir, sonra yazdir: arguman degerlendirme sirasi belirsizdir
     * (unspecified), bu yuzden 'v'yi span_get ile ayni printf icinde okumak
     * guvenilmez olurdu (M02 Bolum 11 / M03 Bolum 4.2). */
    ok = span_get(s, 2, &v);
    printf("get[2]   = %s (%d)\n", ok ? "ok" : "oob", v);

    ok = span_get(s, 9, &v);
    printf("get[9]   = %s\n", ok ? "ok" : "oob (rejected)");

    ok = span_set(s, 0, 99);
    printf("set[0]=99= %s\n", ok ? "ok" : "oob");
    ok = span_get(s, 0, &v);
    printf("get[0]   = %s (%d)\n", ok ? "ok" : "oob", v);

    ok = span_set(s, 100, 1);
    printf("set[100] = %s\n", ok ? "ok" : "oob (rejected)");
    return 0;
}
