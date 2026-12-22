/* record_store.c - M09 Bolum 6 Sv4: M08-tarzi struct'lari IKILI bir dosyada
 * fwrite + fseek ile sakla ve geri al (O(1) kayit erisimi). UYARI: bir struct'in
 * ham baytlarini yazmak TASINABILIR DEGILDIR - dolgu, endianness ve tip boyutlari
 * derleyiciler/makineler arasinda farklidir (M08 Bolum 8.1). Tek-makine cache'i
 * icin uygun; gercek veri alisverisi icin alan alan serilestir. M09 Bolum 6. */
#include <stdio.h>
#include <stdlib.h>

#define FNAME "m09_records.tmp"

struct player {
    int  id;
    int  score;
    char name[16];
};

int main(void)
{
    struct player players[3] = {
        { 1, 100, "alice" },
        { 2, 250, "bob"   },
        { 3, 175, "carol" },
    };

    FILE *f = fopen(FNAME, "w+b");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    if (fwrite(players, sizeof players[0], 3, f) != 3) {
        fprintf(stderr, "fwrite: short\n");
        fclose(f);
        remove(FNAME);
        return EXIT_FAILURE;
    }

    /* dogrudan 1. kayida (bob) seek yap ve sadece onu geri oku */
    if (fseek(f, 1 * (long)sizeof(struct player), SEEK_SET) != 0) {
        perror("fseek");
        fclose(f);
        remove(FNAME);
        return EXIT_FAILURE;
    }
    struct player p;
    if (fread(&p, sizeof p, 1, f) != 1) {
        fprintf(stderr, "fread: short\n");
        fclose(f);
        remove(FNAME);
        return EXIT_FAILURE;
    }

    printf("record[1]: id=%d score=%d name=%s  (record size=%zu, NOT portable)\n",
           p.id, p.score, p.name, sizeof(struct player));

    fclose(f);
    remove(FNAME);
    return 0;
}
