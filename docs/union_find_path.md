# Union-Find with Path Halving

A variant of the **disjoint-set (union-find)** data structure that uses path halving instead of full path compression.

## The Novel Twist

A standard union-find with **path compression** flattens the entire path to the root during each `find` (two-pass: find the root, then link every node on the path directly to it). This is recursive and touches each path node twice.

**Path halving** is a single-pass variant: during `find`, link every *other* node on the path to its grandparent. This flattens the tree incrementally — not as aggressively as full compression, but it achieves the same amortized inverse-Ackermann bound while being simpler and non-recursive.

Combined with **union by rank** (attach the shorter tree under the taller one), the tree depth stays logarithmic even without compression, and path halving drives the amortized cost to near-constant.

## Complexity

| Operation | Amortized          |
|-----------|--------------------|
| find      | O(α(n)) ≈ O(1)     |
| union     | O(α(n)) ≈ O(1)     |

where α is the inverse Ackermann function, which is ≤ 5 for any practical n.

## API

```c
glm_uf *glm_uf_create(size_t n);
void    glm_uf_destroy(glm_uf *u);
size_t  glm_uf_find(glm_uf *u, size_t x);
bool    glm_uf_union(glm_uf *u, size_t x, size_t y);
size_t  glm_uf_components(const glm_uf *u);
```

`find` returns the root representative of x's set. `union` merges the sets containing x and y; returns true if they were separate, false if already united. `components` returns the current number of disjoint sets.

## How It Works

- **Find**: walk up parent pointers. At each step, set `parent[x] = parent[parent[x]]` (halving — skip one level), then move to the new parent. Continue until reaching the root.
- **Union**: find both roots. Attach the lower-rank root under the higher-rank root. If ranks are equal, pick either and increment its rank.

## Source

`src/union_find_path.c`
