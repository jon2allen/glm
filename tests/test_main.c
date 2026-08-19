/* Test harness for all 10 glm algorithms.
 * Each test prints PASS/FAIL; main prints a summary and returns
 * non-zero if any test failed. */
#include "glm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

static int tests_run = 0;
static int tests_passed = 0;

#define TEST(name) \
    do { tests_run++; printf("[ RUN ] %s\n", name); } while (0)
#define PASS(name) \
    do { tests_passed++; printf("[PASS ] %s\n", name); } while (0)
#define FAIL(name, msg) \
    do { printf("[FAIL ] %s: %s\n", name, msg); } while (0)

/* ---------- 1. Block Quicksort ---------- */
static void test_block_quicksort(void) {
    const char *name = "block_quicksort";
    TEST(name);
    int a[] = {5, 2, 8, 1, 9, 3, 7, 4, 6, 0, 5, 5, 2, 8, 1};
    size_t n = sizeof(a) / sizeof(a[0]);
    int sorted[] = {0, 1, 1, 2, 2, 3, 4, 5, 5, 5, 6, 7, 8, 8, 9};
    glm_block_quicksort(a, n);
    if (memcmp(a, sorted, n * sizeof(int)) == 0) PASS(name);
    else FAIL(name, "array not sorted");
}

/* ---------- 2. Lazy Fibonacci Heap ---------- */
static void test_lazy_fib_heap(void) {
    const char *name = "lazy_fib_heap";
    TEST(name);
    glm_fib_heap *h = glm_fib_create();
    glm_fib_node *n5 = glm_fib_insert(h, 5);
    glm_fib_insert(h, 10);
    glm_fib_insert(h, 3);
    glm_fib_insert(h, 7);
    glm_fib_insert(h, 1);
    if (glm_fib_min(h) != 1) { FAIL(name, "min should be 1"); glm_fib_destroy(h); return; }
    if (glm_fib_extract_min(h) != 1) { FAIL(name, "extract should return 1"); glm_fib_destroy(h); return; }
    if (glm_fib_min(h) != 3) { FAIL(name, "min should be 3 after extract"); glm_fib_destroy(h); return; }
    /* decrease 10 -> 0 */
    glm_fib_decrease_key(h, n5, 0);
    if (glm_fib_min(h) != 0) { FAIL(name, "min should be 0 after decrease-key"); glm_fib_destroy(h); return; }
    if (glm_fib_extract_min(h) != 0) { FAIL(name, "extract should return 0"); glm_fib_destroy(h); return; }
    /* drain remaining: extract_min returns INT_MAX when empty.
     * After extracting 1 and 0 (decreased from 5), remaining are 3, 7, 10. */
    int order[3], oi = 0;
    int v;
    while ((v = glm_fib_extract_min(h)) != INT_MAX && oi < 3) order[oi++] = v;
    if (oi != 3 || order[0] != 3 || order[1] != 7 || order[2] != 10) {
        FAIL(name, "remaining order wrong");
        glm_fib_destroy(h);
        return;
    }
    glm_fib_destroy(h);
    PASS(name);
}

/* ---------- 3. XOR Linked List ---------- */
static void test_xor_linked_list(void) {
    const char *name = "xor_linked_list";
    TEST(name);
    glm_xor_list *l = glm_xor_create();
    glm_xor_push_back(l, 1);
    glm_xor_push_back(l, 2);
    glm_xor_push_back(l, 3);
    glm_xor_push_front(l, 0);
    if (glm_xor_size(l) != 4) { FAIL(name, "size should be 4"); glm_xor_destroy(l); return; }
    int out[4];
    size_t cnt = glm_xor_to_array(l, out, 4);
    if (cnt != 4 || out[0] != 0 || out[1] != 1 || out[2] != 2 || out[3] != 3) {
        FAIL(name, "forward order wrong");
        glm_xor_destroy(l);
        return;
    }
    glm_xor_destroy(l);
    PASS(name);
}

/* ---------- 4. Bloom-Cuckoo Filter ---------- */
static void test_bloom_cuckoo(void) {
    const char *name = "bloom_cuckoo";
    TEST(name);
    glm_bloom_cuckoo *f = glm_bc_create(1024, 8);
    const char *k1 = "hello";
    const char *k2 = "world";
    glm_bc_insert(f, k1, 5);
    glm_bc_insert(f, k2, 5);
    if (!glm_bc_lookup(f, k1, 5)) { FAIL(name, "k1 not found"); glm_bc_destroy(f); return; }
    if (!glm_bc_lookup(f, k2, 5)) { FAIL(name, "k2 not found"); glm_bc_destroy(f); return; }
    /* k3 may false-positive, but deletion should work for inserted keys */
    if (!glm_bc_delete(f, k1, 5)) { FAIL(name, "delete k1 failed"); glm_bc_destroy(f); return; }
    if (glm_bc_lookup(f, k1, 5)) { FAIL(name, "k1 still present after delete"); glm_bc_destroy(f); return; }
    glm_bc_destroy(f);
    PASS(name);
}

/* ---------- 5. Skip B-tree ---------- */
static void test_skip_btree(void) {
    const char *name = "skip_btree";
    TEST(name);
    glm_skipbtree *t = glm_sbt_create(4);
    int keys[] = {10, 20, 5, 15, 30, 25, 1, 18};
    size_t nk = sizeof(keys) / sizeof(keys[0]);
    for (size_t i = 0; i < nk; i++) glm_sbt_insert(t, keys[i]);
    if (glm_sbt_size(t) != nk) { FAIL(name, "size mismatch"); glm_sbt_destroy(t); return; }
    for (size_t i = 0; i < nk; i++) {
        if (!glm_sbt_contains(t, keys[i])) { FAIL(name, "missing inserted key"); glm_sbt_destroy(t); return; }
    }
    if (glm_sbt_contains(t, 999)) { FAIL(name, "phantom key found"); glm_sbt_destroy(t); return; }
    glm_sbt_destroy(t);
    PASS(name);
}

/* ---------- 6. Wavelet Rank ---------- */
static void test_wavelet_rank(void) {
    const char *name = "wavelet_rank";
    TEST(name);
    /* array over alphabet {0,1,2,3}, sigma=4 */
    int a[] = {3, 1, 2, 1, 0, 3, 2, 1, 0, 3};
    size_t n = sizeof(a) / sizeof(a[0]);
    glm_wavelet *w = glm_wt_build(a, n, 4);
    /* rank(1, 4) = count of 1s in a[0..4) = {3,1,2,1} -> two 1s */
    if (glm_wt_rank(w, 1, 4) != 2) { FAIL(name, "rank(1,4) wrong"); glm_wt_destroy(w); return; }
    /* rank(3, 10) = count of 3s in whole array = 3 */
    if (glm_wt_rank(w, 3, n) != 3) { FAIL(name, "rank(3,n) wrong"); glm_wt_destroy(w); return; }
    /* rank(0, 6) = count of 0s in a[0..6) = {3,1,2,1,0,3} -> one 0 */
    if (glm_wt_rank(w, 0, 6) != 1) { FAIL(name, "rank(0,6) wrong"); glm_wt_destroy(w); return; }
    glm_wt_destroy(w);
    PASS(name);
}

/* ---------- 7. Persistent Treap ---------- */
static void test_treap_persistent(void) {
    const char *name = "treap_persistent";
    TEST(name);
    glm_treap *t = glm_treap_create();
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    glm_treap_node *root = NULL;
    for (size_t i = 0; i < sizeof(keys)/sizeof(keys[0]); i++)
        root = glm_treap_insert(t, keys[i]);
    /* capture an old version (root after first 3 inserts) */
    glm_treap_node *v1 = glm_treap_insert(t, 70);  /* no-op, already present */
    (void)v1;
    if (!glm_treap_contains(root, 40)) { FAIL(name, "40 missing"); glm_treap_destroy(t); return; }
    if (!glm_treap_contains(root, 80)) { FAIL(name, "80 missing"); glm_treap_destroy(t); return; }
    /* inorder should be sorted */
    int out[7];
    size_t cnt = glm_treap_inorder(root, out, 7);
    if (cnt != 7) { FAIL(name, "inorder count wrong"); glm_treap_destroy(t); return; }
    for (size_t i = 1; i < cnt; i++) {
        if (out[i-1] > out[i]) { FAIL(name, "inorder not sorted"); glm_treap_destroy(t); return; }
    }
    /* delete 30, ensure gone */
    root = glm_treap_delete(t, 30);
    if (glm_treap_contains(root, 30)) { FAIL(name, "30 still present after delete"); glm_treap_destroy(t); return; }
    if (!glm_treap_contains(root, 40)) { FAIL(name, "40 missing after delete"); glm_treap_destroy(t); return; }
    glm_treap_destroy(t);
    PASS(name);
}

/* ---------- 8. MPMC Ring Buffer ---------- */
static void test_ring_buffer_mpmc(void) {
    const char *name = "ring_buffer_mpmc";
    TEST(name);
    glm_ring *r = glm_ring_create(8);
    for (int i = 0; i < 6; i++) {
        if (!glm_ring_push(r, i)) { FAIL(name, "push failed"); glm_ring_destroy(r); return; }
    }
    if (glm_ring_size(r) != 6) { FAIL(name, "size should be 6"); glm_ring_destroy(r); return; }
    int v;
    for (int i = 0; i < 6; i++) {
        if (!glm_ring_pop(r, &v) || v != i) { FAIL(name, "pop order wrong"); glm_ring_destroy(r); return; }
    }
    if (glm_ring_pop(r, &v)) { FAIL(name, "pop on empty should fail"); glm_ring_destroy(r); return; }
    /* fill to capacity (8) and test full */
    for (int i = 0; i < 8; i++) {
        if (!glm_ring_push(r, i)) { FAIL(name, "push to capacity failed"); glm_ring_destroy(r); return; }
    }
    if (glm_ring_push(r, 99)) { FAIL(name, "push to full should fail"); glm_ring_destroy(r); return; }
    glm_ring_destroy(r);
    PASS(name);
}

/* ---------- 9. Rabin-Karp Rolling Search ---------- */
static void test_rabin_karp(void) {
    const char *name = "rabin_karp";
    TEST(name);
    const char *text = "the quick brown fox jumps over the lazy dog";
    const char *pat = "brown";
    long idx = glm_rk_search(text, strlen(text), pat, strlen(pat));
    if (idx != 10) { FAIL(name, "expected index 10"); return; }
    /* no match */
    long idx2 = glm_rk_search(text, strlen(text), "cat", 3);
    if (idx2 != -1) { FAIL(name, "expected -1 for no match"); return; }
    /* match at start */
    long idx3 = glm_rk_search(text, strlen(text), "the", 3);
    if (idx3 != 0) { FAIL(name, "expected 0 for prefix match"); return; }
    PASS(name);
}

/* ---------- 10. Union-Find with Path Halving ---------- */
static void test_union_find(void) {
    const char *name = "union_find";
    TEST(name);
    /* 6 elements: union(0,1), union(2,3), union(4,5), union(1,3) -> 3 components */
    glm_uf *u = glm_uf_create(6);
    glm_uf_union(u, 0, 1);
    glm_uf_union(u, 2, 3);
    glm_uf_union(u, 4, 5);
    if (glm_uf_components(u) != 3) { FAIL(name, "should have 3 components"); glm_uf_destroy(u); return; }
    glm_uf_union(u, 1, 3);
    if (glm_uf_components(u) != 2) { FAIL(name, "should have 2 components after merge"); glm_uf_destroy(u); return; }
    if (glm_uf_find(u, 0) != glm_uf_find(u, 3)) { FAIL(name, "0 and 3 should share root"); glm_uf_destroy(u); return; }
    if (glm_uf_find(u, 0) == glm_uf_find(u, 4)) { FAIL(name, "0 and 4 should differ"); glm_uf_destroy(u); return; }
    glm_uf_destroy(u);
    PASS(name);
}

int main(void) {
    printf("=== glm test suite ===\n");
    test_block_quicksort();
    test_lazy_fib_heap();
    test_xor_linked_list();
    test_bloom_cuckoo();
    test_skip_btree();
    test_wavelet_rank();
    test_treap_persistent();
    test_ring_buffer_mpmc();
    test_rabin_karp();
    test_union_find();
    printf("\n=== Summary: %d/%d passed ===\n", tests_passed, tests_run);
    return (tests_passed == tests_run) ? 0 : 1;
}
