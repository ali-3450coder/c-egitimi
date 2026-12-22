/* nonblocking.c - M15.2 Bolum 5: O_NONBLOCK ve EAGAIN sozlesmesi.
 *
 * Bloklayan bir soket cagrisi (accept/read/write) ilerleyene kadar thread'i
 * PARK EDER - M15.1'in baglanti-basina-tek-thread modelini zorlayan sey budur.
 * O_NONBLOCK ayari sozlesmeyi degistirir: BLOKLAYACAK bir cagri onun yerine
 * hemen -1 doner ve errno == EAGAIN (== EWOULDBLOCK) olur. Bu, olay-gudumlu
 * sunucularin temelidir: tek bir thread "bu fd hazir mi?" diye sorar ve asla
 * yavas bir ucta takilip kalmaz (epoll ardindan bu soruyu ayni anda binlerce
 * fd icin yanitlar - epoll_echo.c).
 *
 * Bekleyen baglantisi olmayan bir dinleme soketinde gosterildi: accept sonsuza
 * kadar asili kalmak yerine EAGAIN doner.
 *
 * Derleme: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            nonblocking.c -o nonblocking
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* Bir fd'yi non-blocking moda cevir (flag'lerinin oku-degistir-yaz islemi). */
static int set_nonblocking(int fd) {
    int fl = fcntl(fd, F_GETFL, 0);
    if (fl < 0) return -1;
    return fcntl(fd, F_SETFL, fl | O_NONBLOCK);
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
    set_nonblocking(srv);

    /* Baglanan istemci yok, yani BLOKLAYAN bir accept burada sonsuza kadar
     * asili kalirdi. Non-blocking olarak hemen EAGAIN ile doner. */
    errno = 0;
    int conn = accept(srv, NULL, NULL);
    if (conn < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
        printf("accept on empty queue -> EAGAIN (errno=%d): would block, returned instead\n", errno);
        printf("=> non-blocking lets ONE thread poll many fds without stalling (-> epoll)\n");
    } else {
        printf("unexpected: accept returned %d errno=%d (%s)\n", conn, errno, strerror(errno));
        if (conn >= 0) close(conn);
    }
    close(srv);
    return 0;
}
