/* dispatch.c - M04 Bolum 11 mini-projesi: bir function-pointer dispatch
 * table. M03 switch dispatcher'inin fp evrimi ve M08 vtable'larina bir
 * kopru. Tablo 'static const' oldugu icin read-only bellekte durur ve
 * function-pointer-uzerine-yazma yuzeyini kucultur (M04 Bolum 8). */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

typedef long (*binop)(long, long);

static long op_add(long a, long b) { return a + b; }
static long op_sub(long a, long b) { return a - b; }
static long op_mul(long a, long b) { return a * b; }
static long op_div(long a, long b) { return a / b; }   /* cagiran b != 0'i korur */

static const struct {
    char        op;
    binop       fn;
    const char *name;
} TABLE[] = {
    {'+', op_add, "add"},
    {'-', op_sub, "sub"},
    {'*', op_mul, "mul"},
    {'/', op_div, "div"},
};

static binop lookup(char op)
{
    for (size_t i = 0; i < sizeof TABLE / sizeof TABLE[0]; i++) {
        if (TABLE[i].op == op) {
            return TABLE[i].fn;
        }
    }
    return NULL;
}

/* *out'a yazar ve true doner; bilinmeyen bir op ya da sifira bolme icin
 * false (UB'yi tetiklemek yerine reddediyoruz). */
static bool eval(char op, long a, long b, long *out)
{
    binop fn = lookup(op);
    if (fn == NULL) {
        return false;
    }
    if (op == '/' && b == 0) {
        return false;
    }
    *out = fn(a, b);
    return true;
}

int main(void)
{
    const struct { char op; long a, b; } cases[] = {
        {'+', 10, 5}, {'-', 10, 5}, {'*', 10, 5},
        {'/', 10, 5}, {'/', 1, 0},  {'?', 1, 1},
    };

    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        long r = 0;
        bool ok = eval(cases[i].op, cases[i].a, cases[i].b, &r);
        if (ok) {
            printf("%ld %c %ld = %ld\n", cases[i].a, cases[i].op, cases[i].b, r);
        } else {
            printf("%ld %c %ld = (rejected)\n", cases[i].a, cases[i].op, cases[i].b);
        }
    }
    return 0;
}
