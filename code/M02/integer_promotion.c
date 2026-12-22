/* integer_promotion.c - "olagan aritmetik donusumler" iyi-tanimli ama
 * sezgiye aykiri sonuclar uretir. Bunlar UB degildir; tam olarak standardin
 * dayattigi seydir, isirmalarinin sebebi de budur. M02 Bolum 5.
 *
 * Donusumler ACIK yapilmistir; boylece dosya -Wsign-compare/-Wconversion
 * altinda temiz derlenirken mekanizmayi yine de gosterir. */
#include <stdio.h>
#include <stddef.h>

int main(void)
{
    /* (1) signed vs unsigned: int operand karsilastirmadan ONCE unsigned'a
     * cevrilir, boylece -1 UINT_MAX olur. Ortuk hal (s < u) -Wsign-compare'in
     * uyardigi seydir - bkz. sign_compare_naive.c. */
    int s = -1;
    unsigned u = 1u;
    printf("(unsigned)(-1) = %u  =>  (-1 < 1u) evaluates as %s\n",
           (unsigned)s, ((unsigned)s < u) ? "true" : "false");

    /* (2) char/short aritmetikten once int'e yukseltilir (promote):
     * 200+100 = 300, 255'te sarmaz (wrap), cunku toplama int icinde olur. */
    unsigned char a = 200;
    unsigned char b = 100;
    printf("(unsigned char)200 + 100 = %d  (promoted to int, no wrap)\n", a + b);

    /* (3) size_t unsigned'dir: sifirin altina cikarma dev bir degere alt-tasar
     * (underflow). Bu, hicbir zaman bitmeyen klasik ters-dongu hatasinin
     * `for (size_t i = n-1; i >= 0; i--)` arkasindaki motordur. */
    printf("(size_t)0 - 1 = %zu  (underflow, not -1)\n", (size_t)0 - 1);
    return 0;
}
