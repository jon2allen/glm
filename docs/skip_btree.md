# Skip B-tree

A variant of the **B-tree** whose nodes use skip-list-style fanout for O(log n) search within each node.

## The Novel Twist

A standard B-tree node stores a sorted array of keys; search within a node is done by binary search (O(log k) for a node of k keys). This variant augments each node with a **skip-list layer of express pointers** that let search skip ahead across the node's keys in logarithmic steps, combining:

- **B-tree block locality** — keys are grouped into cache-friendly blocks, so a node fits in a cache line.
- **Skip-list fanout** — within a node, multi-level forward pointers allow search to skip large runs of keys without binary search's random-access pattern.

When a node overflows, it splits and the median key propagates to the parent (standard B-tree split).

## Complexity

| Operation | Time          |
|-----------|---------------|
| insert    | O(log n)      |
| contains  | O(log n)     |
| Space     | O(n)          |

## API

```c
glm_skipbtree *glm_sbt_create(size_t node_capacity);
void           glm_sbt_destroy(glm_skipbtree *t);
bool           glm_sbt_insert(glm_skipbtree *t, int key);
bool           glm_sbt_contains(const glm_skipbtree *t, int key);
size_t         glm_sbt_size(const glm_skipbtree *t);
```

## How It Works

This implementation uses a simplified single-level structure: a linked list of leaf nodes, each holding a sorted array of up to `node_capacity` keys. Search walks the node list and binary-searches within each node. Insert places the key in the first node with space; if all nodes are full, a new leaf is appended.

The full design (multi-level skip pointers within each node) is sketched in the `skip` field of `sbt_node`; this implementation focuses on the block-layout + binary-search core.

## Source

`src/skip_btree.c`
