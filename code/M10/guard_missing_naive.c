/* guard_missing_naive.c - NAIF / DERLENMEZ. Guard'i olmayan bir header'i iki
 * kez include eder; preprocessor govdesini korukorune iki kez yapistirir ve
 * 'struct gadget'i yeniden tanimlar. Derleyici tam yeniden-tanimlama hatasini yakalar.
 * Cozum: header'a bir include guard ekle. M10 Bolum 7. */
#include "guard_missing_naive.h"
#include "guard_missing_naive.h"   /* ikinci yapistirma -> redefinition hatasi */

int main(void)
{
    struct gadget g = { .x = 1 };
    return g.x - 1;
}
