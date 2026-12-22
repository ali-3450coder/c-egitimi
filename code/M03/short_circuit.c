/* short_circuit.c - && ve || soldan-saga degerlendirilir ve erkenden DURUR;
 * sag operand hic calismayabilir. Sol operanddan sonra bir sequence point
 * vardir, bu yuzden onun yan etkileri once tamamlanir. M02 safeint demosunun
 * cagriyi yazdirmadan ayirmak zorunda kalmasinin sebebi budur.
 * M03 Bolum 3/Bolum 7. */
#include <stdio.h>

static int calls = 0;

/* Yan etkili bir operand: calistigini kaydeder, sonra 'ret' doner. */
static int effect(int ret, const char *tag)
{
    calls++;
    printf("  effect(%s) ran -> %d\n", tag, ret);
    return ret;
}

int main(void)
{
    puts("&& : if left is false, right is NOT evaluated");
    if (effect(0, "A") && effect(1, "B")) {   /* B hic calismaz */
        puts("  => both true");
    } else {
        puts("  => not both");
    }
    printf("calls = %d (B skipped)\n\n", calls);

    puts("|| : if left is true, right is NOT evaluated");
    if (effect(1, "C") || effect(1, "D")) {   /* D hic calismaz */
        puts("  => at least one true");
    }
    printf("calls = %d (D skipped)\n", calls);
    return 0;
}
