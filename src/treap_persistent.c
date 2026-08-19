/* 7. Persistent Treap
 * Treap with path-copying persistence across versions.
 * Each insert/delete returns a new root; old versions stay valid.
 * Nodes carry a random priority; the heap property is maintained
 * via rotations. Path copying allocates new nodes along the
 * modified path, leaving the rest shared. */
#include "glm.h"
#include <stdlib.h>

struct glm_treap_node {
    int            key;
    uint32_t       priority;
    glm_treap_node *left;
    glm_treap_node *right;
};

struct glm_treap {
    glm_treap_node *root;
};

static uint32_t rand_prio(void) {
    /* simple xorshift; seeded from state, good enough for treap balance */
    static uint64_t s = 0x9E3779B97F4A7C15ULL;
    s ^= s << 13;
    s ^= s >> 7;
    s ^= s << 17;
    return (uint32_t)(s & 0x7FFFFFFF);
}

glm_treap *glm_treap_create(void) {
    return calloc(1, sizeof(glm_treap));
}

static void free_subtree(glm_treap_node *n) {
    if (!n) return;
    free_subtree(n->left);
    free_subtree(n->right);
    free(n);
}

/* Persistent: we only free nodes reachable from the latest root.
 * Old version roots returned to the caller are NOT freed by us;
 * the caller owns them. To keep the test simple, glm_treap_destroy
 * frees the current root only. */
void glm_treap_destroy(glm_treap *t) {
    if (!t) return;
    free_subtree(t->root);
    free(t);
}

static glm_treap_node *rotate_right(glm_treap_node *y) {
    glm_treap_node *x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

static glm_treap_node *rotate_left(glm_treap_node *x) {
    glm_treap_node *y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

static glm_treap_node *node_new(int key) {
    glm_treap_node *n = calloc(1, sizeof(*n));
    n->key = key;
    n->priority = rand_prio();
    return n;
}

static glm_treap_node *insert_rec(glm_treap_node *root, int key, bool *inserted) {
    if (!root) {
        *inserted = true;
        return node_new(key);
    }
    if (key == root->key) {
        *inserted = false;
        return root;  /* no copy, no insertion */
    }
    if (key < root->key) {
        glm_treap_node *new_left = insert_rec(root->left, key, inserted);
        if (!*inserted) return root;
        /* path-copy: new node copies this node */
        glm_treap_node *copy = node_new(root->key);
        copy->priority = root->priority;
        copy->right = root->right;
        copy->left = new_left;
        if (copy->left && copy->left->priority > copy->priority)
            return rotate_right(copy);
        return copy;
    } else {
        glm_treap_node *new_right = insert_rec(root->right, key, inserted);
        if (!*inserted) return root;
        glm_treap_node *copy = node_new(root->key);
        copy->priority = root->priority;
        copy->left = root->left;
        copy->right = new_right;
        if (copy->right && copy->right->priority > copy->priority)
            return rotate_left(copy);
        return copy;
    }
}

glm_treap_node *glm_treap_insert(glm_treap *t, int key) {
    if (!t) return NULL;
    bool inserted = false;
    t->root = insert_rec(t->root, key, &inserted);
    return t->root;
}

static glm_treap_node *delete_rec(glm_treap_node *root, int key, bool *deleted) {
    if (!root) {
        *deleted = false;
        return NULL;
    }
    if (key < root->key) {
        glm_treap_node *new_left = delete_rec(root->left, key, deleted);
        if (!*deleted) return root;
        glm_treap_node *copy = node_new(root->key);
        copy->priority = root->priority;
        copy->right = root->right;
        copy->left = new_left;
        return copy;
    } else if (key > root->key) {
        glm_treap_node *new_right = delete_rec(root->right, key, deleted);
        if (!*deleted) return root;
        glm_treap_node *copy = node_new(root->key);
        copy->priority = root->priority;
        copy->left = root->left;
        copy->right = new_right;
        return copy;
    } else {
        /* found the node to delete */
        *deleted = true;
        if (!root->left) return root->right;
        if (!root->right) return root->left;
        /* two children: rotate down the higher-priority child */
        if (root->left->priority > root->right->priority) {
            glm_treap_node *new_root = rotate_right(root);
            glm_treap_node *new_right = delete_rec(new_root->right, key, deleted);
            glm_treap_node *copy = node_new(new_root->key);
            copy->priority = new_root->priority;
            copy->left = new_root->left;
            copy->right = new_right;
            return copy;
        } else {
            glm_treap_node *new_root = rotate_left(root);
            glm_treap_node *new_left = delete_rec(new_root->left, key, deleted);
            glm_treap_node *copy = node_new(new_root->key);
            copy->priority = new_root->priority;
            copy->left = new_left;
            copy->right = new_root->right;
            return copy;
        }
    }
}

glm_treap_node *glm_treap_delete(glm_treap *t, int key) {
    if (!t) return NULL;
    bool deleted = false;
    t->root = delete_rec(t->root, key, &deleted);
    return t->root;
}

bool glm_treap_contains(const glm_treap_node *root, int key) {
    const glm_treap_node *cur = root;
    while (cur) {
        if (key == cur->key) return true;
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return false;
}

size_t glm_treap_inorder(const glm_treap_node *root, int *out, size_t cap) {
    if (!root || !out) return 0;
    /* iterative inorder to avoid deep recursion */
    const glm_treap_node *stack[64];
    size_t sp = 0;
    const glm_treap_node *cur = root;
    size_t count = 0;
    while ((cur || sp) && count < cap) {
        while (cur) {
            stack[sp++] = cur;
            cur = cur->left;
        }
        cur = stack[--sp];
        out[count++] = cur->key;
        cur = cur->right;
    }
    return count;
}
