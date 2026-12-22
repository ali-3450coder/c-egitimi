/* level_vs_edge.c - M15.2 Bolum 5: epoll level-triggered (LT) vs edge-triggered (ET).
 *
 * epoll hazir-olma durumunu iki moddan biriyle raporlar ve bunlari
 * karistirmak 1 numarali epoll hatasidir:
 *   LEVEL-triggered (varsayilan): veri kaldigi surece epoll_wait fd'yi rapor
 *     etmeye devam eder. Bir kez okuyup geri donebilirsin; hicbir sey kaybolmaz.
 *   EDGE-triggered (EPOLLET): epoll_wait fd'yi YALNIZCA gecis aninda (yeni veri
 *     geldi) rapor eder. Onu tek seferde EAGAIN'e kadar BOSALTMAZSAN, kalan
 *     baytlar seni tekrar UYANDIRMAZ -> takilan baglanti / asili kalma.
 *
 * ET daha hizlidir (daha az uyanma) ama non-blocking fd'ler + EAGAIN'e kadar-oku
 * dongusu ZORUNLU kilar. Bu dosya farki veriyle onceden yuklenmis bir
 * socketpair uzerinde kanitlar: ayni fd'yi once LT sonra ET kaydeder ve tek bir
 * kisa okuma icin uyanmalari sayar.
 *
 * Derleme: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            level_vs_edge.c -o level_vs_edge
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/epoll.h>

static void set_nonblocking(int fd) {
    int fl = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, fl | O_NONBLOCK);
}

/* rd'yi `mode` ile kaydet, sonra TEK bir kisa okuma yap ve epoll_wait'in
 * fd'yi hala kac kez daha hazir raporladigini gor (her biri 100ms timeout, en fazla 3 yoklama). */
static int count_wakeups(int rd, uint32_t mode, const char *label) {
    int ep = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN | mode, .data = { .fd = rd } };
    epoll_ctl(ep, EPOLL_CTL_ADD, rd, &ev);

    int wakeups = 0;
    int did_short_read = 0;
    for (int probe = 0; probe < 3; probe++) {
        struct epoll_event out;
        int n = epoll_wait(ep, &out, 1, 100);   /* 100ms timeout */
        if (n <= 0) break;                        /* baska rapor yok */
        wakeups++;
        if (!did_short_read) {
            char b[4];
            ssize_t r = read(rd, b, sizeof b);    /* tamponlanan baytlarin sadece 4'unu oku */
            (void)r;
            did_short_read = 1;                   /* kalanini bilerek okumadan birak */
        }
    }
    printf("%-6s: epoll_wait reported ready %d time(s) after a partial read\n", label, wakeups);
    close(ep);
    return wakeups;
}

int main(void) {
    /* Iki bagimsiz socketpair, her biri ayni veriyle onceden yuklenmis. */
    const char *data = "AAAAAAAAAAAAAAAA";   /* 16 bayt; sadece 4'unu okuyoruz */

    int lt[2], et[2];
    socketpair(AF_UNIX, SOCK_STREAM, 0, lt);
    socketpair(AF_UNIX, SOCK_STREAM, 0, et);
    write(lt[1], data, strlen(data));
    write(et[1], data, strlen(data));
    set_nonblocking(lt[0]);
    set_nonblocking(et[0]);

    int lt_wakes = count_wakeups(lt[0], 0,        "LT");      /* level-triggered */
    int et_wakes = count_wakeups(et[0], EPOLLET,  "ET");      /* edge-triggered  */

    printf("=> LT keeps reporting leftover data (%d); ET fires once (%d) -> ET MUST drain to EAGAIN\n",
           lt_wakes, et_wakes);
    close(lt[0]); close(lt[1]); close(et[0]); close(et[1]);
    return 0;
}
