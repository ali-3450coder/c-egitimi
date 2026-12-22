/* connect_refused.c — M15.1 Bolum 5/Bolum 7: ag hatalari normal kontrol akisidir.
 *
 * Yerel cagrilarin aksine, her ag islemi surecinin disindaki sebeplerle
 * basarisiz olabilir: dinleyen yok (ECONNREFUSED), makine kapali
 * (EHOSTUNREACH/ETIMEDOUT), karsi taraf kayboldu (ECONNRESET/EPIPE). Saglam kod
 * her donus degerini kontrol eder ve errno'yu okur (M09 koprusu), asla basari
 * varsaymaz. Burada dinleyeni OLMAYAN bir porta connect() eder ve reddi crash
 * yerine temizce ele aliriz.
 *
 * Bonus: kapanmis bir karsi tarafa yazmak varsayilan olarak SIGPIPE teslim eder
 * (sureci oldurur). Sunucular MSG_NOSIGNAL / SIGPIPE'i yok sayar (M13.2 koprusu)
 * ve EPIPE'i veri olarak ele alir - karsi tarafin baglantisini kesmesi asla
 * sunucuyu dusurmemeli.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            connect_refused.c -o connect_refused
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void) {
    /* SIGPIPE'i yok say ki kapanmis bir karsi tarafa yazma bizi oldurmek yerine
     * EPIPE donsun (sunucu-sertlestirme varsayilani). */
    signal(SIGPIPE, SIG_IGN);

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return 1; }

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port = htons(1);                 /* port 1: neredeyse kesin dinleyen yok */

    errno = 0;
    int rc = connect(fd, (struct sockaddr *)&sa, sizeof sa);
    if (rc != 0) {
        printf("connect to 127.0.0.1:1 failed as expected: errno=%d (%s)\n",
               errno, strerror(errno));
        printf("handled cleanly (no crash) -> %s\n",
               errno == ECONNREFUSED ? "ECONNREFUSED: no listener" : "other network error");
    } else {
        printf("unexpectedly connected\n");
    }
    close(fd);
    return 0;
}
