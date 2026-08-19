# Wavelet Rank

A variant of the **array rank** query that uses a wavelet tree to answer `rank(c, pos)` in O(log σ) time, where σ is the alphabet size.

## The Novel Twist

A plain rank structure for a single symbol c stores a prefix-sum array: O(1) query but O(n) space per symbol, O(nσ) total. For large alphabets this is infeasible.

The **wavelet tree** stores all symbols in O(n log σ) bits and answers rank for *any* symbol in O(log σ) time. It works by recursively partitioning the alphabet:

- At the root, split the alphabet in half. Each element gets a bit: 0 if it belongs to the left half, 1 if the right.
- Recurse on the left subsequence (elements with bit 0) and the right subsequence (bit 1).
- Each node stores a **prefix-sum bitvector** (cumulative count of 0-bits) so rank within a node is O(1).

A `rank(c, pos)` query descends the tree: at each node, remap `pos` to the child's coordinate using the prefix sums, and recurse. After O(log σ) levels, you reach the leaf for c with the answer.

## Complexity

| Operation      | Time       | Space          |
|----------------|------------|----------------|
| build          | O(n log σ) | O(n log σ) bits|
| rank(c, pos)   | O(log σ)   | —              |

## API

```c
glm_wavelet *glm_wt_build(const int *a, size_t n, int sigma);
void         glm_wt_destroy(glm_wavelet *w);
size_t       glm_wt_rank(const glm_wavelet *w, int c, size_t pos);
```

`rank(c, pos)` returns the number of times symbol `c` appears in `a[0..pos)`.

## How It Works

- **Build**: recursively partition. At each node, record which side each element went to (bitvector) and the cumulative count of 0-bits (prefix sum). Recurse on each half.
- **Rank**: at a node, if c ≤ mid, the new position is `rank0[pos]` (count of 0-bits in `[0, pos)`); recurse left. Otherwise, new position is `pos - rank0[pos]` (count of 1-bits); recurse right. At a leaf, return the position.

## Source

`src/wavelet_rank.c`
