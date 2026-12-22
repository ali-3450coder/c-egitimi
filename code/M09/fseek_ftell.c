/* fseek_ftell.c - rastgele erisim: sabit boyutlu kayitlar yaz, sonra oncekileri
 * taramak yerine fseek(i * sizeof(rec)) ile dogrudan i'inci kayida atla. ftell
 * mevcut bayt ofsetini bildirir. Bu O(1) seek, sabit boyutlu kayitlarin basit
 * disk-ustu veritabanlarinin temeli olmasinin sebebidir. M09 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FNAME "m09_seek.tmp"

struct rec { int id; double score; };   /* id'den sonra 4 dolgu bayti (M08 Bolum 8.1) */

int main(void)
{
    FILE *f = fopen(FNAME, "w+b");        /* oku+yaz, bosa kadar kirp */
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    /* memset DOLGUYU da sifirlar: aksi halde fwrite belirsiz dolgu baytlarini
     * diske yazar -> M08 Bolum 8.1 bilgi sizintisi (Valgrind isaretler). */
    struct rec recs[4];
    memset(recs, 0, sizeof recs);
    for (int i = 0; i < 4; i++) {
        recs[i].id = i;
        recs[i].score = 1.0 + 0.5 * i;
    }
    if (fwrite(recs, sizeof recs[0], 4, f) != 4) {
        fprintf(stderr, "fwrite: short\n");
        fclose(f);
        return EXIT_FAILURE;
    }

    long target = 2;                      /* dogrudan 2. kayit indeksine atla */
    if (fseek(f, target * (long)sizeof(struct rec), SEEK_SET) != 0) {
        perror("fseek");
        fclose(f);
        return EXIT_FAILURE;
    }
    printf("offset after seek to record 2 = %ld\n", ftell(f));

    struct rec r;
    if (fread(&r, sizeof r, 1, f) != 1) {
        fprintf(stderr, "fread: short\n");
        fclose(f);
        return EXIT_FAILURE;
    }
    printf("record[2] = {id=%d, score=%.1f}  (sizeof rec=%zu)\n",
           r.id, r.score, sizeof(struct rec));

    fclose(f);
    remove(FNAME);
    return 0;
}
