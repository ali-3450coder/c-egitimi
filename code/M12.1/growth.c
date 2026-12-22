/* growth.c — ampirik Big-O. n geometrik olarak buyurken O(n), O(log n) ve
 * O(n^2) icin ilkel islem sayisini say; boylece asimptotik fark GORULUR, inanca
 * dayanmaz. Bu moduldeki her "hangi siralama?" kararinin arkasindaki sezgi
 * budur (M12.1 Bolum 3). */
#include <stdio.h>
#include <stddef.h>

static unsigned long ops_linear(size_t n) {
    unsigned long c = 0;
    for (size_t i = 0; i < n; i++) c++;
    return c;
}

static unsigned long ops_log(size_t n) {
    unsigned long c = 0;
    while (n > 1) { n /= 2; c++; }
    return c;
}

static unsigned long ops_quad(size_t n) {
    unsigned long c = 0;
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < n; j++)
            c++;
    return c;
}

int main(void) {
    printf("%8s %12s %8s %14s\n", "n", "O(n)", "O(log n)", "O(n^2)");
    for (size_t n = 16; n <= 4096; n *= 4)
        printf("%8zu %12lu %8lu %14lu\n",
               n, ops_linear(n), ops_log(n), ops_quad(n));
    return 0;
}
