/* ptrace_mini.c - Sv4: minimal ptrace tabanli bir syscall tracer (strace'in
 * arka planda nasil calistigi).
 *
 * Child'da fork() + PTRACE_TRACEME, ardindan parent'ta her syscall giris/cikisinda
 * duran bir PTRACE_SYSCALL dongusu. Bu, yama ptrace_scope=1 altinda calisir cunku
 * bir parent HER ZAMAN kendi child'ini trace edebilir (ptrace_scope=1'in yasakladigi
 * sey alakasiz bir PID'ye attach etmektir).
 *
 * Bolum 8 koprusu (anti-debug): PTRACE_TRACEME ayni zamanda en basit ANTI-debugging
 * primitifidir - kendisine cagiran bir surec, *ikinci* bir attach'i (bir debugger'i)
 * EPERM ile basarisiz kilar, dolayisiyla program analiz edildigini tespit edebilir.
 * Savunmacilar kacamak ornekleri tanimak icin bunu bilmek zorundadir.
 *
 * Build: gcc -g -O2 ptrace_mini.c -o ptrace_mini   [PLATFORM: Linux] */

#define _GNU_SOURCE
#include <stdio.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <sys/user.h>
#include <unistd.h>

int main(void)
{
    pid_t child = fork();
    if (child < 0) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        /* tracee: trace edilmeye izin ver, sonra kucuk bir programi exec et */
        if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) < 0) {
            perror("PTRACE_TRACEME");
            _exit(1);
        }
        execlp("echo", "echo", "[tracee] hello", (char *)NULL);
        perror("execlp");
        _exit(1);
    }

    /* tracer: child cikana kadar syscall-stop'lari say */
    int status;
    long stops = 0;
    if (waitpid(child, &status, 0) < 0)   /* exec sonrasi ilk durus */
        return 1;

    while (1) {
        if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) < 0)
            break;                        /* child gitti */
        if (waitpid(child, &status, 0) < 0)
            break;
        if (WIFEXITED(status))
            break;
        stops++;                          /* giris ve cikis ayri ayri birer durus sayilir */
    }

    printf("[tracer] observed %ld syscall-stops in the child\n", stops);
    return 0;
}
