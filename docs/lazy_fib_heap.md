# Lazy Fibonacci Heap

A variant of the **binary heap** supporting decrease-key in O(1) amortized time via lazy cascading cuts.

## The Novel Twist

A standard binary heap stores all elements in a single array and supports decrease-key in O(log n) (sift-up). A Fibonacci heap instead maintains a **forest of min-rooted trees** with two key innovations:

1. **Lazy consolidation** — trees are only merged during `extract_min`, not after every operation. Inserts and decrease-keys are O(1) (amortized).
2. **Cascading cuts with mark bits** — when a node loses a second child, it is cut from its parent and moved to the root list. If the parent itself was already marked (had lost a child before), it is cut too, cascading upward. This keeps tree degrees bounded by O(log n), guaranteeing that `extract_min` is O(log n) amortized.

The mark bit tracks "this node has lost a child since it last became a child of its current parent."

## Complexity

| Operation       | Amortized |
|-----------------|-----------|
| insert          | O(1)      |
| find-min        | O(1)      |
| decrease-key    | O(1)      |
| extract-min     | O(log n)  |
| delete          | O(log n)  |

## API

```c
glm_fib_heap  *glm_fib_create(void);
void           glm_fib_destroy(glm_fib_heap *h);
glm_fib_node  *glm_fib_insert(glm_fib_heap *h, int key);
int            glm_fib_min(const glm_fib_heap *h);
int            glm_fib_extract_min(glm_fib_heap *h);
void           glm_fib_decrease_key(glm_fib_heap *h, glm_fib_node *node, int new_key);
```

## How It Works

- **Insert**: create a single-node tree, link it into the root list, update min pointer. O(1).
- **Decrease-key**: lower the key; if the heap property is violated, cut the node to the root list and cascade cuts upward through marked ancestors. O(1) amortized.
- **Extract-min**: remove the min, splice its children into the root list, then consolidate trees of equal degree pairwise until no two roots share a degree. O(log n) amortized.

## Source

`src/lazy_fib_heap.c`
