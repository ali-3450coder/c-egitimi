/* bitwise_ops.c - bir flags kelimesi uzerinde dort bit deyimi
 * (set/clear/toggle/test). Bit islemleri neden: bircok boolean'i tek bir
 * tamsayiya paketle - kompakt depolama ve donanim register'larinin ana dili
 * (M08). M03 Bolum 3. */
#include <stdio.h>

/* Flag'ler tek-bitlik maskeler olarak. Kelime icin 'unsigned' kullanmak,
 * uint8_t'nin -Wconversion altinda tetikleyecegi daraltma (narrowing)
 * donusumlerinden kacinir. */
enum { FLAG_READ = 1u << 0, FLAG_WRITE = 1u << 1, FLAG_EXEC = 1u << 2 };

int main(void)
{
    unsigned flags = 0;

    flags |= FLAG_READ | FLAG_WRITE;          /* bit'leri SET et */
    printf("set   R|W : 0x%02X\n", flags);

    flags &= ~(unsigned)FLAG_WRITE;           /* bir bit'i CLEAR et */
    printf("clear W   : 0x%02X\n", flags);

    flags ^= FLAG_EXEC;                        /* bir bit'i TOGGLE et */
    printf("toggle X  : 0x%02X\n", flags);

    /* Bir bit'i TEST et: maskele, sonra 0 ile karsilastir. '!= 0' temiz bir
     * 0/1 uretir. */
    printf("READ set? %d   WRITE set? %d   EXEC set? %d\n",
           (flags & FLAG_READ)  != 0,
           (flags & FLAG_WRITE) != 0,
           (flags & FLAG_EXEC)  != 0);
    return 0;
}
