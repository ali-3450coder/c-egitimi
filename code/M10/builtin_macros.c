/* builtin_macros.c - preprocessor/derleyicinin sagladigi onceden tanimli
 * tanimlayicilar: __FILE__ (kaynak yolu), __LINE__ (mevcut satir numarasi),
 * __func__ (mevcut fonksiyon adi [C99] - teknik olarak yerel bir degisken,
 * makro degil). Bunlar assert() ve her logging makrosunun belkemigidir.
 * M10 Bolum 4/Bolum 5. */
#include <stdio.h>

#define HERE() printf("%s:%d in %s()\n", __FILE__, __LINE__, __func__)

static void worker(void)
{
    HERE();
}

int main(void)
{
    HERE();
    worker();
    return 0;
}
