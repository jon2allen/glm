/* 2. Lazy Fibonacci Heap
 * Decrease-key in O(1) amortized via lazy cascading cuts.
 * Min-rooted forest of binomial-ordered trees; cut children of
 * nodes that lost a second child (mark bit) to keep degree bounds. */
#include "glm.h"
#include <stdlib.h>
#include <limits.h>

struct glm_fib_node {
    int            key;
    size_t         degree;
    bool           mark;
    glm_fib_node  *parent;
    glm_fib_node  *child;
    glm_fib_node  *left;
    glm_fib_node  *right;
};

struct glm_fib_heap {
    glm_fib_node *min;     /* min node in root list */
    size_t        n;       /* node count */
    size_t        roots;   /* root list size */
};

glm_fib_heap *glm_fib_create(void) {
    glm_fib_heap *h = calloc(1, sizeof(*h));
    return h;
}

static void node_link(glm_fib_node *x, glm_fib_node *y) {
    /* remove y from root list, make it a child of x */
    y->left->right = y->right;
    y->right->left = y->left;
    y->parent = x;
    if (!x->child) {
        x->child = y;
        y->left = y->right = y;
    } else {
        y->left = x->child->left;
        y->right = x->child;
        x->child->left->right = y;
        x->child->left = y;
    }
    x->degree++;
    y->mark = false;
}

static void consolidate(glm_fib_heap *h) {
    if (!h->min) return;
    size_t max_deg = 0;
    for (size_t bits = h->n; bits; bits >>= 1) max_deg++;
    max_deg += 2;
    glm_fib_node **A = calloc(max_deg + 1, sizeof(*A));
    glm_fib_node *root = h->min;
    glm_fib_node *end = root;
    /* collect root list */
    size_t root_count = 0;
    do { root_count++; end = end->right; } while (end != root);
    glm_fib_node **roots = malloc(root_count * sizeof(*roots));
    for (size_t i = 0; i < root_count; i++) {
        roots[i] = root; root = root->right;
    }
    for (size_t i = 0; i < root_count; i++) {
        glm_fib_node *x = roots[i];
        size_t d = x->degree;
        while (A[d]) {
            glm_fib_node *y = A[d];
            if (x->key > y->key) { glm_fib_node *t = x; x = y; y = t; }
            node_link(x, y);
            A[d] = NULL;
            d++;
        }
        A[d] = x;
    }
    free(roots);
    /* rebuild min from root list */
    h->min = NULL;
    h->roots = 0;
    for (size_t d = 0; d <= max_deg; d++) {
        if (A[d]) {
            h->roots++;
            if (!h->min || A[d]->key < h->min->key) h->min = A[d];
        }
    }
    free(A);
}

glm_fib_node *glm_fib_insert(glm_fib_heap *h, int key) {
    if (!h) return NULL;
    glm_fib_node *n = calloc(1, sizeof(*n));
    n->key = key;
    n->left = n->right = n;
    if (!h->min) {
        h->min = n;
    } else {
        n->left = h->min->left;
        n->right = h->min;
        h->min->left->right = n;
        h->min->left = n;
        if (key < h->min->key) h->min = n;
    }
    h->n++;
    h->roots++;
    return n;
}

int glm_fib_min(const glm_fib_heap *h) {
    return h && h->min ? h->min->key : INT_MAX;
}

static void cut(glm_fib_heap *h, glm_fib_node *x, glm_fib_node *y) {
    /* remove x from y's child list */
    if (x->right == x) {
        y->child = NULL;
    } else {
        x->right->left = x->left;
        x->left->right = x->right;
        if (y->child == x) y->child = x->right;
    }
    y->degree--;
    /* add x to root list */
    x->left = h->min->left;
    x->right = h->min;
    h->min->left->right = x;
    h->min->left = x;
    x->parent = NULL;
    x->mark = false;
    h->roots++;
}

static void cascading_cut(glm_fib_heap *h, glm_fib_node *y) {
    glm_fib_node *z = y->parent;
    if (z) {
        if (!y->mark) {
            y->mark = true;
        } else {
            cut(h, y, z);
            cascading_cut(h, z);
        }
    }
}

void glm_fib_decrease_key(glm_fib_heap *h, glm_fib_node *x, int new_key) {
    if (!h || !x || new_key > x->key) return;
    x->key = new_key;
    glm_fib_node *y = x->parent;
    if (y && x->key < y->key) {
        cut(h, x, y);
        cascading_cut(h, y);
    }
    if (x->key < h->min->key) h->min = x;
}

int glm_fib_extract_min(glm_fib_heap *h) {
    if (!h || !h->min) return INT_MAX;
    glm_fib_node *z = h->min;
    int result = z->key;
    /* move z's children to root list */
    if (z->child) {
        glm_fib_node *c = z->child;
        glm_fib_node *first = c;
        do {
            glm_fib_node *next = c->right;
            c->parent = NULL;
            c->left = h->min->left;
            c->right = h->min;
            h->min->left->right = c;
            h->min->left = c;
            h->roots++;
            c = next;
        } while (c != first);
    }
    /* remove z from root list */
    z->left->right = z->right;
    z->right->left = z->left;
    h->roots--;
    if (z == z->right) {
        h->min = NULL;
    } else {
        h->min = z->right;
        consolidate(h);
    }
    h->n--;
    free(z);
    return result;
}

static void free_subtree(glm_fib_node *x) {
    if (!x) return;
    glm_fib_node *start = x;
    do {
        glm_fib_node *next = x->right;
        free_subtree(x->child);
        free(x);
        x = next;
    } while (x && x != start);
}

void glm_fib_destroy(glm_fib_heap *h) {
    if (!h) return;
    if (h->min) {
        glm_fib_node *start = h->min;
        do {
            glm_fib_node *next = start->right;
            free_subtree(start->child);
            free(start);
            start = next;
        } while (start && start != h->min);
    }
    free(h);
}
