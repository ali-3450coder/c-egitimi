/* lexer.h - aritmetik ifadeler icin bir tokenizer (sozcuksel cozumleyici),
 * girdi byte'lari uzerinde bir finite state machine (sonlu durum makinesi)
 * olarak modellenmis. KMP DFA fikrinin somut karsiligi (M12.3b Bolum Sv4):
 * karakterleri oku, token uret. calc.c'deki recursive-descent parser'i besler.
 * M12.4. */
#ifndef M12_4_LEXER_H
#define M12_4_LEXER_H

#include <stddef.h>

enum tok_kind {
    TK_END, TK_NUM, TK_PLUS, TK_MINUS, TK_STAR, TK_SLASH, TK_LPAREN, TK_RPAREN, TK_ERR
};

struct token {
    enum tok_kind kind;
    long          value;     /* yalnizca kind == TK_NUM iken anlamli */
};

struct lexer {
    const char *src;
    size_t      pos;
};

void          lexer_init(struct lexer *lx, const char *src);
struct token  lexer_next(struct lexer *lx);
const char   *tok_name(enum tok_kind k);

#endif /* M12_4_LEXER_H */
