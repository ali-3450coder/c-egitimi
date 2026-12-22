/* proc_inspect.c - /proc, cekirdegin bir surece acilan penceresidir: her dosyanin
 * okundugunda uretildigi sanal bir dosya sistemi. /proc/self/ cagiran surece
 * isaret eder. /proc/self/status'tan birkac alan cekiyoruz ve ham argv'yi
 * /proc/self/cmdline'dan okuyoruz (argumanlar NUL byte'lariyla ayrilir). ps, top
 * ve strace verilerini boyle alir. M13.1. [PLATFORM: Linux-ozgu] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) { perror("open /proc/self/status"); return 1; }
    char line[256];
    while (fgets(line, sizeof line, f)) {
        if (!strncmp(line, "Name:", 5) || !strncmp(line, "Pid:", 4) ||
            !strncmp(line, "PPid:", 5) || !strncmp(line, "VmRSS:", 6))
            fputs(line, stdout);
    }
    fclose(f);

    f = fopen("/proc/self/cmdline", "r");      /* argv, '\0' ile birlestirilmis */
    if (f) {
        char buf[256];
        size_t n = fread(buf, 1, sizeof buf - 1, f);
        buf[n] = '\0';
        printf("cmdline[0] = %s\n", buf);
        fclose(f);
    }
    return 0;
}
