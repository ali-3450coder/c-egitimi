/* fsm_utf8.c — TABLO-TABANLI UTF-8 dogrulama DFA'si (Bjorn Hohrmann tasarimi).
 * Her bayt bir karakter SINIFINA eslenir; bir gecis tablosu (state, class)'i bir
 * sonraki state'e esler. State 0 (ACCEPT) tam, gecerli bir kod noktasinin
 * bittigi anlamina gelir; state 12 (REJECT) olu (dead) state'tir. Dogrulama saf
 * tablo aramalaridir, O(n), yapisal dallanma yok - ve overlong kodlamalari ve
 * gecersiz dizileri dogru sekilde REDDEDER; bu bir guvenlik gereksinimidir
 * (overlong bicimler naif filtrelerin altindan kacabilir, Bolum 8). Zarif bir
 * tablo-tabanli FSM'in kanonik ornegi. */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define UTF8_ACCEPT 0
#define UTF8_REJECT 12

static const uint8_t utf8d[] = {
    /* bayt -> karakter sinifi (indeksler 0x00..0xFF) */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7, 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    8,8,2,2,2,2,2,2,2,2,2,2,2,2,2,2, 2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    10,3,3,3,3,3,3,3,3,3,3,3,3,4,3,3, 11,6,6,6,5,8,8,8,8,8,8,8,8,8,8,8,
    /* (state + class) -> sonraki state; satirlar state 0,12,24,...,96 */
    0,12,24,36,60,96,84,12,12,12,48,72,
    12,12,12,12,12,12,12,12,12,12,12,12,
    12, 0,12,12,12,12,12, 0,12, 0,12,12,
    12,24,12,12,12,12,12,24,12,24,12,12,
    12,12,12,12,12,12,12,24,12,12,12,12,
    12,24,12,12,12,12,12,12,12,24,12,12,
    12,12,12,12,12,12,12,36,12,36,12,12,
    12,36,12,12,12,12,12,36,12,36,12,12,
    12,36,12,12,12,12,12,12,12,12,12,12,
};

static uint32_t decode_step(uint32_t *state, uint8_t byte) {
    uint32_t type = utf8d[byte];
    *state = utf8d[256 + *state + type];
    return *state;
}

static int valid_utf8(const unsigned char *s, size_t n) {
    uint32_t state = UTF8_ACCEPT;
    for (size_t i = 0; i < n; i++) decode_step(&state, s[i]);
    return state == UTF8_ACCEPT;
}

int main(void) {
    static const unsigned char ascii[]  = { 'A', 'x' };
    static const unsigned char e_acute[] = { 0xC3, 0xA9 };          /* U+00E9 e-acute */
    static const unsigned char euro[]    = { 0xE2, 0x82, 0xAC };    /* U+20AC euro */
    static const unsigned char overlong[] = { 0xC0, 0xAF };         /* overlong '/' */
    static const unsigned char lone[]    = { 0x80 };                /* tek basina devam bayti */
    static const unsigned char truncated[] = { 0xC3 };              /* eksik 2. bayt */

    struct { const char *name; const unsigned char *b; size_t n; } t[] = {
        { "ASCII 'Ax'",                ascii,     sizeof ascii },
        { "valid 2-byte (U+00E9 e')",  e_acute,   sizeof e_acute },
        { "valid 3-byte (U+20AC EUR)", euro,      sizeof euro },
        { "overlong slash (C0 AF)",    overlong,  sizeof overlong },
        { "lone continuation (80)",    lone,      sizeof lone },
        { "truncated 2-byte (C3)",     truncated, sizeof truncated },
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++)
        printf("  %-28s -> %s\n", t[i].name,
               valid_utf8(t[i].b, t[i].n) ? "VALID" : "REJECT");
    return 0;
}
