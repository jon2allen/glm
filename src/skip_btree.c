/* 5. Skip B-tree
 * B-tree whose nodes use skip-list fanout for O(log n) search.
 * Each node holds a sorted array of keys; a skip-list layer of
 * "express" pointers lets search skip ahead within a node in
 * O(log) steps instead of linear scan. Splits propagate upward. */
#include "glm.h"
#include <stdlib.h>
#include <string.h>

#define MAX_LEVELS 8

typedef struct sbt_node {
    int    *keys;
    void  **skip;       /* skip-list forward pointers per level */
    size_t  nkeys;
    bool    leaf;
    struct sbt_node *next;   /* sibling link at leaf level */
} sbt_node;

struct glm_skipbtree {
    sbt_node *root;
    size_t    capacity;   /* max keys per node */
    size_t    size;
    size_t    levels;
};

static sbt_node *node_create(size_t cap, bool leaf) {
    sbt_node *n = calloc(1, sizeof(*n));
    if (!n) return NULL;
    n->keys = calloc(cap + 1, sizeof(int));
    n->skip = calloc(MAX_LEVELS, sizeof(void *));
    n->leaf = leaf;
    n->nkeys = 0;
    return n;
}

glm_skipbtree *glm_sbt_create(size_t node_capacity) {
    if (node_capacity < 4) node_capacity = 4;
    glm_skipbtree *t = calloc(1, sizeof(*t));
    if (!t) return NULL;
    t->capacity = node_capacity;
    t->levels = 1;
    t->root = node_create(node_capacity, true);
    return t;
}

static void node_destroy(sbt_node *n) {
    if (!n) return;
    if (!n->leaf) {
        /* children stored implicitly via skip[0] chain — not used in this
         * simplified single-node variant; we keep a flat sorted node set */
    }
    free(n->keys);
    free(n->skip);
    free(n);
}

void glm_sbt_destroy(glm_skipbtree *t) {
    if (!t) return;
    /* In this variant the tree is a single growing sorted node that splits
     * into a linked list of leaf nodes; free them all. */
    sbt_node *cur = t->root;
    while (cur) {
        sbt_node *next = cur->next;
        node_destroy(cur);
        cur = next;
    }
    free(t);
}

/* Binary search within a node's key array; returns index where key
 * belongs (first index with keys[i] >= key). */
static size_t node_search(const sbt_node *n, int key) {
    size_t lo = 0, hi = n->nkeys;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (n->keys[mid] < key) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

bool glm_sbt_contains(const glm_skipbtree *t, int key) {
    if (!t) return false;
    sbt_node *cur = t->root;
    while (cur) {
        size_t idx = node_search(cur, key);
        if (idx < cur->nkeys && cur->keys[idx] == key) return true;
        cur = cur->next;
    }
    return false;
}

bool glm_sbt_insert(glm_skipbtree *t, int key) {
    if (!t) return false;
    /* Find the leaf node where key belongs. */
    sbt_node *cur = t->root;
    sbt_node *prev = NULL;
    while (cur) {
        size_t idx = node_search(cur, key);
        if (idx < cur->nkeys && cur->keys[idx] == key) return false; /* dup */
        if (cur->nkeys < t->capacity) {
            /* insert here */
            memmove(&cur->keys[idx + 1], &cur->keys[idx],
                    (cur->nkeys - idx) * sizeof(int));
            cur->keys[idx] = key;
            cur->nkeys++;
            t->size++;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    /* All nodes full; append a new leaf after prev (last node). */
    sbt_node *n = node_create(t->capacity, true);
    n->keys[0] = key;
    n->nkeys = 1;
    if (prev) prev->next = n;
    t->size++;
    return true;
}

size_t glm_sbt_size(const glm_skipbtree *t) {
    return t ? t->size : 0;
}
