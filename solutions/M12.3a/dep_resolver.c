/* dep_resolver.c — M12.3a Bolum 6 Sv4: paket / build bagimlilik cozucusu.
 *
 * "paket A, paket B'ye bagimlidir" gercekleri verildiginde, topolojik siralama
 * ile bir build sirasi uret ve dairesel bir bagimliligi donmek ya da bozuk bir
 * sira yaymak yerine REDDET - toposort_cycle_naive.c'nin (Bolum 8) bagimlilik-dongusu
 * DoS'una karsi savunma. "A, B'ye bagimlidir" B'nin once build edilmesi gerektigi
 * anlamina gelir, yani bir graph kenari B -> A. Sabit bir paket kumesiyle kendi
 * kendine yeter.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            dep_resolver.c -o dep_resolver
 */
#include <stdio.h>

#define NP 6
#define MAXADJ 8

static const char *pkg[NP] = {"libc", "zlib", "png", "ssl", "http", "app"};

static int succ[NP][MAXADJ];   /* succ[b] = b'ye bagimli paketler (kenarlar b->a) */
static int nsucc[NP];
static int indeg[NP];

/* "pkg[a], pkg[b]'ye bagimlidir"i kaydet */
static void depends_on(int a, int b) {
    succ[b][nsucc[b]++] = a;
    indeg[a]++;
}

/* Dongu kontrolu korunmus Kahn. Yayilan sayiyi doner; == NP basari demek. */
static int build_order(int *order) {
    int ind[NP];
    for (int i = 0; i < NP; i++) ind[i] = indeg[i];

    int q[NP], qh = 0, qt = 0, emitted = 0;
    for (int i = 0; i < NP; i++) if (ind[i] == 0) q[qt++] = i;
    while (qh < qt) {
        int u = q[qh++];
        order[emitted++] = u;
        for (int k = 0; k < nsucc[u]; k++)
            if (--ind[succ[u][k]] == 0) q[qt++] = succ[u][k];
    }
    return emitted;
}

int main(void) {
    depends_on(5, 4);   /* app  -> http */
    depends_on(4, 3);   /* http -> ssl  */
    depends_on(4, 2);   /* http -> png  */
    depends_on(2, 1);   /* png  -> zlib */
    depends_on(1, 0);   /* zlib -> libc */
    depends_on(3, 0);   /* ssl  -> libc */

    int order[NP];
    int n = build_order(order);
    if (n == NP) {
        printf("build order:");
        for (int i = 0; i < n; i++) printf(" %s", pkg[order[i]]);
        putchar('\n');
    } else {
        printf("CIRCULAR DEPENDENCY: only %d of %d resolvable\n", n, NP);
    }

    depends_on(0, 5);   /* bir dongu enjekte et: libc -> app */
    int o2[NP];
    int n2 = build_order(o2);
    printf("after injecting libc->app cycle: %s (resolved %d/%d)\n",
           n2 == NP ? "ok" : "REJECTED", n2, NP);
    return 0;
}
