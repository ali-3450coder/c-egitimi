/* floyd_warshall.c — DINAMIK PROGRAMLAMA, TUM-CIFTLER en-kisa yollar.
 * {0..k} ara dugumleri dikkate alinarak d[i][j]:
 *   d_k[i][j] = min( d_{k-1}[i][j],  d_{k-1}[i][k] + d_{k-1}[k][j] ).
 * Bir komsuluk MATRISI uzerinde uc ic ice dongu: O(V^3) zaman, O(V^2) bellek.
 * Acimasizca basit ve yogun graph'lar icin is atidir - ama o O(V^3), saldirgan-
 * kontrollu graph boyutlarinda bir DoS yuzeyidir (Bolum 8). */
#include <stdio.h>
#include <limits.h>

#define V 4
#define INF (INT_MAX / 2)     /* /2 ki INF + INF int'i tasamasin */

int main(void) {
    int d[V][V];
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            d[i][j] = (i == j) ? 0 : INF;

    /* yonlu agirlikli kenarlar */
    d[0][1] = 3; d[0][3] = 7;
    d[1][0] = 8; d[1][2] = 2;
    d[2][0] = 5; d[2][3] = 1;
    d[3][0] = 2;

    for (int k = 0; k < V; k++)               /* dugum k'yi ara dugum olarak izin ver */
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    printf("all-pairs shortest paths:\n     ");
    for (int j = 0; j < V; j++) printf("%5d", j);
    putchar('\n');
    for (int i = 0; i < V; i++) {
        printf("%3d: ", i);
        for (int j = 0; j < V; j++) {
            if (d[i][j] >= INF) printf("%5s", "INF");
            else                printf("%5d", d[i][j]);
        }
        putchar('\n');
    }
    return 0;
}
