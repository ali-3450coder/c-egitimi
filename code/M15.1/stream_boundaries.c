/* stream_boundaries.c — M15.1 Bolum 5/Bolum 7: TCP'nin mesaj siniri YOKTUR.
 *
 * Yaygin bir yanlis zihinsel model: "her send() bir mesajdir ve karsi taraf onu
 * butun recv() eder." YANLIS. TCP bir byte AKISIDIR. Buradaki istemci UC ayri
 * write() yapar ("AAA","BBB","CCC"); sunucunun tek read()'i cok siklikla 9
 * baytin tamamini birlesik ("AAABBBCCC") doner, ya da onlari keyfi boler.
 * Cekirdek (ve Nagle algoritmasi) yazmalari serbestce birlestirebilir ya da
 * parcalayabilir.
 *
 * Sonuc: her TCP protokolu FRAMING gerektirir - bir uzunluk on-eki ya da bir
 * ayirici - akistan mesajlari geri kazanmak icin (line_proto.c'ye bak). Sinir
 * varsaymak gercek bir interop/guvenlik bug sinifidir (request smuggling, M12.4 Bolum 8).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            stream_boundaries.c -o stream_boundaries
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

static void nap(long ms) { struct timespec t = { 0, ms * 1000000L }; nanosleep(&t, NULL); }

static void client(uint16_t port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof sa) != 0) { perror("connect"); _exit(1); }

    write(fd, "AAA", 3);                    /* uc ayri uygulama "mesaji" */
    write(fd, "BBB", 3);
    write(fd, "CCC", 3);
    nap(50);                                /* cekirdege teslim icin zaman ver */
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port = htons(0);
    bind(srv, (struct sockaddr *)&sa, sizeof sa);
    listen(srv, 16);
    socklen_t sl = sizeof sa;
    getsockname(srv, (struct sockaddr *)&sa, &sl);
    uint16_t port = ntohs(sa.sin_port);

    pid_t kid = fork();
    if (kid == 0) { close(srv); client(port); }

    nap(80);                                /* once ucunun de gelmesine izin ver */
    int conn = accept(srv, NULL, NULL);
    char buf[64] = {0};
    ssize_t n = read(conn, buf, sizeof buf - 1);   /* TEK read */
    printf("client sent 3 writes: \"AAA\" \"BBB\" \"CCC\"\n");
    printf("server's single read() got %zd bytes: \"%s\"\n", n, buf);
    printf("=> %s\n", n == 9 ? "COALESCED: no message boundary -> framing required"
                             : "split differently -> still no boundary guarantee");
    close(conn);
    close(srv);
    waitpid(kid, NULL, 0);
    return 0;
}
