/* asm_probe.c - incelenir, CALISTIRILMAZ. Su komutla derle:
 *     gcc -O2 -S -masm=intel asm_probe.c -o asm_probe.s
 * tablo-tabanli bir FSM'in kalbini gormek icin: her girdi karakteri basina tek
 * bir indexed tablo yuklemesi (state, class) -> sonraki state. Girdi yapisi
 * uzerinde dallanma yok - tablo-tabanli otomatlarin hem hizli hem kolay
 * denetlenebilir olmasinin sebebi (M12.4 Bolum 5). */
#include <stdint.h>

uint8_t fsm_step(const uint8_t *table, uint8_t state, uint8_t cls) {
    return table[state * 16u + cls];
}
