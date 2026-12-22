/* regex_nfa.c — bir DURUM KUMESI olarak simule edilen NFA ile LINEER regex
 * eslestirme (Thompson insasi, literal/'.' atomlariyla ve istege bagli '*' ile
 * sinirli). Geri-izleme yerine, NFA'nin ayni anda icinde olabilecegi TUM
 * durumlari izler ve metin uzerinde tek gecisle es-adimli ilerletiriz: O(n*m),
 * asla ustel degil. Sonlu-otomat motorlarinin (RE2) ReDoS'a bagisik olmasinin
 * sebebi tam olarak budur; geri-izlemeli eslestirici (regex_backtrack_naive.c)
 * ise patlar. M12.4 Bolum 5/Bolum 8. */
#include <stdio.h>
#include <string.h>

#define MAXM 64

/* Deseni atomlara derle: her atom, istege bagli bir yildizla birlikte bir
 * karakter (ya da '.') olur. Atom sayisi m'i doner, cok uzunsa -1. */
static int compile(const char *pat, char *ch, int *star, int max) {
    int m = 0;
    for (size_t i = 0; pat[i]; i++) {
        if (m >= max) return -1;
        ch[m] = pat[i];
        if (pat[i + 1] == '*') { star[m] = 1; i++; } else star[m] = 0;
        m++;
    }
    return m;
}

/* Epsilon-kapanisi: bir yildiz atomu atlanabilir (sifir tekrar). */
static void add_state(int s, int m, const int *star, char *active) {
    if (active[s]) return;
    active[s] = 1;
    if (s < m && star[s]) add_state(s + 1, m, star, active);
}

/* pat tum metni eslerse 1, eslemezse 0, derleme hatasinda -1 doner.
 * *work = incelenen (aktif durum, girdi karakteri) ciftlerinin sayisi (n*m ile
 * sinirli). */
static int nfa_match(const char *pat, const char *text, unsigned long *work) {
    char ch[MAXM];
    int  star[MAXM];
    int  m = compile(pat, ch, star, MAXM);
    if (m < 0) return -1;

    char cur[MAXM + 1] = {0}, nxt[MAXM + 1];
    add_state(0, m, star, cur);
    for (size_t i = 0; text[i]; i++) {
        memset(nxt, 0, sizeof nxt);
        for (int s = 0; s < m; s++) {
            if (!cur[s]) continue;
            (*work)++;
            if (ch[s] == '.' || ch[s] == text[i]) {
                if (star[s]) add_state(s, m, star, nxt);      /* tekrarla veya ilerle */
                else         add_state(s + 1, m, star, nxt);  /* ilerle */
            }
        }
        memcpy(cur, nxt, sizeof cur);
    }
    return cur[m];     /* kabul durumuna ulasildi mi? */
}

int main(void) {
    struct { const char *pat, *text; } cases[] = {
        { "a*b", "aaab" }, { "a*b", "b" }, { "a.c", "abc" },
        { "a*", "aaaa" }, { "a*b", "aaac" },
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        unsigned long w = 0;
        int r = nfa_match(cases[i].pat, cases[i].text, &w);
        printf("  /%s/ on \"%s\" -> %s (work=%lu)\n",
               cases[i].pat, cases[i].text, r ? "match" : "no match", w);
    }

    /* geri-izleyiciyi patlatan dusmanca girdi burada LINEER kalir */
    const char *pat = "a*a*a*a*a*a*b";   /* 6 yildiz + b */
    char text[31];
    memset(text, 'a', 30);
    text[30] = '\0';                     /* a^30, 'b' yok -> esleme yok */
    unsigned long w = 0;
    int r = nfa_match(pat, text, &w);
    printf("  ADVERSARIAL /%s/ on a^30: %s, work=%lu (LINEAR)\n",
           pat, r ? "match" : "no match", w);
    return 0;
}
