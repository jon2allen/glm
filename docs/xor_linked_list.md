# XOR Linked List

A variant of the **doubly linked list** that stores only one pointer per node by XORing the previous and next addresses together.

## The Novel Twist

A standard doubly linked list stores two pointers per node (`prev` and `next`), enabling O(1) bidirectional traversal. The XOR linked list stores a single `link` field:

```
link = prev XOR next
```

To traverse forward, given the current node and the previous node's address:

```
next = prev XOR link
```

To traverse backward, given the current node and the next node's address:

```
prev = next XOR link
```

This halves the pointer storage per node while preserving O(1) bidirectional traversal. The trade-off: traversal requires keeping the *previous* node's address as state, so you cannot jump to an arbitrary node's neighbor without context.

## Complexity

| Operation      | Time  |
|----------------|-------|
| push_front     | O(1)  |
| push_back      | O(1)  |
| forward scan   | O(n)  |
| backward scan  | O(n)  |
| Space per node | 1 pointer (vs 2 for a standard DLL) |

## API

```c
glm_xor_list *glm_xor_create(void);
void          glm_xor_destroy(glm_xor_list *l);
void          glm_xor_push_front(glm_xor_list *l, int val);
void          glm_xor_push_back(glm_xor_list *l, int val);
size_t        glm_xor_size(const glm_xor_list *l);
size_t        glm_xor_to_array(const glm_xor_list *l, int *out, size_t cap);
```

## How It Works

- **push_front**: new node's link = `NULL XOR old_head`. Old head's link is updated to `new XOR (old_head's old next)`.
- **push_back**: symmetric, at the tail.
- **Traversal**: walk from head keeping `prev = NULL`, computing `next = prev XOR cur->link` at each step.

## Caveats

- XORing pointers is technically undefined behavior under strict C aliasing rules, though it works on all mainstream platforms. This is a demonstration of the technique.
- Debuggers cannot easily follow XOR links.

## Source

`src/xor_linked_list.c`
