/* creds.c - bir surec iki kimlik tasir: REAL uid/gid (onu kim baslatti) ve
 * EFFECTIVE uid/gid (cekirdegin izinler icin kontrol ettigi). Siradan
 * programlarda esittirler, ama set-user-ID bir binary sahibinin (orn. root)
 * effective uid'siyle calisir ve baslatanin real uid'sini korur - ayricalik
 * yukseltme yuzeylerinin temeli (Bolum 8, M16). M13.1. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    printf("real uid = %d, effective uid = %d\n", (int)getuid(), (int)geteuid());
    printf("real gid = %d, effective gid = %d\n", (int)getgid(), (int)getegid());
    printf("(real == effective unless this is a setuid/setgid binary)\n");
    return 0;
}
