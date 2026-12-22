/* calc.c — aritmetik ifadeler icin RECURSIVE-DESCENT parser + degerlendirici.
 * Tasarim metodolojisinin islenmis ornegi (Bolum 3): bicimsel bir GRAMER
 * dogrudan koda cevrilmis, her nonterminal icin bir fonksiyon. Operator onceligi
 * gramerin katmanlanmasindan cikar (expr -> term -> factor):
 *     expr   := term   (('+' | '-') term)*
 *     term   := factor (('*' | '/') factor)*
 *     factor := NUMBER | '(' expr ')' | '-' factor
 * Her fonksiyonun degismezi (invariant): kendi nonterminal'inin tam olarak bir
 * ornegini tuketir ve 'cur'u sonraki tuketilmemis token uzerinde birakir. M12.4. */
#include "lexer.h"
#include <stdio.h>

struct parser {
    struct lexer lx;
    struct token cur;
    int          error;
};

static void advance(struct parser *p) {
    p->cur = lexer_next(&p->lx);
    if (p->cur.kind == TK_ERR) p->error = 1;
}

static long parse_expr(struct parser *p);    /* parantezler icin ileri bildirim */

static long parse_factor(struct parser *p) {
    if (p->cur.kind == TK_NUM) { long v = p->cur.value; advance(p); return v; }
    if (p->cur.kind == TK_MINUS) { advance(p); return -parse_factor(p); }
    if (p->cur.kind == TK_LPAREN) {
        advance(p);
        long v = parse_expr(p);
        if (p->cur.kind == TK_RPAREN) advance(p); else p->error = 1;
        return v;
    }
    p->error = 1;
    return 0;
}

static long parse_term(struct parser *p) {
    long v = parse_factor(p);
    while (p->cur.kind == TK_STAR || p->cur.kind == TK_SLASH) {
        enum tok_kind op = p->cur.kind;
        advance(p);
        long rhs = parse_factor(p);
        if (op == TK_STAR) v *= rhs;
        else if (rhs == 0) { p->error = 1; return 0; }   /* sifira bolme */
        else v /= rhs;
    }
    return v;
}

static long parse_expr(struct parser *p) {
    long v = parse_term(p);
    while (p->cur.kind == TK_PLUS || p->cur.kind == TK_MINUS) {
        enum tok_kind op = p->cur.kind;
        advance(p);
        long rhs = parse_term(p);
        if (op == TK_PLUS) v += rhs; else v -= rhs;
    }
    return v;
}

static int eval(const char *src, long *out) {
    struct parser p;
    lexer_init(&p.lx, src);
    p.error = 0;
    advance(&p);
    long v = parse_expr(&p);
    if (p.error || p.cur.kind != TK_END) return 0;   /* arta kalan cop => reddet */
    *out = v;
    return 1;
}

int main(void) {
    struct lexer lx;
    lexer_init(&lx, "12 + 3*4");
    printf("tokens for '12 + 3*4':");
    for (;;) {
        struct token t = lexer_next(&lx);
        printf(" %s", tok_name(t.kind));
        if (t.kind == TK_NUM) printf("(%ld)", t.value);
        if (t.kind == TK_END || t.kind == TK_ERR) break;
    }
    putchar('\n');

    const char *tests[] = { "2+3*4-(1+1)", "10/(2+3)", "-(3+4)*2", "2++3", "1/0" };
    for (size_t i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        long r;
        if (eval(tests[i], &r)) printf("%-14s = %ld\n", tests[i], r);
        else                    printf("%-14s -> error (rejected)\n", tests[i]);
    }
    return 0;
}
