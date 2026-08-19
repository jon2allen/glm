# Persistent Treap

A variant of the **binary search tree** that is both self-balancing (via random priorities) and persistent (old versions remain valid after updates).

## The Novel Twist

A standard BST mutates nodes in place; old versions are lost. A **persistent** data structure preserves all past versions — every insert/delete returns a new root, and the old root still refers to the pre-update structure.

This implementation is a **treap** (tree + heap): each node has a key (BST-ordered) and a random priority (heap-ordered). The combination yields expected O(log n) depth without explicit rebalancing.

Persistence is achieved via **path copying**: when inserting or deleting, only the nodes along the modified path are copied; the rest of the tree is shared between versions. This keeps the cost of an update at O(log n) time and space per operation.

## Complexity

| Operation   | Expected | Worst   |
|-------------|----------|---------|
| insert      | O(log n) | O(n)    |
| delete      | O(log n) | O(n)    |
| contains    | O(log n) | O(n)    |
| space/update| O(log n) | O(n)    |

## API

```c
glm_treap      *glm_treap_create(void);
void            glm_treap_destroy(glm_treap *t);
glm_treap_node *glm_treap_insert(glm_treap *t, int key);
glm_treap_node *glm_treap_delete(glm_treap *t, int key);
bool            glm_treap_contains(const glm_treap_node *root, int key);
size_t          glm_treap_inorder(const glm_treap_node *root, int *out, size_t cap);
```

`insert` and `delete` return the new version's root. The treap struct tracks the latest version; old roots returned to the caller remain valid until the caller is done with them.

## How It Works

- **Insert**: descend the BST by key. At each node on the path, allocate a copy. After inserting the new leaf, walk back up; if a child's priority exceeds the parent's, rotate to restore the heap property (copying nodes as you go).
- **Delete**: find the node. If it has two children, rotate down the higher-priority child until it becomes a leaf, then remove it — copying all nodes along the rotation path.
- **Persistence**: because every modified node is copied, old roots still point to the original (unchanged) subtrees.

## Source

`src/treap_persistent.c`
