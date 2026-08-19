# Bloom-Cuckoo Filter

A variant of the **Bloom filter** that supports deletion by using a cuckoo-hash table backing with deletable slots.

## The Novel Twist

A standard Bloom filter is a bit array: insert sets k bits, lookup checks them. It cannot support deletion — clearing a bit might remove another key's fingerprint.

The Bloom-Cuckoo filter combines two ideas:

1. **Cuckoo hashing** — each key maps to *two* candidate buckets (via a primary hash and a derived alternate index). Insert places the key's fingerprint in whichever bucket has space; if both are full, it kicks out an occupant and reinserts it in its alternate location (the "cuckoo" move).
2. **Fingerprints, not bits** — each slot stores a short fingerprint of the key, not just a single bit. This allows deletion: to delete, find the fingerprint in one of the two buckets and clear that slot.

The alternate bucket is computed from the fingerprint itself (partial-key cuckoo hashing), so no second hash of the key is needed during kicks:

```
alt_index = i XOR hash(fingerprint)
```

## Complexity

| Operation | Time (amortized)  |
|-----------|-------------------|
| insert    | O(1)              |
| lookup    | O(1)              |
| delete    | O(1)              |

False-positive rate depends on fingerprint size and load factor. With 8-bit fingerprints and 4 slots per bucket, the filter stays efficient up to ~95% load.

## API

```c
glm_bloom_cuckoo *glm_bc_create(size_t capacity, size_t num_fingerprints);
void              glm_bc_destroy(glm_bloom_cuckoo *f);
bool              glm_bc_insert(glm_bloom_cuckoo *f, const void *key, size_t len);
bool              glm_bc_lookup(const glm_bloom_cuckoo *f, const void *key, size_t len);
bool              glm_bc_delete(glm_bloom_cuckoo *f, const void *key, size_t len);
```

## How It Works

- **Insert**: compute fingerprint `fp` and primary bucket `i1`. Try to place `fp` in bucket `i1` or `i2 = alt(i1, fp)`. If both full, pick a random slot, swap the fingerprint out, and reinsert the evicted fingerprint in its alternate bucket. Repeat up to `MAX_KICKS` times.
- **Lookup**: check both buckets for the fingerprint.
- **Delete**: find the fingerprint in either bucket and clear the slot.

## Source

`src/bloom_cuckoo.c`
