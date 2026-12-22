/* leak_note.c — M16.3 Sv4: ASLR neden ROP'u once-leak problemine cevirir.
 *
 * ETIK CERCEVE (Bolum 12): savunmaci/analiz gosterimi. Exploit yok.
 *
 * Her M16.3 exploit'i `setarch -R` (ASLR KAPALI) altinda calisti; boylece adresler
 * sabitti. Gercek dunyada ASLR ACIKtir: kod segmenti (PIE ile), stack ve libc, her
 * calismada rastgele tabanlara yuklenir. Bu yuzden sabit-kodlu bir gadget/fonksiyon
 * adresi bir sonraki calistirmada yanlistir - dolayisiyla modern bir ROP saldirisi
 * ONCE bir runtime adresi sizdirmali (bir format-string %p [M16.1], bir sinir-disi
 * okuma, ya da bir baslatilmamis-bellek acigi ile), gercek gadget konumlarini
 * hesaplamali, SONRA zinciri kurmalidir.
 *
 * Bu program birkac adres yazdirir. -pie -fPIE ile derle ve ASLR acikken (yani
 * setarch -R OLMADAN) IKI kez calistir: kod ve libc adresleri her calismada
 * degisir, ama GORELI offset'leri sabit kalir - ki tek bir leak'in bir saldirgana
 * geri kazandirdigi tam olarak budur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pie -fPIE leak_note.c -o leak_note
 * Run  : ./leak_note ; ./leak_note      (karsilastir - ASLR altinda adresler degisir)
 */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

static void some_code(void) { /* yalnizca adresini almak icin bir sembol */ }

int main(void) {
    /* Fonksiyon-isaretcisi BITLERINI bir tam sayiya kopyala. ISO C, bir fonksiyon
     * isaretcisini void* gibi bir nesne isaretcisine cast etmeyi yasaklar
     * (genislikleri farkli olabilir); bu yuzden memcpy, bir kod adresini sayisal
     * incelemenin tasinabilir, -Wpedantic-temiz yoludur. */
    void (*code_fp)(void) = &some_code;
    int  (*libc_fp)(const char *) = &puts;
    uintptr_t code_addr = 0, libc_addr = 0;
    memcpy(&code_addr, &code_fp, sizeof code_addr);
    memcpy(&libc_addr, &libc_fp, sizeof libc_addr);

    printf("code (&some_code): 0x%012" PRIxPTR "  (PIE base + fixed offset)\n", code_addr);
    printf("libc (&puts)     : 0x%012" PRIxPTR "  (libc base + fixed offset)\n", libc_addr);
    printf("run me twice without setarch -R: both change; a leak of ONE recovers the base.\n");
    return 0;
}
