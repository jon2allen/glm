# GLM

GLM is a high-performance C11 library implementing novel variants of foundational computer science algorithms, complemented by an LLM generation benchmarking suite and performance telemetry tools.

The core library compiles into a static archive (`libglm.a`) accompanied by a unified test suite verifying correctness, memory safety, and algorithmic invariants across all modules.

---

## Algorithms

The library includes 10 algorithmic implementations, each introducing non-textbook optimizations and structural refinements:

| # | Algorithm | Base Structure | Architectural Variant | Documentation |
| :-: | :--- | :--- | :--- | :--- |
| 1 | **Block Quicksort** | Quicksort | 3-way Bentley-McIlroy partitioning with insertion-sort cutoff | [docs/block_quicksort.md](docs/block_quicksort.md) |
| 2 | **Lazy Fibonacci Heap** | Priority Queue | O(1) decrease-key through lazy cascading cuts with mark tracking | [docs/lazy_fib_heap.md](docs/lazy_fib_heap.md) |
| 3 | **XOR Linked List** | Doubly Linked List | Single pointer per node encoding XOR of adjacent addresses | [docs/xor_linked_list.md](docs/xor_linked_list.md) |
| 4 | **Bloom-Cuckoo Filter** | Approximate Set | Cuckoo hash backing with dynamically deletable fingerprints | [docs/bloom_cuckoo.md](docs/bloom_cuckoo.md) |
| 5 | **Skip B-Tree** | Multi-way Search Tree | Embedded skip-list fanout within nodes for O(log n) searches | [docs/skip_btree.md](docs/skip_btree.md) |
| 6 | **Wavelet Rank** | Rank / Select | Binary wavelet tree evaluating rank queries in O(log sigma) time | [docs/wavelet_rank.md](docs/wavelet_rank.md) |
| 7 | **Persistent Treap** | Randomized BST | Immutable randomized search tree with path-copying persistence | [docs/treap_persistent.md](docs/treap_persistent.md) |
| 8 | **MPMC Ring Buffer** | Concurrent Queue | Lock-free bounded FIFO queue using atomic sequence tracking | [docs/ring_buffer_mpmc.md](docs/ring_buffer_mpmc.md) |
| 9 | **Rabin-Karp Rolling** | String Matching | Double-modulus rolling hash protecting against hash collisions | [docs/rabin_karp_rolling.md](docs/rabin_karp_rolling.md) |
| 10 | **Union-Find Path Halving** | Disjoint Set | Single-pass path halving coupled with rank-based union | [docs/union_find_path.md](docs/union_find_path.md) |

---

## LLM Benchmarking and Telemetry

The repository includes a generation benchmark framework located in [`DuFu/`](DuFu/) and [`Shakespeare/`](Shakespeare/):

* **Du Fu Classical Chinese Poetry Suite**: Automated ChatDSL scripts testing multi-lingual text generation across classical Chinese, Pinyin romanization, and English verse translations.
* **Comparative Performance Tracing**: Per-second token throughput (TPS), Time-to-First-Token (TTFT), and latency evaluation comparing models including `mistral_1`, `mistral_glm52`, and `hf1_glm52`.
* **Telemetry Traces**: Includes 72 granular CSV performance traces cataloged in [`DuFu/MANIFEST.md`](DuFu/MANIFEST.md).

---

## Building the Library

### Prerequisites
* Standard C11 compiler (`clang` 11+ or `gcc` 9+)
* POSIX-compliant `make`

### Compilation Commands

```bash
# Build the static library (build/libglm.a) and test executable
make

# Build and execute the comprehensive test suite
make run

# Clean build artifacts
make clean
```

---

## Running the Test Suite

Execute the test suite directly via `make run`:

```bash
make run
```

Expected output:

```
=== glm test suite ===
[ RUN ] block_quicksort
[PASS ] block_quicksort
[ RUN ] lazy_fib_heap
[PASS ] lazy_fib_heap
[ RUN ] xor_linked_list
[PASS ] xor_linked_list
[ RUN ] bloom_cuckoo
[PASS ] bloom_cuckoo
[ RUN ] skip_btree
[PASS ] skip_btree
[ RUN ] wavelet_rank
[PASS ] wavelet_rank
[ RUN ] treap_persistent
[PASS ] treap_persistent
[ RUN ] ring_buffer_mpmc
[PASS ] ring_buffer_mpmc
[ RUN ] rabin_karp
[PASS ] rabin_karp
[ RUN ] union_find
[PASS ] union_find

=== Summary: 10/10 passed ===
```

---

## Usage Example

Link against `build/libglm.a` and include the unified header `glm.h`:

```c
#include <stdio.h>
#include "glm.h"

int main(void) {
    int data[] = {42, 17, 89, 5, 23, 71, 3};
    size_t n = sizeof(data) / sizeof(data[0]);

    glm_block_quicksort(data, n);

    for (size_t i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    return 0;
}
```

Compile and link:

```bash
clang -std=c11 -Iinclude main.c -Lbuild -lglm -o example
./example
```

---

## Repository Structure

```
glm/
├── Makefile               # Build and test configuration
├── README.md              # Project documentation
├── LICENSE                # MIT License
├── include/
│   └── glm.h              # Unified public API header
├── src/                   # Algorithm implementations (10 C source files)
├── docs/                  # In-depth architectural documentation per algorithm
├── tests/
│   └── test_main.c        # Unified test runner and assertion suite
├── DuFu/                  # LLM performance benchmarks, telemetry CSVs, and manifest
└── Shakespeare/           # Sonnet generation benchmark scripts
```

---

## License

This project is licensed under the terms of the MIT License. See [LICENSE](LICENSE) for details.

Copyright (c) 2026 Jon Allen
