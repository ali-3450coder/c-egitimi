/* http_server.c — M15.2 Bolum 5: minimal ama dogru bir HTTP/1.1 istek/yanit.
 *
 * Tum tier'i bir araya getirir: bir soket bir byte AKISI tasir (M15.1); bu
 * yuzden bir HTTP isteginin FRAMING'i vardir - baslik blogu "\r\n\r\n" nobetci
 * (sentinel) dizisinde biter. Onu gorene kadar okuruz (asla bir read == bir
 * istek varsaymadan), istek satirini ("GET /path HTTP/1.1") tokenize ederek
 * (M12.4 lexer fikri) ayristiririz ve govdenin nerede bittigini istemcinin
 * bilmesi icin acik bir Content-Length ile iyi-bicimli bir yanit yazariz.
 *
 * Kendi kendine yeter: forklu bir istemci ham bir istek gonderir. Yazdirilan
 * porta karsi gercek bir tarayici/curl ile de test edilebilir (bloklayan, tek
 * istek, sonra cikar - eszamanli surum icin epoll_http.c'ye bak).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            http_server.c -o http_server
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

/* Baslik-sonu nobetcisi "\r\n\r\n"e ya da tampon dolana kadar oku. Okunan bayti
 * (>0), ya da hata/EOF'ta <=0 doner. Keyfi read bolunmelerine dayaniklidir. */
static ssize_t read_request(int fd, char *buf, size_t cap) {
    size_t len = 0;
    while (len < cap - 1) {
        ssize_t r = read(fd, buf + len, cap - 1 - len);
        if (r <= 0) break;
        len += (size_t)r;
        buf[len] = '\0';
        if (strstr(buf, "\r\n\r\n") != NULL) break;   /* baslik blogu tamamlandi */
    }
    return (ssize_t)len;
}

static void client(uint16_t port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    const char *req = "GET /hello HTTP/1.1\r\nHost: localhost\r\nUser-Agent: demo\r\n\r\n";
    write(fd, req, strlen(req));
    char buf[512] = {0};
    ssize_t n = read(fd, buf, sizeof buf - 1);
    if (n > 0) printf("client got response:\n%s\n", buf);
    fflush(stdout);                  /* _exit oncesi flush: cocugun stdout'u tam-tamponlu (M13.1) */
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
    printf("http_server: listening on http://127.0.0.1:%u (try: curl http://127.0.0.1:%u/hello)\n",
           port, port);
    fflush(stdout);                  /* fork ONCESI tamponu bosalt: cocuk devralip yeniden yaymamali (M13.1) */

    pid_t kid = fork();
    if (kid == 0) { close(srv); client(port); }

    int conn = accept(srv, NULL, NULL);
    char req[2048] = {0};
    read_request(conn, req, sizeof req);

    /* Istek satirini ilk satiri tokenize ederek ayristir (M12.4 fikri). */
    char method[8] = {0}, path[256] = {0}, version[16] = {0};
    sscanf(req, "%7s %255s %15s", method, path, version);
    printf("server parsed: method=%s path=%s version=%s\n", method, path, version);

    const char *body = "Hello from a hand-written C HTTP server\n";
    char resp[512];
    int rn = snprintf(resp, sizeof resp,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s", strlen(body), body);
    write(conn, resp, (size_t)rn);
    close(conn);
    close(srv);

    waitpid(kid, NULL, 0);
    printf("done: served one HTTP request\n");
    return 0;
}
