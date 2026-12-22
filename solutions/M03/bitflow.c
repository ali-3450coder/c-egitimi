/* bitflow.c - M03 Bolum 11 mini-projesi: bit deyimleri + bit hilesi + sifira
 * bolmeyi reddeden bir switch dispatcher (UB savunmasi) + goto-cleanup.
 * M03 Bolum 11. */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

enum { F_A = 1u << 0, F_B = 1u << 1, F_C = 1u << 2 };

static int popcount_u32(uint32_t x)
{
    int n = 0;
    while (x != 0) { x &= x - 1u; n++; }
    return n;
}

static bool is_pow2(uint32_t x)
{
    return x != 0 && (x & (x - 1u)) == 0;
}

static uint8_t reverse_bits(uint8_t b)
{
    uint8_t r = 0;
    for (int i = 0; i < 8; i++) {
        r = (uint8_t)(((unsigned)r << 1) | (b & 1u));
        b = (uint8_t)(b >> 1);
    }
    return r;
}

/* *out'a yazar ve true doner; bilinmeyen bir op ya da sifira bolme icin
 * false (a / 0 UB'dir - tetiklemek yerine reddediyoruz). */
static bool apply_op(char op, int a, int b, int *out)
{
    switch (op) {
    case '+': *out = a + b; return true;
    case '-': *out = a - b; return true;
    case '*': *out = a * b; return true;
    case '/':
        if (b == 0) { return false; }
        *out = a / b;
        return true;
    default:
        return false;
    }
}

static int run(void)
{
    int rc = -1;
    int *log = NULL;
    unsigned flags = 0;
    int r = 0;
    bool ok;

    log = malloc(4 * sizeof *log);
    if (log == NULL) {
        goto out;
    }

    flags |= F_A | F_C;             /* A,C set et */
    flags &= ~(unsigned)F_A;        /* A clear et */
    flags ^= F_B;                   /* B toggle et */

    log[0] = (int)flags;
    log[1] = popcount_u32(0xFFu);
    log[2] = is_pow2(16) ? 1 : 0;
    log[3] = reverse_bits(0x01);
    printf("flags=0x%02X  popcount(0xFF)=%d  is_pow2(16)=%d  reverse(0x01)=0x%02X\n",
           (unsigned)log[0], log[1], log[2], (unsigned)log[3]);

    ok = apply_op('/', 10, 2, &r);
    printf("10 / 2 = %s (%d)\n", ok ? "ok" : "reject", r);
    ok = apply_op('/', 1, 0, &r);
    printf("1 / 0  = %s\n", ok ? "ok" : "reject (div-by-zero refused)");

    rc = 0;
    free(log);
out:
    return rc;
}

int main(void)
{
    return run();
}
