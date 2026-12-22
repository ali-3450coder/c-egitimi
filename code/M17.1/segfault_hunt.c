/* segfault_hunt.c - bir cagri zinciri uzerinden ulasilan NULL dereference.
 *
 * Onemli olan bug degil, DEBUGGING IS AKISI: gdb altinda,
 *   run            -> program SIGSEGV'de durur
 *   bt             -> main -> name_len cagri stack'i hata noktasini adlandirir
 *   frame 1 / print r  -> r == NULL'i, kok nedeni gosterir
 *   info locals    -> crash anindaki yerel durum
 * Ayrica gdb `generate-core-file` ile cevrimdisi bir core dosyasi uretmek icin de kullanilir.
 *
 * Build: gcc -g -O0 segfault_hunt.c -o segfault_hunt
 * NAIF: bilerek NULL bir record'u dereference eder (crash-safe demo). */

#include <stdio.h>

struct record {
    int id;
    const char *name;
};

/* bilinmeyen bir id icin NULL doner - cagiran kontrol etmeyi unutur */
static struct record *lookup(int id)
{
    static struct record alice = { 1, "alice" };
    if (id == 1)
        return &alice;
    return NULL;
}

static int name_len(const struct record *r)
{
    const char *p = r->name;          /* <- r == NULL iken SIGSEGV burada */
    int n = 0;
    while (p[n] != '\0')
        n++;
    return n;
}

int main(void)
{
    struct record *r = lookup(42);    /* bilinmeyen id -> NULL */
    printf("len = %d\n", name_len(r));/* NULL'i cagri zinciri boyunca asagi gecirir */
    return 0;
}
