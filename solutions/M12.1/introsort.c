/* introsort.c — M12.1 Bolum 11 MINI-PROJE: INTROSORT (Musser, 1997).
 *
 * quicksort_killer.c'nin algoritmik-karmasiklik saldirisina karsi savunma.
 * Kendi ozyineleme derinligini izleyerek quicksort'un ortalama hizini VE
 * heapsort'un en-kotu-durum GARANTISINI birlikte verir:
 *   - derinlik 2*floor(log2 n) altinda kaldigi surece quicksort (uc'un-medyani);
 *   - derinlik o siniri asinca, mevcut alt-aralik HEAPSORT ile bitirilir -
 *     girdi ne olursa olsun toplami O(n log n) ile sinirlar;
 *   - kucuk bir esigin altindaki alt-araliklar EKLEME SIRALAMASIYLA biter
 *     (ozyineleme yukunden ucuz ve cache-dostu).
 * Bu, esasen libstdc++ std::sort'un yaptigi seydir. Savunmayi, naif quicksort'u
 * ezen AYNI sirali-girdi saldirisini siralayarak ve karsilastirma sayisinin
 * O(n^2) degil O(n log n) kaldigini gostererek kanitliyoruz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            introsort.c -o introsort
 */
#include <stdio.h>
#include <stdlib.h>

#define SMALL 16   /* bu boyut ve altindaki alt-araliklar: ekleme siralamasi */

static void swap_i(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static int floor_log2(size_t n) {
    int l = 0;
    while (n > 1) { n >>= 1; l++; }
    return l;
}

/* ---- a[lo..hi) uzerinde ekleme siralamasi ---- */
static void insertion(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    for (size_t i = lo + 1; i < hi; i++) {
        int key = a[i];
        size_t j = i;
        while (j > lo) {
            (*cmps)++;
            if (a[j - 1] <= key) break;
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

/* ---- a[lo..hi) uzerinde heapsort (alt-aralikta max-heap) ---- */
static void sift_down(int *a, size_t lo, size_t start, size_t n,
                      unsigned long *cmps) {
    size_t root = start;
    for (;;) {
        size_t child = 2 * (root - lo) + 1 + lo;
        if (child - lo >= n) break;
        if (child - lo + 1 < n) {
            (*cmps)++;
            if (a[child + 1] > a[child]) child++;
        }
        (*cmps)++;
        if (a[root] >= a[child]) break;
        swap_i(&a[root], &a[child]);
        root = child;
    }
}

static void heap_range(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    size_t n = hi - lo;
    if (n < 2) return;
    size_t i = n / 2;
    while (i-- > 0) sift_down(a, lo, lo + i, n, cmps);
    size_t end = n;
    while (end-- > 1) {
        swap_i(&a[lo], &a[lo + end]);
        sift_down(a, lo, lo, end, cmps);
    }
}

/* ---- quicksort bolme (uc'un-medyani) ---- */
static void move_median_to_end(int *a, size_t lo, size_t hi) {
    size_t mid = lo + (hi - lo) / 2, last = hi - 1;
    if (a[lo]  > a[mid])  swap_i(&a[lo],  &a[mid]);
    if (a[lo]  > a[last]) swap_i(&a[lo],  &a[last]);
    if (a[mid] > a[last]) swap_i(&a[mid], &a[last]);
    swap_i(&a[mid], &a[last]);
}

static size_t partition_lomuto(int *a, size_t lo, size_t hi,
                               unsigned long *cmps) {
    int pivot = a[hi - 1];
    size_t i = lo;
    for (size_t j = lo; j + 1 < hi; j++) {
        (*cmps)++;
        if (a[j] <= pivot) { swap_i(&a[i], &a[j]); i++; }
    }
    swap_i(&a[i], &a[hi - 1]);
    return i;
}

/* depth_limit ASAGI sayar; 0'a ulasinca heapsort'a gecer. */
static void intro_rec(int *a, size_t lo, size_t hi, int depth_limit,
                      unsigned long *cmps) {
    while (hi - lo > SMALL) {
        if (depth_limit == 0) {            /* quicksort cok derine gitti: gec */
            heap_range(a, lo, hi, cmps);
            return;
        }
        depth_limit--;
        move_median_to_end(a, lo, hi);
        size_t p = partition_lomuto(a, lo, hi, cmps);
        /* kucuk yariya ozyinele, buyugunde dongu: O(log n) stack */
        if (p - lo < hi - (p + 1)) {
            intro_rec(a, lo, p, depth_limit, cmps);
            lo = p + 1;
        } else {
            intro_rec(a, p + 1, hi, depth_limit, cmps);
            hi = p;
        }
    }
    insertion(a, lo, hi, cmps);            /* kucuk kuyrugu bitir */
}

void introsort(int *a, size_t n, unsigned long *cmps) {
    if (n < 2) return;
    intro_rec(a, 0, n, 2 * floor_log2(n), cmps);
}

static int is_sorted(const int *a, size_t n) {
    for (size_t i = 1; i < n; i++) if (a[i] < a[i - 1]) return 0;
    return 1;
}

int main(void) {
    enum { N = 2000 };
    int *attack = malloc(N * sizeof *attack);   /* katil: sirali girdi */
    if (!attack) return 1;
    for (size_t i = 0; i < N; i++) attack[i] = (int)i;

    unsigned long cmps = 0;
    introsort(attack, N, &cmps);

    unsigned long nlogn = (unsigned long)N * (unsigned long)floor_log2(N);
    printf("introsort on the SORTED attack input (N=%d)\n", N);
    printf("  comparisons = %lu  (n*log2 n = %lu; naive quicksort did ~n^2/2 = %lu)\n",
           cmps, nlogn, (unsigned long)N * (N - 1) / 2);
    printf("  sorted = %d\n", is_sorted(attack, N));

    free(attack);
    return 0;
}
