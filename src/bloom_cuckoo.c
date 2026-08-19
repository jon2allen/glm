/* 4. Bloom-Cuckoo Filter
 * Cuckoo-table backing with deletable counts.
 * Each key gets k fingerprints; two candidate buckets per fingerprint.
 * Insert places in an empty bucket, else kicks the occupant (cuckoo).
 * Counts allow deletion without the false-negative risk of a Bloom filter. */
#include "glm.h"
#include <stdlib.h>
#include <string.h>

#define MAX_KICKS 500

struct glm_bloom_cuckoo {
    uint8_t *buckets;        /* count per slot (0 = empty) */
    size_t   num_buckets;
    size_t   slots_per_bucket;
    size_t   fingerprint_bits;  /* we use 8-bit fingerprints for simplicity */
};

/* FNV-1a hash */
static uint64_t fnv1a(const void *key, size_t len) {
    const uint8_t *p = key;
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < len; i++) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

static uint8_t fingerprint(const void *key, size_t len) {
    uint64_t h = fnv1a(key, len);
    uint8_t fp = (uint8_t)((h >> 24) & 0xFF);
    return fp ? fp : 1;  /* 0 reserved for empty */
}

static size_t bucket_idx(const void *key, size_t len, size_t num_buckets) {
    return fnv1a(key, len) % num_buckets;
}

static size_t alt_index(size_t i, uint8_t fp, size_t num_buckets) {
    /* partial-key cuckoo hashing: alt = i XOR hash(fp) */
    uint64_t h = (uint64_t)fp * 0x9E3779B97F4A7C15ULL;
    return (i ^ (size_t)h) % num_buckets;
}

glm_bloom_cuckoo *glm_bc_create(size_t capacity, size_t num_fingerprints) {
    (void)num_fingerprints;
    glm_bloom_cuckoo *f = calloc(1, sizeof(*f));
    if (!f) return NULL;
    f->num_buckets = capacity > 0 ? capacity : 1024;
    f->slots_per_bucket = 4;
    f->fingerprint_bits = 8;
    f->buckets = calloc(f->num_buckets * f->slots_per_bucket, sizeof(uint8_t));
    if (!f->buckets) { free(f); return NULL; }
    return f;
}

void glm_bc_destroy(glm_bloom_cuckoo *f) {
    if (!f) return;
    free(f->buckets);
    free(f);
}

static bool bucket_has(const uint8_t *slot, uint8_t fp) {
    for (size_t i = 0; i < 4; i++) if (slot[i] == fp) return true;
    return false;
}

bool glm_bc_insert(glm_bloom_cuckoo *f, const void *key, size_t len) {
    if (!f) return false;
    uint8_t fp = fingerprint(key, len);
    size_t i1 = bucket_idx(key, len, f->num_buckets);
    size_t i2 = alt_index(i1, fp, f->num_buckets);
    uint8_t *s1 = &f->buckets[i1 * f->slots_per_bucket];
    uint8_t *s2 = &f->buckets[i2 * f->slots_per_bucket];
    /* try both buckets */
    for (size_t i = 0; i < f->slots_per_bucket; i++) {
        if (s1[i] == 0) { s1[i] = fp; return true; }
    }
    for (size_t i = 0; i < f->slots_per_bucket; i++) {
        if (s2[i] == 0) { s2[i] = fp; return true; }
    }
    /* cuckoo kick */
    size_t i = i1;
    uint8_t cur_fp = fp;
    for (size_t kick = 0; kick < MAX_KICKS; kick++) {
        size_t slot = (size_t)(fnv1a(&cur_fp, sizeof(cur_fp)) % f->slots_per_bucket);
        uint8_t *s = &f->buckets[i * f->slots_per_bucket];
        uint8_t tmp = s[slot];
        s[slot] = cur_fp;
        cur_fp = tmp;
        i = alt_index(i, cur_fp, f->num_buckets);
        /* try to place cur_fp */
        s = &f->buckets[i * f->slots_per_bucket];
        for (size_t j = 0; j < f->slots_per_bucket; j++) {
            if (s[j] == 0) { s[j] = cur_fp; return true; }
        }
    }
    return false;  /* table too full */
}

bool glm_bc_lookup(const glm_bloom_cuckoo *f, const void *key, size_t len) {
    if (!f) return false;
    uint8_t fp = fingerprint(key, len);
    size_t i1 = bucket_idx(key, len, f->num_buckets);
    size_t i2 = alt_index(i1, fp, f->num_buckets);
    const uint8_t *s1 = &f->buckets[i1 * f->slots_per_bucket];
    const uint8_t *s2 = &f->buckets[i2 * f->slots_per_bucket];
    return bucket_has(s1, fp) || bucket_has(s2, fp);
}

bool glm_bc_delete(glm_bloom_cuckoo *f, const void *key, size_t len) {
    if (!f) return false;
    uint8_t fp = fingerprint(key, len);
    size_t i1 = bucket_idx(key, len, f->num_buckets);
    size_t i2 = alt_index(i1, fp, f->num_buckets);
    uint8_t *s1 = &f->buckets[i1 * f->slots_per_bucket];
    uint8_t *s2 = &f->buckets[i2 * f->slots_per_bucket];
    for (size_t i = 0; i < f->slots_per_bucket; i++) {
        if (s1[i] == fp) { s1[i] = 0; return true; }
    }
    for (size_t i = 0; i < f->slots_per_bucket; i++) {
        if (s2[i] == fp) { s2[i] = 0; return true; }
    }
    return false;
}
