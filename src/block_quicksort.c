/* 1. Block Quicksort
 * 3-way Bentley-McIlroy partitioning with insertion-sort cutoff.
 * Equal keys cluster in the middle partition; small subarrays
 * fall back to insertion sort to avoid recursion overhead. */
#include "glm.h"

#define INSERTION_CUTOFF 16

static void isort(int *a, size_t n) {
    for (size_t i = 1; i < n; i++) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

/* 3-way partition: [lo..lt) < pivot, [lt..gt] == pivot, (gt..hi] > pivot */
static void partition3(int *a, long lo, long hi, long *lt, long *gt) {
    int pivot = a[lo + (hi - lo) / 2];
    long i = lo;
    *lt = lo;
    *gt = hi;
    while (i <= *gt) {
        if (a[i] < pivot) {
            int t = a[i]; a[i] = a[*lt]; a[*lt] = t;
            (*lt)++;
            i++;
        } else if (a[i] > pivot) {
            int t = a[i]; a[i] = a[*gt]; a[*gt] = t;
            (*gt)--;
        } else {
            i++;
        }
    }
}

static void qsort3(int *a, long lo, long hi) {
    while (lo < hi) {
        if (hi - lo < INSERTION_CUTOFF) {
            isort(a + lo, (size_t)(hi - lo + 1));
            return;
        }
        long lt, gt;
        partition3(a, lo, hi, &lt, &gt);
        /* Recurse on smaller side, loop on larger (tail-call optimization) */
        if (lt - lo < hi - gt) {
            qsort3(a, lo, lt - 1);
            lo = gt + 1;
        } else {
            qsort3(a, gt + 1, hi);
            hi = lt - 1;
        }
    }
}

void glm_block_quicksort(int *a, size_t n) {
    if (a && n > 1) qsort3(a, 0, (long)n - 1);
}
