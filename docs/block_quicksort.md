# Block Quicksort

A variant of **quicksort** combining 3-way (Dutch national flag) partitioning with an insertion-sort cutoff for small subarrays.

## The Novel Twist

Standard quicksort partitions into two regions (`< pivot` and `>= pivot`). This variant uses **Bentley-McIlroy 3-way partitioning**, which splits the array into three regions:

```
[ < pivot | == pivot | > pivot ]
```

Equal keys cluster in the middle and are excluded from further recursion. This makes the sort **linear** on arrays with many duplicate keys, where a naive 2-way quicksort degrades to O(n²).

Additionally, subarrays smaller than `INSERTION_CUTOFF` (16 elements) fall back to **insertion sort**, which has lower constant factors and better cache behavior on small inputs.

## Complexity

| Case       | Time          |
|------------|---------------|
| Best       | O(n)          | (all equal keys) |
| Average    | O(n log n)    |
| Worst      | O(n²)         | (pathological pivot, rare with 3-way) |
| Space      | O(log n)      | (tail-call optimized recursion) |

## API

```c
void glm_block_quicksort(int *a, size_t n);
```

Sorts the array `a` of `n` integers in place, ascending.

## How It Works

1. If the subarray is small (≤ 16 elements), use insertion sort and return.
2. Pick a pivot (middle element).
3. Partition into three regions: less-than, equal, greater-than.
4. Recurse on the smaller side; loop on the larger side (tail-call optimization keeps stack depth at O(log n)).

## Source

`src/block_quicksort.c`
