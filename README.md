# Evaluation and Performance Benchmarks for Mistral GLM 5.2

This repository serves as an evaluation suite and telemetry sandbox for **Mistral GLM 5.2** (hosted by Mistral AI). It benchmarks the model across two distinct capabilities:

1. **Autonomous Algorithmic Code Synthesis (Mistral Vibe)**: Zero-shot generation of a production-grade C11 static library (`libglm.a`), complete with 10 novel algorithmic variants, unit test harness, build infrastructure, and technical documentation.
2. **Streaming Performance and Generation Telemetry (ChatDSL)**: Automated multi-lingual text generation benchmarking using classical Chinese poetry (Du Fu) and Early Modern English verse (Shakespeare) to evaluate throughput (TPS), Time-to-First-Token (TTFT), latency, and reasoning behavior.

---

## Project Origin & Autonomous Generation Prompt

The C algorithm library, test suite, and accompanying documentation were generated autonomously using **Mistral Vibe** to evaluate agentic tool use, planning, and code synthesis capabilities under the following prompt:

```text
"create a directory called glm and create a git repo with a C library that 
demonstrates 10 novel variants of popular algorithms. 
 create a make file.  make sure they run and have a markdown for each algo,
 and a master readme.  provide an implementation plan, 
then let me confirm proceed.  use as much of your tooling as possible.  
want to test that out."
```

---

## Autonomous C11 Algorithm Suite

The core C library (`libglm.a`) implements 10 novel algorithmic variants, each taking a classic computer science foundation and applying non-textbook optimizations:

| # | Algorithm | Base Foundation | Architectural Variant | Documentation |
| :-: | :--- | :--- | :--- | :--- |
| 1 | **Block Quicksort** | Quicksort | 3-way Bentley-McIlroy partitioning with insertion-sort cutoff | [docs/block_quicksort.md](docs/block_quicksort.md) |
| 2 | **Lazy Fibonacci Heap** | Priority Queue | O(1) decrease-key via lazy cascading cuts with mark tracking | [docs/lazy_fib_heap.md](docs/lazy_fib_heap.md) |
| 3 | **XOR Linked List** | Doubly Linked List | Single pointer per node encoding XOR of adjacent addresses | [docs/xor_linked_list.md](docs/xor_linked_list.md) |
| 4 | **Bloom-Cuckoo Filter** | Approximate Set | Cuckoo hash backing supporting dynamic element deletion | [docs/bloom_cuckoo.md](docs/bloom_cuckoo.md) |
| 5 | **Skip B-Tree** | Multi-way Search Tree | Embedded skip-list fanout within nodes for O(log n) searches | [docs/skip_btree.md](docs/skip_btree.md) |
| 6 | **Wavelet Rank** | Rank / Select | Binary wavelet tree evaluating rank queries in O(log sigma) | [docs/wavelet_rank.md](docs/wavelet_rank.md) |
| 7 | **Persistent Treap** | Randomized BST | Immutable randomized search tree with path-copying persistence | [docs/treap_persistent.md](docs/treap_persistent.md) |
| 8 | **MPMC Ring Buffer** | Concurrent Queue | Lock-free bounded FIFO queue using atomic sequence tracking | [docs/ring_buffer_mpmc.md](docs/ring_buffer_mpmc.md) |
| 9 | **Rabin-Karp Rolling** | String Matching | Double-modulus rolling hash protecting against collisions | [docs/rabin_karp_rolling.md](docs/rabin_karp_rolling.md) |
| 10 | **Union-Find Path Halving** | Disjoint Set | Single-pass path halving coupled with rank-based union | [docs/union_find_path.md](docs/union_find_path.md) |

---

## Streaming Telemetry and LLM Benchmarks

The repository includes automated ChatDSL scripts and execution traces designed to benchmark Mistral GLM 5.2 under heavy multi-lingual and constraint-following workloads.

### Du Fu Classical Chinese Poetry Suite (`DuFu/`)
Tests multi-stage constraint compliance by generating 10 poems of Du Fu (杜甫) with:
* Original classical Chinese text
* Pinyin romanization with tonal accents
* English poetic translation
* Negative constraints (*no commentary, no exegesis, strictly three sections*)

### Performance Telemetry Manifest
A full telemetry manifest cataloging **72 per-second TPS traces** is available in [`DuFu/MANIFEST.md`](DuFu/MANIFEST.md). Key performance comparison highlights:

| Run / Model | Mode | Avg TTFT | Active TPS | End-to-End TPS | Total Tokens (10 Poems) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **`mistral_1`** | Direct Generation | 0.4s | 21.62 TPS | 20.65 TPS | 1,838 |
| **`mistral_glm52` (Morning)** | Direct Generation | 11.5s | 18.77 TPS | 5.92 TPS | 995 |
| **`hf1_glm52` (Afternoon)** | Reasoning (`<think>` enabled) | 0.7s | 14.27 TPS | 13.78 TPS | 2,755 (2.1k think) |
| **`mistral_glm52` (Optimized)** | Direct Generation | **0.0s** | **44.26 TPS** | **44.26 TPS** | 1,018 |

### Shakespeare Sonnet Suite (`Shakespeare/`)
ChatDSL automation scripts (`generate_shakespeare_sonnets.chatdsl`) for long-form Early Modern English generation benchmarks.

---

## Building and Verifying the C Library

### Prerequisites
* C11 compiler (`clang` 11+ or `gcc` 9+)
* POSIX-compliant `make`

### Compilation & Test Execution

```bash
# Build static library (build/libglm.a) and test runner
make

# Build and execute all test suites
make run

# Clean build artifacts
make clean
```

### Test Suite Output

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

## Repository Structure

```
glm/
├── Makefile               # Build system for C library and tests
├── README.md              # Project documentation and evaluation background
├── LICENSE                # MIT License
├── include/
│   └── glm.h              # Public C11 API header
├── src/                   # 10 novel algorithm implementations
├── docs/                  # Architectural documentation per algorithm
├── tests/
│   └── test_main.c        # Unified test harness
├── DuFu/                  # LLM telemetry traces, 72 CSV files, text outputs, and manifest
│   ├── MANIFEST.md        # Comprehensive TPS traces catalog
│   ├── generate_dufu_poems.chatdsl
│   └── *.csv              # Per-second token throughput traces
└── Shakespeare/           # Shakespeare sonnet generation benchmarks
```

---

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.

Copyright (c) 2026 Jon Allen
