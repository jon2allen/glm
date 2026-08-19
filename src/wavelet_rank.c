/* 6. Wavelet Rank
 * Wavelet tree supporting rank(c, pos) in O(log sigma).
 * rank(c, pos) = count of symbol c in a[0..pos).
 * Each internal node splits the alphabet in half; a bitvector
 * records which side each element falls on. Rank descends the
 * tree, remapping the position at each level. */
#include "glm.h"
#include <stdlib.h>
#include <string.h>

typedef struct wt_node {
    struct wt_node *left;     /* symbols < mid */
    struct wt_node *right;    /* symbols >= mid */
    uint8_t *bits;            /* 1 if symbol went right */
    size_t  *rank0;           /* prefix counts of 0-bits (cumulative) */
    size_t   len;
    int      lo, hi;          /* alphabet range [lo, hi] */
} wt_node;

struct glm_wavelet {
    wt_node *root;
    int      sigma;
};

static wt_node *build(const int *a, size_t n, int lo, int hi) {
    if (n == 0 || lo > hi) return NULL;
    wt_node *node = calloc(1, sizeof(*node));
    node->lo = lo;
    node->hi = hi;
    node->len = n;
    node->bits = calloc(n, sizeof(uint8_t));
    node->rank0 = calloc(n + 1, sizeof(size_t));
    if (lo == hi) {
        /* leaf: all symbols equal, no split needed */
        for (size_t i = 0; i < n; i++) node->rank0[i + 1] = i + 1;
        return node;
    }
    int mid = lo + (hi - lo) / 2;
    /* partition: left = symbols <= mid, right = symbols > mid */
    int *left_arr = malloc(n * sizeof(int));
    int *right_arr = malloc(n * sizeof(int));
    size_t lc = 0, rc = 0;
    for (size_t i = 0; i < n; i++) {
        if (a[i] <= mid) {
            node->bits[i] = 0;
            left_arr[lc++] = a[i];
            node->rank0[i + 1] = node->rank0[i] + 1;
        } else {
            node->bits[i] = 1;
            right_arr[rc++] = a[i];
            node->rank0[i + 1] = node->rank0[i];
        }
    }
    int child_hi_left = mid;
    int child_lo_right = mid + 1;
    node->left = build(left_arr, lc, lo, child_hi_left);
    node->right = build(right_arr, rc, child_lo_right, hi);
    free(left_arr);
    free(right_arr);
    return node;
}

glm_wavelet *glm_wt_build(const int *a, size_t n, int sigma) {
    if (!a || n == 0 || sigma <= 0) return NULL;
    glm_wavelet *w = calloc(1, sizeof(*w));
    w->sigma = sigma;
    int lo = 0, hi = sigma - 1;
    /* tighten range to actual min/max */
    for (size_t i = 0; i < n; i++) {
        if (a[i] < lo) lo = a[i];
        if (a[i] > hi) hi = a[i];
    }
    w->root = build(a, n, lo, hi);
    return w;
}

static size_t rank_rec(const wt_node *node, int c, size_t pos) {
    if (!node || pos == 0) return 0;
    if (node->lo == node->hi) {
        /* leaf: if c matches, all positions up to pos are c */
        return (node->lo == c) ? pos : 0;
    }
    int mid = node->lo + (node->hi - node->lo) / 2;
    if (c <= mid) {
        /* went left: new pos = count of 0-bits in [0, pos) */
        size_t new_pos = node->rank0[pos];
        return rank_rec(node->left, c, new_pos);
    } else {
        /* went right: new pos = pos - count of 0-bits = count of 1-bits */
        size_t new_pos = pos - node->rank0[pos];
        return rank_rec(node->right, c, new_pos);
    }
}

size_t glm_wt_rank(const glm_wavelet *w, int c, size_t pos) {
    if (!w || !w->root) return 0;
    return rank_rec(w->root, c, pos);
}

static void wt_free(wt_node *node) {
    if (!node) return;
    wt_free(node->left);
    wt_free(node->right);
    free(node->bits);
    free(node->rank0);
    free(node);
}

void glm_wt_destroy(glm_wavelet *w) {
    if (!w) return;
    wt_free(w->root);
    free(w);
}
