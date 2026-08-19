#ifndef GLM_H
#define GLM_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * glm — Novel Algorithm Variants in C
 * Public API for all 10 algorithms. See docs/ for details.
 * ============================================================ */

/* ---------- 1. Block Quicksort ----------
 * 3-way Bentley-McIlroy partitioning with insertion-sort cutoff
 * for small blocks. In-place, O(n log n) avg, stable on equal keys. */
void glm_block_quicksort(int *a, size_t n);

/* ---------- 2. Lazy Fibonacci Heap ----------
 * Decrease-key in O(1) amortized via lazy cascading cuts.
 * Min-rooted forest with mark bits. */
typedef struct glm_fib_node glm_fib_node;
typedef struct glm_fib_heap  glm_fib_heap;

glm_fib_heap *glm_fib_create(void);
void          glm_fib_destroy(glm_fib_heap *h);
glm_fib_node *glm_fib_insert(glm_fib_heap *h, int key);
int           glm_fib_min(const glm_fib_heap *h);
int           glm_fib_extract_min(glm_fib_heap *h);
void          glm_fib_decrease_key(glm_fib_heap *h, glm_fib_node *node, int new_key);

/* ---------- 3. XOR Linked List ----------
 * One pointer per node via XOR of prev/next addresses.
 * O(1) bidirectional traversal, half the pointer storage. */
typedef struct glm_xor_node glm_xor_node;
typedef struct glm_xor_list glm_xor_list;

glm_xor_list *glm_xor_create(void);
void          glm_xor_destroy(glm_xor_list *l);
void          glm_xor_push_front(glm_xor_list *l, int val);
void          glm_xor_push_back(glm_xor_list *l, int val);
size_t        glm_xor_size(const glm_xor_list *l);
/* Fills out[] with up to cap elements in forward order; returns count. */
size_t        glm_xor_to_array(const glm_xor_list *l, int *out, size_t cap);

/* ---------- 4. Bloom-Cuckoo Filter ----------
 * Cuckoo-table backing with deletable counts.
 * Supports insert, lookup, and delete (unlike a plain Bloom filter). */
typedef struct glm_bloom_cuckoo glm_bloom_cuckoo;

glm_bloom_cuckoo *glm_bc_create(size_t capacity, size_t num_fingerprints);
void              glm_bc_destroy(glm_bloom_cuckoo *f);
bool              glm_bc_insert(glm_bloom_cuckoo *f, const void *key, size_t len);
bool              glm_bc_lookup(const glm_bloom_cuckoo *f, const void *key, size_t len);
bool              glm_bc_delete(glm_bloom_cuckoo *f, const void *key, size_t len);

/* ---------- 5. Skip B-tree ----------
 * B-tree whose nodes use skip-list fanout for O(log n) search.
 * Combines cache-friendly block layout with probabilistic skip levels. */
typedef struct glm_skipbtree glm_skipbtree;

glm_skipbtree *glm_sbt_create(size_t node_capacity);
void           glm_sbt_destroy(glm_skipbtree *t);
bool           glm_sbt_insert(glm_skipbtree *t, int key);
bool           glm_sbt_contains(const glm_skipbtree *t, int key);
size_t         glm_sbt_size(const glm_skipbtree *t);

/* ---------- 6. Wavelet Rank ----------
 * Wavelet tree supporting rank(c, pos) in O(log sigma).
 * rank = count of symbol c in a[0..pos). */
typedef struct glm_wavelet glm_wavelet;

glm_wavelet *glm_wt_build(const int *a, size_t n, int sigma);
void         glm_wt_destroy(glm_wavelet *w);
size_t       glm_wt_rank(const glm_wavelet *w, int c, size_t pos);

/* ---------- 7. Persistent Treap ----------
 * Treap with path-copying persistence across versions.
 * Each insert/delete returns a new root; old versions stay valid. */
typedef struct glm_treap_node glm_treap_node;
typedef struct glm_treap      glm_treap;

glm_treap *glm_treap_create(void);
void       glm_treap_destroy(glm_treap *t);
/* Returns a new version root; the treap tracks the latest version. */
glm_treap_node *glm_treap_insert(glm_treap *t, int key);
glm_treap_node *glm_treap_delete(glm_treap *t, int key);
bool             glm_treap_contains(const glm_treap_node *root, int key);
size_t           glm_treap_inorder(const glm_treap_node *root, int *out, size_t cap);

/* ---------- 8. MPMC Ring Buffer ----------
 * Lock-free multi-producer multi-consumer bounded queue.
 * Single slot array, head/tail advanced with atomic CAS. */
typedef struct glm_ring glm_ring;

glm_ring *glm_ring_create(size_t capacity);
void      glm_ring_destroy(glm_ring *r);
bool      glm_ring_push(glm_ring *r, int val);
bool      glm_ring_pop(glm_ring *r, int *out);
size_t    glm_ring_size(const glm_ring *r);

/* ---------- 9. Rabin-Karp Rolling Search ----------
 * Rolling hash with double-modulus collision guard.
 * Returns index of first match of pattern in text, or -1. */
long glm_rk_search(const char *text, size_t text_len,
                   const char *pattern, size_t pat_len);

/* ---------- 10. Union-Find with Path Halving ----------
 * Path halving + union by rank (no full compression).
 * Near-constant amortized (inverse Ackermann). */
typedef struct glm_uf glm_uf;

glm_uf *glm_uf_create(size_t n);
void    glm_uf_destroy(glm_uf *u);
size_t  glm_uf_find(glm_uf *u, size_t x);
bool    glm_uf_union(glm_uf *u, size_t x, size_t y);
size_t  glm_uf_components(const glm_uf *u);

#ifdef __cplusplus
}
#endif
#endif /* GLM_H */
