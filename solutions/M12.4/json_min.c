/* json_min.c — M12.4 Bolum 11 MINI-PROJE: ozyinelemeli inisle bir JSON-alt-kumesi
 * dogrulayicisi, ic ice yerlestirme-derinligi (nesting-depth) sinirli.
 *
 *   value  := null | true | false | number | string | array | object
 *   array  := '[' (value (',' value)*)? ']'
 *   object := '{' (string ':' value (',' string ':' value)*)? '}'
 *
 * Her gramer kurali bir fonksiyona eslenir - calc.c ile ayni metodoloji.
 * MAX_DEPTH siniri, Bolum 8'in derin-yerlestirme stack-overflow DoS'una karsi
 * savunmadir: "[[[[...]]]]" gibi guvenilmez JSON aksi halde C cagri yiginini
 * patlatir (CWE-674). Crash yerine reddediyoruz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            json_min.c -o json_min
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_DEPTH 32

struct jp { const char *s; size_t pos; int depth_exceeded; };

static void ws(struct jp *p) {
    while (isspace((unsigned char)p->s[p->pos])) p->pos++;
}

static int keyword(struct jp *p, const char *kw) {
    size_t n = strlen(kw);
    if (strncmp(p->s + p->pos, kw, n) == 0) { p->pos += n; return 1; }
    return 0;
}

static int number(struct jp *p) {
    size_t start = p->pos;
    if (p->s[p->pos] == '-') p->pos++;
    while (isdigit((unsigned char)p->s[p->pos])) p->pos++;
    return p->pos > start && isdigit((unsigned char)p->s[p->pos - 1]);
}

static int string(struct jp *p) {
    if (p->s[p->pos] != '"') return 0;
    p->pos++;
    while (p->s[p->pos] && p->s[p->pos] != '"') {
        if (p->s[p->pos] == '\\' && p->s[p->pos + 1]) p->pos++;   /* escape'i atla */
        p->pos++;
    }
    if (p->s[p->pos] != '"') return 0;
    p->pos++;
    return 1;
}

static int value(struct jp *p, int depth) {
    if (depth > MAX_DEPTH) { p->depth_exceeded = 1; return 0; }   /* Bolum 8 savunmasi */
    ws(p);
    char c = p->s[p->pos];
    if (c == '"') return string(p);
    if (c == '-' || isdigit((unsigned char)c)) return number(p);
    if (c == 't') return keyword(p, "true");
    if (c == 'f') return keyword(p, "false");
    if (c == 'n') return keyword(p, "null");
    if (c == '[') {
        p->pos++; ws(p);
        if (p->s[p->pos] == ']') { p->pos++; return 1; }
        for (;;) {
            if (!value(p, depth + 1)) return 0;
            ws(p);
            if (p->s[p->pos] == ',') { p->pos++; continue; }
            if (p->s[p->pos] == ']') { p->pos++; return 1; }
            return 0;
        }
    }
    if (c == '{') {
        p->pos++; ws(p);
        if (p->s[p->pos] == '}') { p->pos++; return 1; }
        for (;;) {
            ws(p);
            if (!string(p)) return 0;
            ws(p);
            if (p->s[p->pos] != ':') return 0;
            p->pos++;
            if (!value(p, depth + 1)) return 0;
            ws(p);
            if (p->s[p->pos] == ',') { p->pos++; continue; }
            if (p->s[p->pos] == '}') { p->pos++; return 1; }
            return 0;
        }
    }
    return 0;
}

static int validate(const char *s, int *depth_hit) {
    struct jp p = { s, 0, 0 };
    int ok = value(&p, 0);
    ws(&p);
    *depth_hit = p.depth_exceeded;
    return ok && p.s[p.pos] == '\0';
}

int main(void) {
    const char *tests[] = {
        "{\"a\":[1,2,{\"b\":true}],\"c\":null}",
        "[1, 2, 3]",
        "{\"x\": }",            /* gecersiz: eksik deger */
        "[1,2,",                /* gecersiz: yarida kesik */
    };
    for (size_t i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int dh;
        printf("  %-34s -> %s\n", tests[i], validate(tests[i], &dh) ? "VALID" : "INVALID");
    }

    /* derin-yerlestirme saldirisi: 100 acik parantez, deger yok -> MAX_DEPTH asilir */
    char deep[128];
    size_t k = 0;
    while (k < 100) deep[k++] = '[';
    deep[k] = '\0';
    int dh;
    int ok = validate(deep, &dh);
    printf("  deep-nesting (100x '[') -> %s%s\n", ok ? "VALID" : "INVALID",
           dh ? " (depth limit hit -> rejected, NO stack overflow)" : "");
    return 0;
}
