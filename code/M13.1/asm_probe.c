/* asm_probe.c - incelendi, CALISTIRILMADI. Su komutla derle:
 *     gcc -O2 -S -masm=intel asm_probe.c -o asm_probe.s
 * boylece cekirdege acilan gercek kapiyi gor: x86-64 Linux syscall ABI'si cagri
 * numarasini rax'a koyar ve 'syscall' komutunu calistirir, bu da ring 0'a tuzaklar.
 * Inline assembly kullaniyoruz ki opcode'un kendisi gorunsun (duz bir syscall() cagrisi
 * yalnizca glibc'ye bir call gosterirdi). M13.1 Bolum 5. [PLATFORM: Linux x86-64] */
#define _GNU_SOURCE
#include <sys/syscall.h>

long raw_getpid(void) {
    long ret;
    __asm__ volatile ("syscall"
                      : "=a"(ret)                 /* donus degeri rax'ta */
                      : "a"((long)SYS_getpid)     /* syscall numarasi rax'ta */
                      : "rcx", "r11", "memory");  /* syscall tarafindan bozulur */
    return ret;
}
