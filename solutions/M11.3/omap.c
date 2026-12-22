/* omap.c — M11.3 Bolum 11 mini-proje: ARALIK SORGULU (range query) sirali bir
 * anahtar->deger haritasi; AVL agaci uzerine kurulu. Bu, dengeli bir arama
 * agacinin bir hash tablosuna (M11.2) gore sana verdigi seydir: anahtarlar
 * SIRALI kalir; boylece "anahtari [lo,hi] araligindaki her girdiyi ver" O(log n
 * + k)'dir - bir hash tablosu bunu hic yapamaz (her seyi tarardi). Gercek
 * karsilik: C++ std::map, SQL aralik indeksi. avl.c'ye baglanir. M11.3 Bolum 11. */
#include <stdio.h>
#include "../../code/M11.3/avl.h"

static void print_kv(int key, int value, void *ctx)
{
    (void)ctx;
    printf("  %d -> %d\n", key, value);
}

int main(void)
{
    struct avl m;
    avl_init(&m);

    /* SIRASIZ ekle; agac onlari sirali tutar */
    int ks[] = { 50, 20, 80, 10, 35, 60, 90, 25 };
    for (size_t i = 0; i < sizeof ks / sizeof ks[0]; i++) {
        avl_set(&m, ks[i], ks[i] * 2);
    }
    printf("ordered map of %zu entries (height=%d)\n", avl_len(&m), avl_height(&m));

    int v;
    if (avl_get(&m, 35, &v)) {
        printf("get(35) = %d\n", v);
    }

    printf("range query [25, 60] (sorted, hash can't do this):\n");
    size_t n = avl_range(&m, 25, 60, print_kv, NULL);
    printf("=> %zu entries in range\n", n);

    avl_free(&m);
    return 0;
}
