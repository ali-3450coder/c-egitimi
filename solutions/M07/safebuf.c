/* safebuf.c — M07.1 Bolum 11 mini-proje: dogru bir sahiplik ve hata modeline
 * sahip, buyuyebilen bir bayt tamponu. Her buyume gecici bir isaretciden
 * gecer (hata halinde sizinti yok), kapasite iki katina cikar (amortized O(1)
 * ekleme), ve boyut aritmetigi tasma-kontrollu oldugundan asla saramaz.
 * buf_free struct'i guvenli, yeniden kullanilabilir bos bir durumda birakir.
 * M07.1 Bolum 11. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct buf {
    char  *data;
    size_t len;     /* su an kullanilan bayt */
    size_t cap;     /* su an tahsis edilmis bayt */
};

/* 'extra' kadar daha bayt icin yer garanti et. Basaride 0, hatada -1;
 * tampon degismeden birakilir; boylece cagiran hala kurtarabilir ya da
 * free edebilir. */
static int buf_reserve(struct buf *b, size_t extra)
{
    if (extra > SIZE_MAX - b->len) {        /* len + extra tasardi */
        return -1;
    }
    size_t need = b->len + extra;
    if (need <= b->cap) {
        return 0;
    }
    size_t newcap = (b->cap == 0) ? 16 : b->cap;
    while (newcap < need) {
        if (newcap > SIZE_MAX / 2) {        /* iki katina cikmak tasardi */
            newcap = need;
            break;
        }
        newcap *= 2;
    }
    char *tmp = realloc(b->data, newcap);   /* temp -> NULL'da sizinti yok */
    if (tmp == NULL) {
        return -1;
    }
    b->data = tmp;
    b->cap  = newcap;
    return 0;
}

static int buf_append(struct buf *b, const void *src, size_t n)
{
    if (buf_reserve(b, n) != 0) {
        return -1;
    }
    memcpy(b->data + b->len, src, n);
    b->len += n;
    return 0;
}

static void buf_free(struct buf *b)
{
    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

int main(void)
{
    struct buf b = {0};

    for (int i = 0; i < 5; i++) {
        if (buf_append(&b, "ab", 2) != 0) {
            buf_free(&b);
            return EXIT_FAILURE;
        }
    }
    /* tasarim geregi binary-safe (otomatik NUL-sonlandirmali degil); yazdirmak
     * icin bir tane ekle. */
    if (buf_append(&b, "", 1) != 0) {
        buf_free(&b);
        return EXIT_FAILURE;
    }

    printf("len=%zu cap=%zu data='%s'\n", b.len - 1, b.cap, b.data);
    buf_free(&b);
    return 0;
}
