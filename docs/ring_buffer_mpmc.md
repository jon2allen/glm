# MPMC Ring Buffer

A variant of the **bounded queue** that is lock-free and supports multiple producers and multiple consumers (MPMC).

## The Novel Twist

A standard bounded queue uses a mutex to protect the head and tail indices. This implementation is **lock-free**: producers and consumers advance their indices with atomic compare-and-swap (CAS) operations, with no lock contention.

The key technique (Dmitry Vyukov's bounded MPMC queue) is a **per-slot sequence number**. Each slot carries a `seq` counter that tells a consumer whether the slot is ready to read and a producer whether it is ready to write:

- A slot is writable when `seq == pos` (the slot has been consumed and its sequence reset).
- A slot is readable when `seq == pos + 1` (the producer has written and advanced the sequence).

This decouples producers from consumers: they never block each other on the same index, only on CAS contention.

## Complexity

| Operation | Time (amortized) |
|-----------|------------------|
| push      | O(1)             |
| pop       | O(1)             |

Capacity is rounded up to a power of two so the modulo is a bitmask.

## API

```c
glm_ring *glm_ring_create(size_t capacity);
void      glm_ring_destroy(glm_ring *r);
bool      glm_ring_push(glm_ring *r, int val);
bool      glm_ring_pop(glm_ring *r, int *out);
size_t    glm_ring_size(const glm_ring *r);
```

`push` returns false if the buffer is full; `pop` returns false if empty.

## How It Works

- **Push**: load `tail`. Check the slot at `tail & mask`: if `seq == tail`, the slot is free. CAS `tail` forward, write the value, then set `seq = tail + 1` to publish it. If `seq < tail`, the buffer is full.
- **Pop**: load `head`. Check the slot at `head & mask`: if `seq == head + 1`, the slot is ready. CAS `head` forward, read the value, then set `seq = head + capacity` to mark the slot free for the next lap.

## Source

`src/ring_buffer_mpmc.c`
