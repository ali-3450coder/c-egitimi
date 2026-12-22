/* anti_debug.c — M16.6 Bolum 5/Bolum 8: anti-analiz (anti-debug) tekniklerini ANLAMAK.
 *
 * ETIK CERCEVE (Bolum 12): YALNIZCA savunma/analiz. Zararli yazilim, analistleri
 * yavaslatmak icin "bana debugger bagli mi?" diye kontrol eder ve baglisa davranisini
 * degistirir/durur (MITRE ATT&CK T1622 Debugger Evasion). Bunu OGRENMEK, bir analist
 * olarak boyle kontrolleri TANIYIP ATLATABILMEK icindir (gdb'de kontrol degerini
 * degistirmek, ptrace'i patch'lemek). Bu program yalnizca durumu YAZDIRIR; hicbir
 * zararli/gizleme/kacinma eylemi yapmaz.
 *
 * IKI KLASIK KONTROL:
 *   1. ptrace(PTRACE_TRACEME): Bir surece ayni anda yalnizca BIR tracer baglanabilir.
 *      Zaten bir debugger bagliysa, TRACEME -1 doner (EPERM). Malware bunu "izleniyorum"
 *      isareti sayar.
 *   2. /proc/self/status icindeki TracerPid alani: 0 ise izlenmiyor, sifir-disi ise
 *      izleyen surecin PID'i. gdb altinda calistir -> TracerPid != 0 gorursun.
 *
 * ANALISTIN CEVABI: Bu dallari gdb'de tersine cevir (degeri set et), veya statik olarak
 * ptrace cagrisini NOP'la. Yani anti-debug MUTLAK degil, sadece bir engel.
 *
 * Build: gcc -std=c17 -D_GNU_SOURCE -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            anti_debug.c -o anti_debug
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>

/* TracerPid'i /proc/self/status'tan oku. 0 => izlenmiyor. */
static long read_tracer_pid(void) {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) {
        return -1;
    }
    char line[256];
    long pid = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "TracerPid:", 10) == 0) {
            pid = strtol(line + 10, NULL, 10);
            break;
        }
    }
    fclose(f);
    return pid;
}

int main(void) {
    /* Kontrol 1: TracerPid'i ONCE oku (TRACEME'den once; cunku TRACEME'nin kendisi
     * ebeveyni tracer yapar ve bu alani kirletir — gercek bir ptrace inceligi). */
    long tp = read_tracer_pid();
    printf("TracerPid = %ld  -> %s\n", tp, (tp == 0) ? "izlenmiyor" : "IZLENIYOR");

    /* Kontrol 2: PTRACE_TRACEME. Basarisizsa (-1) zaten baska bir tracer bagli demektir.
     * DIKKAT: bu cagri basarili olursa EBEVEYNI tracer yapar -> bundan sonra TracerPid
     * ebeveynin PID'i olur (bu yuzden yukarida ONCE okuduk). */
    long r = ptrace(PTRACE_TRACEME, 0, NULL, NULL);
    if (r == -1) {
        printf("ptrace(TRACEME) = -1  -> baska bir tracer zaten bagli (izleniyoruz)\n");
    } else {
        printf("ptrace(TRACEME) =  0  -> TRACEME oncesinde serbesttik (debugger yoktu)\n");
    }

    printf("DERS: malware bu dallari 'analiz ediliyorum' sayip durabilir; analist gdb'de\n");
    printf("      degeri set ederek veya ptrace'i NOP'layarak kontrolu ATLATIR.\n");
    return 0;
}
