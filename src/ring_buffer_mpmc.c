/* 8. MPMC Ring Buffer
 * Lock-free multi-producer multi-consumer bounded queue.
 * Single slot array; head (consumer) and tail (producer) advance
 * with atomic CAS. Each slot carries a sequence number so a
 * consumer can tell whether a slot is ready to read (Dmitry Vyukov's
 * bounded MPMC queue design). */
#include "glm.h"
#include <stdlib.h>
#include <stdatomic.h>

typedef struct {
    atomic_size_t  seq;
    int            value;
} ring_cell;

struct glm_ring {
    ring_cell *cells;
    size_t     mask;       /* capacity - 1, requires power-of-two */
    size_t     capacity;
    atomic_size_t head;
    atomic_size_t tail;
};

glm_ring *glm_ring_create(size_t capacity) {
    /* round up to power of two */
    if (capacity == 0) capacity = 1;
    size_t pow2 = 1;
    while (pow2 < capacity) pow2 <<= 1;
    capacity = pow2;

    glm_ring *r = calloc(1, sizeof(*r));
    if (!r) return NULL;
    r->cells = calloc(capacity, sizeof(ring_cell));
    if (!r->cells) { free(r); return NULL; }
    r->capacity = capacity;
    r->mask = capacity - 1;
    atomic_init(&r->head, 0);
    atomic_init(&r->tail, 0);
    for (size_t i = 0; i < capacity; i++)
        atomic_init(&r->cells[i].seq, i);
    return r;
}

void glm_ring_destroy(glm_ring *r) {
    if (!r) return;
    free(r->cells);
    free(r);
}

bool glm_ring_push(glm_ring *r, int val) {
    if (!r) return false;
    size_t pos = atomic_load(&r->tail);
    for (;;) {
        ring_cell *cell = &r->cells[pos & r->mask];
        size_t seq = atomic_load(&cell->seq);
        intptr_t diff = (intptr_t)seq - (intptr_t)pos;
        if (diff == 0) {
            if (atomic_compare_exchange_weak(&r->tail, &pos, pos + 1))
            {
                cell->value = val;
                atomic_store(&cell->seq, pos + 1);
                return true;
            }
        } else if (diff < 0) {
            return false;  /* full */
        } else {
            pos = atomic_load(&r->tail);
        }
    }
}

bool glm_ring_pop(glm_ring *r, int *out) {
    if (!r || !out) return false;
    size_t pos = atomic_load(&r->head);
    for (;;) {
        ring_cell *cell = &r->cells[pos & r->mask];
        size_t seq = atomic_load(&cell->seq);
        intptr_t diff = (intptr_t)seq - (intptr_t)(pos + 1);
        if (diff == 0) {
            if (atomic_compare_exchange_weak(&r->head, &pos, pos + 1))
            {
                *out = cell->value;
                atomic_store(&cell->seq, pos + r->capacity);
                return true;
            }
        } else if (diff < 0) {
            return false;  /* empty */
        } else {
            pos = atomic_load(&r->head);
        }
    }
}

size_t glm_ring_size(const glm_ring *r) {
    if (!r) return 0;
    size_t t = atomic_load(&r->tail);
    size_t h = atomic_load(&r->head);
    return (t >= h) ? (t - h) : 0;
}
