/* num_fsm.c - Sv4 cozumu: [0-9]+(\.[0-9]+)? kalibina uyan ondaliklari
 * kabul eden switch-tabanli sonlu durum makinesi. Bir lexer'in prototipi
 * (M12.4). M03 Bolum 6. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum { S_START, S_INT, S_DOT, S_FRAC } state_t;

static bool is_number(const char *s)
{
    state_t st = S_START;
    for (const char *p = s; *p != '\0'; p++) {
        char c = *p;
        switch (st) {
        case S_START:
            if (c >= '0' && c <= '9') { st = S_INT; } else { return false; }
            break;
        case S_INT:
            if      (c >= '0' && c <= '9') { st = S_INT; }
            else if (c == '.')             { st = S_DOT; }
            else                           { return false; }
            break;
        case S_DOT:
            if (c >= '0' && c <= '9') { st = S_FRAC; } else { return false; }
            break;
        case S_FRAC:
            if (c >= '0' && c <= '9') { st = S_FRAC; } else { return false; }
            break;
        default:
            return false;
        }
    }
    /* yalnizca tam bir int ya da kesirle bittiysek kabul et. */
    return st == S_INT || st == S_FRAC;
}

int main(void)
{
    const char *t[] = {"0", "42", "3.14", "12.", "", ".5", "1.2.3", "12a"};
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) {
        printf("%-7s -> %s\n", t[i], is_number(t[i]) ? "valid" : "invalid");
    }
    return 0;
}
