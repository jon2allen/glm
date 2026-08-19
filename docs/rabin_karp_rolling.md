# Rabin-Karp Rolling Search

A variant of the **string search** that uses a rolling hash with a double-modulus collision guard.

## The Novel Twist

The classic Rabin-Karp algorithm hashes the pattern and each text window, comparing hashes. A single hash has a measurable false-positive rate, so each hash match must be verified by a character-by-character comparison.

This variant uses **two independent rolling hashes** with different primes (1,000,000,007 and 1,000,000,009). A window is reported as a match only if *both* hashes match the pattern's hashes. The probability of a spurious double collision is roughly 1/(p1·p2) ≈ 10⁻¹⁸, making the final character verification almost never trigger on a non-match.

The hash rolls in O(1) per window position: subtract the contribution of the outgoing character, multiply by the base, add the incoming character — all modulo each prime.

## Complexity

| Case        | Time          |
|-------------|---------------|
| Average     | O(n + m)      |
| Worst       | O(n·m)        | (adversarial, rare with double hash) |

where n = text length, m = pattern length.

## API

```c
long glm_rk_search(const char *text, size_t text_len,
                   const char *pattern, size_t pat_len);
```

Returns the index of the first occurrence of `pattern` in `text`, or -1 if not found.

## How It Works

1. Compute the two pattern hashes and the initial text-window hashes.
2. For each window position, compare both hashes. If both match, verify with a character comparison (guards against the astronomically rare double collision).
3. Roll the hash: `hash = ((hash - lead·base^(m-1)) · base + next) mod p`.

## Source

`src/rabin_karp_rolling.c`
