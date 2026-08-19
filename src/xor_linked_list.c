/* 3. XOR Linked List
 * One pointer per node via XOR of prev/next addresses.
 * Traversal requires keeping the previous node's address to
 * reconstruct the next one: next = prev XOR link. */
#include "glm.h"
#include <stdlib.h>
#include <stdint.h>

struct glm_xor_node {
    int            val;
    glm_xor_node  *link;   /* prev XOR next */
};

struct glm_xor_list {
    glm_xor_node *head;   /* first node */
    glm_xor_node *tail;   /* last node */
    size_t        size;
};

glm_xor_list *glm_xor_create(void) {
    return calloc(1, sizeof(glm_xor_list));
}

void glm_xor_destroy(glm_xor_list *l) {
    if (!l) return;
    glm_xor_node *prev = NULL;
    glm_xor_node *cur = l->head;
    while (cur) {
        glm_xor_node *next = (glm_xor_node *)((uintptr_t)prev ^ (uintptr_t)cur->link);
        free(cur);
        prev = cur;
        cur = next;
    }
    free(l);
}

void glm_xor_push_front(glm_xor_list *l, int val) {
    if (!l) return;
    glm_xor_node *n = calloc(1, sizeof(*n));
    n->val = val;
    if (!l->head) {
        n->link = NULL;
        l->head = l->tail = n;
    } else {
        /* new link = NULL XOR old_head */
        n->link = l->head;
        /* old head link = new XOR (old_head's next) */
        l->head->link = (glm_xor_node *)((uintptr_t)n ^ (uintptr_t)l->head->link);
        l->head = n;
    }
    l->size++;
}

void glm_xor_push_back(glm_xor_list *l, int val) {
    if (!l) return;
    glm_xor_node *n = calloc(1, sizeof(*n));
    n->val = val;
    if (!l->tail) {
        n->link = NULL;
        l->head = l->tail = n;
    } else {
        /* new link = old_tail XOR NULL */
        n->link = l->tail;
        /* old tail link = (old_tail's prev) XOR new */
        l->tail->link = (glm_xor_node *)((uintptr_t)l->tail->link ^ (uintptr_t)n);
        l->tail = n;
    }
    l->size++;
}

size_t glm_xor_size(const glm_xor_list *l) {
    return l ? l->size : 0;
}

size_t glm_xor_to_array(const glm_xor_list *l, int *out, size_t cap) {
    if (!l || !out) return 0;
    size_t count = 0;
    glm_xor_node *prev = NULL;
    glm_xor_node *cur = l->head;
    while (cur && count < cap) {
        out[count++] = cur->val;
        glm_xor_node *next = (glm_xor_node *)((uintptr_t)prev ^ (uintptr_t)cur->link);
        prev = cur;
        cur = next;
    }
    return count;
}
