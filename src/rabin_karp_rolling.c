/* 9. Rabin-Karp Rolling Search
 * Rolling hash with double-modulus collision guard.
 * Two independent hashes (different primes/moduli) are rolled
 * together; a match requires both to match, drastically cutting
 * false positives versus a single-modulus scheme. */
#include "glm.h"

#define PRIME1 1000000007ULL
#define PRIME2 1000000009ULL
#define BASE   256ULL

static uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

long glm_rk_search(const char *text, size_t text_len,
                   const char *pattern, size_t pat_len) {
    if (!text || !pattern || pat_len == 0 || pat_len > text_len) {
        if (pat_len == 0) return 0;
        return -1;
    }

    uint64_t h1 = 0, h2 = 0;          /* pattern hashes */
    uint64_t th1 = 0, th2 = 0;        /* text window hashes */
    uint64_t pow1 = mod_pow(BASE, pat_len - 1, PRIME1);
    uint64_t pow2 = mod_pow(BASE, pat_len - 1, PRIME2);

    for (size_t i = 0; i < pat_len; i++) {
        h1  = (h1  * BASE + (uint8_t)pattern[i]) % PRIME1;
        h2  = (h2  * BASE + (uint8_t)pattern[i]) % PRIME2;
        th1 = (th1 * BASE + (uint8_t)text[i])    % PRIME1;
        th2 = (th2 * BASE + (uint8_t)text[i])    % PRIME2;
    }

    for (size_t i = 0; i <= text_len - pat_len; i++) {
        if (h1 == th1 && h2 == th2) {
            /* double-hash match; verify to rule out the rare collision */
            bool match = true;
            for (size_t j = 0; j < pat_len; j++) {
                if (text[i + j] != pattern[j]) { match = false; break; }
            }
            if (match) return (long)i;
        }
        if (i < text_len - pat_len) {
            /* roll the hash: remove leading char, add trailing char */
            uint8_t lead = (uint8_t)text[i];
            uint8_t next = (uint8_t)text[i + pat_len];
            th1 = (th1 + PRIME1 - (lead * pow1) % PRIME1) % PRIME1;
            th1 = (th1 * BASE + next) % PRIME1;
            th2 = (th2 + PRIME2 - (lead * pow2) % PRIME2) % PRIME2;
            th2 = (th2 * BASE + next) % PRIME2;
        }
    }
    return -1;
}
