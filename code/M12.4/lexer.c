/* lexer.c - lexer.h icin tanimlar. Kucuk bir FSM: bosluklari atla, sonra ya bir
 * sayi tara (rakam dizisi, tasma korumasiyla) ya da tek-karakterlik bir operator
 * token'i uret. M12.4. */
#include "lexer.h"
#include <ctype.h>
#include <limits.h>

void lexer_init(struct lexer *lx, const char *src) {
    lx->src = src;
    lx->pos = 0;
}

const char *tok_name(enum tok_kind k) {
    switch (k) {
        case TK_END:    return "END";
        case TK_NUM:    return "NUM";
        case TK_PLUS:   return "PLUS";
        case TK_MINUS:  return "MINUS";
        case TK_STAR:   return "STAR";
        case TK_SLASH:  return "SLASH";
        case TK_LPAREN: return "LPAREN";
        case TK_RPAREN: return "RPAREN";
        case TK_ERR:    return "ERR";
    }
    return "?";
}

struct token lexer_next(struct lexer *lx) {
    while (lx->src[lx->pos] == ' ' || lx->src[lx->pos] == '\t') lx->pos++;

    struct token t = { TK_END, 0 };
    char c = lx->src[lx->pos];
    if (c == '\0') return t;

    if (isdigit((unsigned char)c)) {
        long v = 0;
        while (isdigit((unsigned char)lx->src[lx->pos])) {
            int d = lx->src[lx->pos] - '0';
            if (v > (LONG_MAX - d) / 10) { t.kind = TK_ERR; return t; }  /* tasma (M02) */
            v = v * 10 + d;
            lx->pos++;
        }
        t.kind = TK_NUM;
        t.value = v;
        return t;
    }

    lx->pos++;
    switch (c) {
        case '+': t.kind = TK_PLUS;   break;
        case '-': t.kind = TK_MINUS;  break;
        case '*': t.kind = TK_STAR;   break;
        case '/': t.kind = TK_SLASH;  break;
        case '(': t.kind = TK_LPAREN; break;
        case ')': t.kind = TK_RPAREN; break;
        default:  t.kind = TK_ERR;    break;
    }
    return t;
}
