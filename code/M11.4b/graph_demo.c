/* graph_demo.c — ayni yonsuz graph uzerinde BFS (seviye seviye) vs DFS (once
 * derine), bir dongu dahil ('seen' korumasi ikisini de sonlandirir).
 * M11.4b Bolum 5. */
#include <stdio.h>
#include "graph.h"

static void print_v(int v, void *ctx)
{
    (void)ctx;
    printf(" %d", v);
}

int main(void)
{
    struct graph *g = graph_new(6);
    if (g == NULL) {
        return 1;
    }
    /* 0-1, 0-2, 1-3, 2-3 (dongu 0-1-3-2-0), 3-4, 4-5 */
    graph_add_undirected(g, 0, 1);
    graph_add_undirected(g, 0, 2);
    graph_add_undirected(g, 1, 3);
    graph_add_undirected(g, 2, 3);
    graph_add_undirected(g, 3, 4);
    graph_add_undirected(g, 4, 5);

    printf("BFS from 0:");
    graph_bfs(g, 0, print_v, NULL);
    putchar('\n');

    printf("DFS from 0:");
    graph_dfs(g, 0, print_v, NULL);
    putchar('\n');

    graph_free(g);
    return 0;
}
