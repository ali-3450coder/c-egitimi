/* route_planner.c — M12.3a Bolum 11 MINI-PROJE: en-kisa rota planlayicisi.
 *
 * Kucuk bir yol agi (negatif-olmayan seyahat sureleri) uzerinde Dijkstra, bir
 * oncul (predecessor) dizisiyle yol yeniden-kurma ile - M11.4b'nin bfs_path'inin
 * agirlikli genellemesi. Kendi kendine yeter: bir komsuluk matrisi arti bir
 * O(V^2) select-min dongusu (harici heap yok); boylece bastan sona okunur. Buyuk
 * seyrek graph'lar icin O((V+E) log V) uzere pqheap.c'nin min-heap'ini takarsin.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            route_planner.c -o route_planner
 */
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define N 6
#define INF (INT_MAX / 2)

static const char *city[N] = {"A", "B", "C", "D", "E", "F"};

int main(void) {
    int w[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            w[i][j] = (i == j) ? 0 : INF;

    /* yonsuz yollar: {from, to, dakika} */
    int roads[][3] = {
        {0, 1, 7}, {0, 2, 9}, {0, 5, 14}, {1, 2, 10},
        {1, 3, 15}, {2, 3, 11}, {2, 5, 2}, {3, 4, 6}, {4, 5, 9},
    };
    for (size_t k = 0; k < sizeof roads / sizeof roads[0]; k++) {
        int a = roads[k][0], b = roads[k][1], c = roads[k][2];
        w[a][b] = c;
        w[b][a] = c;
    }

    int  dist[N], parent[N];
    bool done[N] = {false};
    for (int i = 0; i < N; i++) { dist[i] = INF; parent[i] = -1; }

    int src = 0, dst = 4;
    dist[src] = 0;
    for (int iter = 0; iter < N; iter++) {
        int u = -1, best = INF;
        for (int i = 0; i < N; i++)
            if (!done[i] && dist[i] < best) { best = dist[i]; u = i; }
        if (u < 0) break;                       /* gerisi ulasilamaz */
        done[u] = true;
        for (int v = 0; v < N; v++)
            if (w[u][v] < INF && dist[u] + w[u][v] < dist[v]) {
                dist[v] = dist[u] + w[u][v];
                parent[v] = u;
            }
    }

    printf("shortest %s -> %s = %d minutes\n", city[src], city[dst], dist[dst]);

    int path[N], len = 0;                        /* dst'yi src'ye geri kur */
    for (int v = dst; v != -1; v = parent[v]) path[len++] = v;
    printf("route:");
    for (int i = len - 1; i >= 0; i--) printf(" %s", city[path[i]]);
    putchar('\n');
    return 0;
}
