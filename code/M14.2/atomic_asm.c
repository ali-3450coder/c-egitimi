/* atomic_asm.c — M14.2 Bolum 5: "atomik"in komut seviyesindeki maliyeti.
 *
 * M14.1'in asm_probe.c'si duz `counter++`i -O2'de `add QWORD PTR [rip],1` olarak
 * gostermisti - TEK komut, ama `lock` oneki YOK, bu yuzden cekirdekler arasi
 * atomik degil. Burada uc varyant farki gosterir:
 *   inc_relaxed / inc_seqcst : ikisi de x86-64'te `lock xadd` (ya da `lock add`) uretir.
 *   load_acq / store_rel     : x86'da duz mov (bellek modeli siradan hizali
 *                              load/store icin zaten acquire/release verir);
 *                              siralama fazladan bir komutta degil, DERLEYICI
 *                              fence'inde yasar.
 *
 * ANAHTAR ICGORU: x86-64'te relaxed vs seq_cst atomik RMW AYNI `lock` komutunu
 * kullanir - memory_order farklari fazladan bir atomiklik oneki hakkinda degil,
 * derleyici/CPU YENIDEN-SIRALAMASI (fence'ler) hakkindadir. Zayif-sirali
 * ISA'larda (ARM) siralamalar gercekten farkli bariyer komutlari uretir.
 *
 * Incele: gcc -O2 -S -masm=intel atomic_asm.c -o atomic_asm.s
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            atomic_asm.c -o atomic_asm
 */
#include <stdio.h>
#include <stdatomic.h>

_Atomic long g = 0;                       /* extern linkage: RMW'yi gorunur tut */

void inc_relaxed(void) { atomic_fetch_add_explicit(&g, 1, memory_order_relaxed); }
void inc_seqcst(void)  { atomic_fetch_add_explicit(&g, 1, memory_order_seq_cst); }
long load_acq(void)    { return atomic_load_explicit(&g, memory_order_acquire); }
void store_rel(long v) { atomic_store_explicit(&g, v, memory_order_release); }

int main(void) {
    inc_relaxed();
    inc_seqcst();
    store_rel(load_acq() + 1);
    printf("g = %ld  (see lock xadd in `gcc -O2 -S -masm=intel atomic_asm.c`)\n",
           atomic_load(&g));
    return 0;
}
