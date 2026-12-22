/* env_args.c - her programin dogumdan getirdigi iki string: argv (komut satiri)
 * ve environment (ortam). argc/argv main'e gelir; ortam ise getenv() ile
 * sorgulanan, setenv() ile degistirilen global 'environ' dizisidir. exec()
 * ikisini de tasir (fork_exec_wait.c). M13.1. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

extern char **environ;          /* POSIX-garantili sembol: ortam */

int main(int argc, char **argv) {
    printf("argc=%d\n", argc);
    for (int i = 0; i < argc; i++)
        printf("  argv[%d] = %s\n", i, argv[i]);

    const char *path = getenv("PATH");
    printf("getenv(PATH): %s\n", path ? "present" : "absent");

    setenv("MYVAR", "42", 1);                  /* 1 = varsa uzerine yaz */
    printf("after setenv, getenv(MYVAR) = %s\n", getenv("MYVAR"));

    int n = 0;
    for (char **e = environ; *e; e++) n++;
    printf("environ has %d entries\n", n);
    return 0;
}
