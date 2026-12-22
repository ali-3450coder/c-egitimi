/* debug_workflow.c - MINI-PROJE: bilerek yerlestirilmis birkac bug, tum
 * toolchain ile MALIYET SIRASINDA avlanir (en ucuz once - derleyici konusmadan
 * asla gdb'ye uzanma):
 *   1) derleyici uyarilari (-Wall -Wextra) -> format-string uyumsuzlugu
 *   2) ASan (-fsanitize=address)           -> heap off-by-one
 *   3) Valgrind memcheck                    -> leak
 *   4) gdb (bt / print)                     -> kalan herhangi bir crash'i yerellestir
 *
 * Rehberli av icin modules/M17.1.md Bolum 11'e bak. Duzeltilmis program ayni
 * dosyanin -DFIXED ile derlenmis halidir (her bug giderilmis).
 * Tasarim geregi NAIF; her bug gercek ve bagimsiz olarak tespit edilebilir. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *make_greeting(const char *name)
{
    size_t n = strlen(name);
#ifdef FIXED
    char *out = malloc(n + 8);                 /* "Hello, " (7) + name + NUL */
    if (!out)
        return NULL;
    snprintf(out, n + 8, "Hello, %s", name);   /* sinirli, her zaman NUL ile sonlanir */
#else
    char *out = malloc(n + 7);                 /* BUG#2: NUL baytini unuttu */
    strcpy(out, "Hello, ");
    strcat(out, name);                         /* n+7'ye n+8 yazar -> off-by-one */
#endif
    return out;
}

int main(int argc, char **argv)
{
    const char *name = (argc > 1) ? argv[1] : "world";

    char *g = make_greeting(name);
    if (!g)
        return 1;

#ifdef FIXED
    printf("%s\n", g);
#else
    printf("%s\n", g);                         /* BUG#1 (-DBADFMT ile release): nota bak */
#endif

#ifdef FIXED
    free(g);
#else
    /* BUG#3: g asla free edilmez -> leak (Valgrind: definitely lost) */
#endif
    return 0;
}
