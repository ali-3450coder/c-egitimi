/* line_proto.c — M15.1 Bolum 6 Sv4: bir byte akisindan MESAJLARI geri kazanma (framing).
 *
 * stream_boundaries.c TCP'nin mesaj siniri vermedigini kanitladi. Cozum
 * FRAMING'dir. Bu, HERHANGI bir bolunmeyi tolere eden saglam bir alma tamponuyla
 * newline-ayirici framing uygular: baytlar keyfi parcalar halinde gelir, bir
 * tampona eklenir ve tam satirlar (her '\n'e kadar) mesaj olarak cikarilir -
 * artakalan kismi satir bir sonraki read icin tamponda kalir. Satir
 * protokollerinin (HTTP istek satirlari, SMTP, Redis RESP) teli tam olarak boyle
 * ayristirdigi budur (M15.2 HTTP koprusu).
 *
 * Sertlestirme: bir maksimum satir uzunlugu bellegi sinirlar; boylece bir karsi
 * taraf asla '\n' gondermeyen sinirsiz bir satirla bizi tuketemez (bir
 * slowloris/DoS varyanti - Bolum 8).
 *
 * Kasitli olarak patolojik bir yazma bolunmesiyle bir socketpair uzerinde surulur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            line_proto.c -o line_proto
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_LINE 1024                       /* sinir: bundan uzun satirlari reddet */

typedef struct {
    char buf[MAX_LINE];
    size_t len;                             /* su an tamponlanan bayt */
} line_reader;

/* `n` ham bayt ekle; her tam '\n'-sonlandirmali satiri cikar ve yazdir.
 * Basaride 0, bir satir MAX_LINE'i asacaksa -1 (protokol suistimali) doner. */
static int feed(line_reader *lr, const char *data, size_t n, int *out_count) {
    for (size_t i = 0; i < n; i++) {
        if (data[i] == '\n') {
            lr->buf[lr->len] = '\0';
            printf("  message: \"%s\"\n", lr->buf);
            (*out_count)++;
            lr->len = 0;                    /* sonraki mesaj icin sifirla */
        } else {
            if (lr->len >= MAX_LINE - 1) {
                fprintf(stderr, "  line exceeds %d bytes -> rejected (DoS guard)\n", MAX_LINE);
                return -1;
            }
            lr->buf[lr->len++] = data[i];
        }
    }
    return 0;
}

int main(void) {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) != 0) { perror("socketpair"); return 1; }

    /* Gonderen 3 mantiksal mesaj yazar ama onlari yazma sinirlari boyunca
     * PATOLOJIK boler - mesaj-ortasi, yazma-basina-coklu - okuyucuyu zorlamak icin. */
    const char *chunks[] = { "hel", "lo\nwor", "ld\nfin", "al\n" };
    for (size_t i = 0; i < sizeof chunks / sizeof chunks[0]; i++)
        write(sv[0], chunks[i], strlen(chunks[i]));
    shutdown(sv[0], SHUT_WR);               /* okuyucuya EOF sinyali ver */

    line_reader lr = { .len = 0 };
    int count = 0;
    char tmp[8];                            /* minik read tamponu: cok sayida kisa read'i zorlar */
    for (;;) {
        ssize_t r = read(sv[1], tmp, sizeof tmp);
        if (r < 0) { if (errno == EINTR) continue; perror("read"); break; }
        if (r == 0) break;                  /* EOF */
        if (feed(&lr, tmp, (size_t)r, &count) != 0) break;
    }
    printf("recovered %d messages from a pathologically split stream -> %s\n",
           count, count == 3 ? "OK: framing robust to any split" : "BUG");
    close(sv[0]);
    close(sv[1]);
    return 0;
}
