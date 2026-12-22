/* struct_layout.c — derleyici bir struct'i nasil yerlestirir: uyeler artan
 * offset'lerde durur, ama her uye kendi hizalamasini (alignment) tuttursun
 * diye PADDING eklenir, ve tum struct en kati uyesinin hizalamasina kadar
 * doldurulur (boylece diziler hizali kalir). Bu yuzden uye SIRASI sizeof'u
 * degistirir. offsetof/sizeof hepsini gozler onune serer. M08 Bolum 3/Bolum 4. */
#include <stdio.h>
#include <stddef.h>

struct mixed {
    char a;       /* offset 0 */
    int  b;       /* 4-hizali -> offset 4 ('a'dan sonra 3 dolgu bayti) */
    char c;       /* offset 8 */
    /* 3 sondaki dolgu bayti -> sizeof 12 (alignof(int)=4'un kati) */
};

struct reordered {
    int  b;       /* offset 0 */
    char a;       /* offset 4 */
    char c;       /* offset 5 */
    /* 2 sondaki dolgu bayti -> sizeof 8 */
};

int main(void)
{
    printf("struct mixed:     sizeof=%zu alignof=%zu  (a=%zu b=%zu c=%zu)\n",
           sizeof(struct mixed), _Alignof(struct mixed),
           offsetof(struct mixed, a), offsetof(struct mixed, b),
           offsetof(struct mixed, c));

    printf("struct reordered: sizeof=%zu alignof=%zu  (b=%zu a=%zu c=%zu)\n",
           sizeof(struct reordered), _Alignof(struct reordered),
           offsetof(struct reordered, b), offsetof(struct reordered, a),
           offsetof(struct reordered, c));

    printf("reordering saved %zu bytes by collapsing padding\n",
           sizeof(struct mixed) - sizeof(struct reordered));
    return 0;
}
