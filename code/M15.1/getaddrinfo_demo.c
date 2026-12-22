/* getaddrinfo_demo.c — M15.1 Bolum 5: modern, protokol-bagimsiz isim cozumleme.
 *
 * gethostbyname() KULLANIMDAN KALKMISTIR: yalnizca-IPv4, thread-safe degil (statik
 * bir tampon doner) ve hantal. getaddrinfo() dogru modern API'dir: bir host+servisi
 * kullanima-hazir sockaddr yapilarinin bagli listesine cozer, HEM IPv4 HEM IPv6
 * icin calisir, thread-safe'dir ve hints/results deseniyle socket()/connect()'i
 * dogrudan besler. Listeyi her zaman freeaddrinfo() ile free et.
 *
 * "localhost"u cozer; boylece cevrimdisi/deterministik calisir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            getaddrinfo_demo.c -o getaddrinfo_demo
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main(void) {
    struct addrinfo hints;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;           /* AF_UNSPEC = IPv4 YA DA IPv6 kabul et */
    hints.ai_socktype = SOCK_STREAM;       /* TCP */

    struct addrinfo *res = NULL;
    int rc = getaddrinfo("localhost", "8080", &hints, &res);
    if (rc != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rc));  /* kendi hata fonksiyonu */
        return 1;
    }

    int n = 0;
    for (struct addrinfo *ai = res; ai != NULL; ai = ai->ai_next) {
        char ip[INET6_ADDRSTRLEN] = {0};
        const char *fam = "?";
        if (ai->ai_family == AF_INET) {
            struct sockaddr_in *s4 = (struct sockaddr_in *)ai->ai_addr;
            inet_ntop(AF_INET, &s4->sin_addr, ip, sizeof ip);    /* ikili -> metin */
            fam = "IPv4";
        } else if (ai->ai_family == AF_INET6) {
            struct sockaddr_in6 *s6 = (struct sockaddr_in6 *)ai->ai_addr;
            inet_ntop(AF_INET6, &s6->sin6_addr, ip, sizeof ip);
            fam = "IPv6";
        }
        printf("  result %d: %-4s %s\n", ++n, fam, ip);
    }
    printf("localhost:8080 resolved to %d address(es) [getaddrinfo, IPv4+IPv6]\n", n);
    freeaddrinfo(res);                     /* zorunlu: cekirdek-tahsisli listeyi free et */
    return 0;
}
