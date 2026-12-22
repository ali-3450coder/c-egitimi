/* xmacro.c - X-Macro deseni: bir LIST'i bir kez tanimla, sonra onu farkli X()
 * tanimlari uzerinden "yeniden oynat" ve asla senkronizasyondan cikamayan
 * paralel kod uret. Burada tek bir liste hem bir enum'u hem de ona uyan isim
 * tablosunu verir - bir rengi TEK yerde ekle, ikisi de guncellensin. Opcode
 * tablolari, error-code haritalari, register tanimlari icin kullanilir.
 * M10 Bolum 5/Bolum 10. */
#include <stdio.h>

/* tek dogruluk kaynagi */
#define COLOR_LIST \
    X(RED)         \
    X(GREEN)       \
    X(BLUE)

/* 1) enum degerleri olarak yeniden oynat */
#define X(name) COLOR_##name,
enum color { COLOR_LIST COLOR_COUNT };
#undef X

/* 2) uyan bir isim tablosu olarak yeniden oynat (indisler enum ile senkron kalir) */
#define X(name) [COLOR_##name] = #name,
static const char *const color_name[] = { COLOR_LIST };
#undef X

int main(void)
{
    for (int c = 0; c < COLOR_COUNT; c++) {
        printf("%s = %d\n", color_name[c], c);
    }
    printf("COLOR_COUNT = %d\n", COLOR_COUNT);
    return 0;
}
