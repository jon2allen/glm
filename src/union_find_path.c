/* 10. Union-Find with Path Halving
 * Path halving + union by rank (no full compression).
 * During find, every other node on the path is linked to its
 * grandparent, flattening the tree incrementally without the
 * two-pass recursion of full path compression. Amortized
 * complexity is the same inverse-Ackermann bound. */
#include "glm.h"
#include <stdlib.h>

struct glm_uf {
    size_t *parent;
    size_t *rank;
    size_t  n;
    size_t  components;
};

glm_uf *glm_uf_create(size_t n) {
    if (n == 0) return NULL;
    glm_uf *u = calloc(1, sizeof(*u));
    if (!u) return NULL;
    u->parent = malloc(n * sizeof(size_t));
    u->rank = calloc(n, sizeof(size_t));
    if (!u->parent || !u->rank) { free(u->parent); free(u->rank); free(u); return NULL; }
    for (size_t i = 0; i < n; i++) u->parent[i] = i;
    u->n = n;
    u->components = n;
    return u;
}

void glm_uf_destroy(glm_uf *u) {
    if (!u) return;
    free(u->parent);
    free(u->rank);
    free(u);
}

size_t glm_uf_find(glm_uf *u, size_t x) {
    if (!u || x >= u->n) return (size_t)-1;
    /* path halving: link every other node to its grandparent */
    while (u->parent[x] != x) {
        u->parent[x] = u->parent[u->parent[x]];  /* halve */
        x = u->parent[x];
    }
    return x;
}

bool glm_uf_union(glm_uf *u, size_t x, size_t y) {
    if (!u || x >= u->n || y >= u->n) return false;
    size_t rx = glm_uf_find(u, x);
    size_t ry = glm_uf_find(u, y);
    if (rx == ry) return false;  /* already same set */
    /* union by rank */
    if (u->rank[rx] < u->rank[ry]) {
        u->parent[rx] = ry;
    } else if (u->rank[rx] > u->rank[ry]) {
        u->parent[ry] = rx;
    } else {
        u->parent[ry] = rx;
        u->rank[rx]++;
    }
    u->components--;
    return true;
}

size_t glm_uf_components(const glm_uf *u) {
    return u ? u->components : 0;
}
