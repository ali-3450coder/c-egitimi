/* struct_access.c — struct DEGERI uzerinde '.' vs struct ISARETCISI uzerinde
 * '->' (ki tam olarak (*p).member demektir), arti ic ice struct'lar ve struct
 * dizileri. Her uye erisimi, derleme aninda bilinen SABIT bir offset'te tek
 * bir load'a derlenir (get_y icin gercek -O2 asm'i Dogrulama Kaydi'nda gor).
 * M08 Bolum 5. */
#include <stdio.h>

struct point { int x, y; };
struct line  { struct point a, b; };      /* ic ice (nested) struct */

/* Harici baglanti: '->' offset load'u ayri olarak disassemble edilebilsin diye. */
int get_y(const struct point *p)
{
    return p->y;                          /* '->' == (*p).y; [p + 4] load eder */
}

int main(void)
{
    struct point p = { .x = 3, .y = 4 };
    struct point *pp = &p;
    printf("p.x=%d  pp->y=%d  (*pp).x=%d\n", p.x, pp->y, (*pp).x);

    struct line l = { .a = {1, 2}, .b = {5, 6} };
    printf("line a=(%d,%d) b=(%d,%d)\n", l.a.x, l.a.y, l.b.x, l.b.y);

    struct point arr[3] = { {10, 11}, {20, 21}, {30, 31} };
    printf("array:");
    for (int i = 0; i < 3; i++) {
        printf(" [%d]=(%d,%d)", i, arr[i].x, arr[i].y);
    }
    putchar('\n');

    printf("get_y(&p) = %d\n", get_y(&p));
    return 0;
}
