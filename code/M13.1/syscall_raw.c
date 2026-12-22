/* syscall_raw.c - cekirdege sormanin iki yolu: glibc WRAPPER'i (getpid()) ve HAM
 * syscall() arayuzu, ayrica basarisizligin errno uzerinden nasil raporlandigi. Bir
 * sistem cagrisi, user space'ten cekirdege acilan tek kapidir; glibc her birini
 * basarisizlikta errno'yu ayarlayan bir C fonksiyonuyla sarar. M13.1. [PLATFORM: Linux] */
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main(void) {
    pid_t a = getpid();                 /* syscall etrafindaki glibc wrapper'i */
    long  b = syscall(SYS_getpid);      /* numarayla ham syscall */
    printf("getpid() wrapper     = %d\n", (int)a);
    printf("syscall(SYS_getpid)  = %ld  (same pid: %s)\n", b, (long)a == b ? "yes" : "no");

    /* errno gosterimi: basarisiz bir syscall errno'yu ayarlar; wrapper -1 doner. */
    errno = 0;
    int fd = open("/no/such/path/zzz", O_RDONLY);
    if (fd < 0) {
        printf("open() failed: errno=%d -> \"%s\"\n", errno, strerror(errno));
        perror("open");                 /* ayni bilgi, stderr'e */
    } else {
        close(fd);
    }
    return 0;
}
