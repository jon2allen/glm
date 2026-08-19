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

## Novelty Audit: Existing Prior Art for Each Algorithm

A web search against published implementations and academic literature was conducted for all 10 algorithms. The finding: each is a **recognized, published or textbook variant**, not a genuinely novel contribution. The table below maps each repo algorithm to its prior art and notes where the repo's version is thinner than established references.

| # | Repo algorithm | Prior art status | Reference implementations / literature |
| :-: | :--- | :--- | :--- |
| 1 | Block Quicksort | Standard textbook variant | Princeton `QuickBentleyMcIlroy.java` (algs4) uses the same 3-way partitioning + insertion cutoff, plus median-of-3 / Tukey ninther pivot selection this repo omits |
| 2 | Lazy Fibonacci Heap | Canonical (Fredman-Tarjan 1984) | MIT 6.854 scribe notes and multiple textbook implementations; cascading cuts + mark bits are the defining feature, not a twist |
| 3 | XOR Linked List | Classic folklore/interview structure | Decades-old trick; generally considered an anti-pattern on modern hardware (breaks cache locality, no type safety) |
| 4 | Bloom-Cuckoo Filter | Published research (Fan et al. 2014) | `seiflotfy/cuckoofilter`, `panmari/cuckoofilter` on GitHub; cuckoo-hash backing with deletable fingerprints is the standard cuckoo filter design |
| 5 | Skip B-Tree | Published research | "Skip B-Trees" (Abraham, Aspnes, Yuan, OPODIS 2005) and "B-Skip-List" (arXiv 1005.0662) describe the exact concept |
| 6 | Wavelet Rank | Standard succinct-structure tool | SDSL (`simongog/sdsl-lite`), `libcds`; wavelet tree with O(log sigma) rank is the textbook definition |
| 7 | Persistent Treap | Known pattern | `treap` (Dart), `gtreap` (Go), cp-algorithms treap page; path-copying + split/merge is the standard persistent-treap recipe |
| 8 | MPMC Ring Buffer | Known pattern (Vyukov/Hazard queue) | Widely reimplemented; per-slot sequence numbers + CAS matches the well-known Vyukov bounded MPMC queue |
| 9 | Rabin-Karp Rolling | Standard double-hash variant | Ubiquitous; two prime moduli (1e9+7 / 1e9+9) with fallback char compare is the textbook double-hash guard |
| 10 | Union-Find Path Halving | Standard | Tarjan, cp-algorithms, Python `algorithms` lib; path halving + union by rank is the canonical near-inverse-Ackermann DSU |

**Assessment.** The repo's framing ("10 novel variants") overstates novelty. Each is a recognized, published or textbook variant with existing reference implementations:

- **Strongest claim to a twist**: #5 Skip B-Tree is the closest to a real research hybrid, but even it maps directly to published OPODIS 2005 work.
- **Weakest claim**: #3 XOR Linked List and #8 MPMC Ring Buffer are folklore/interview staples, not research contributions.
- **Most mature external code**: #1 (Princeton algs4), #4 (two GitHub libs), #6 (SDSL), #9 (ubiquitous) all have battle-tested implementations the repo's versions resemble closely.

---

## Interpreting "Novel"

The generation prompt asked for "10 **novel** variants," but "novel" shifts meaning depending on the bar applied. The readings below, from weakest to strongest, explain the gap between the prompt's intent and the audit above.

| # | Reading of "novel" | Test | Do the 10 pass? |
| :-: | :--- | :--- | :--- |
| 1 | **Surface variant** — not the plain version | A recognizable twist on a known algorithm (different partitioning, hybrid of two structures, an optimization flag) | All 10 pass |
| 2 | **Compositional** — new combination of existing ideas | Two or more known techniques joined in a way not commonly seen together; the *combination* is unusual even if the parts are old | A few aim here (#4, #5); debatable |
| 3 | **Prior-art test** — not previously published | Nothing in the published literature describes this exact algorithm; a factual claim checked against the record (patent/reviewer bar) | None pass |
| 4 | **Problem-level** — new problem solved | The algorithm addresses a problem no one had posed, or a constraint no one had optimized for; the *purpose* is original | None pass |
| 5 | **Result-level** — provably better | A new asymptotic or constant-factor improvement with a proof; the result itself advances the state of the art | None pass |
| 6 | **Colloquial / marketing** — "interesting" | Just means non-obvious to a beginner; no real test | All 10 pass |

The original prompt most likely intended reading #6 (or #1): "show me 10 algorithms that aren't the most boring version." The README presents the results as if they meet #3. That mismatch is the core finding of this audit — perfectly good *teaching* variants framed as *research* contributions.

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

### English Translation Provenance Audit

All 71 English translations across the eight runs (mistral_1, mistral_glm52, hf1_glm52) were compared against canonical published translators of Du Fu (Bynner, Hawkes, Watson, Seth, Waley) and the dominant online source (chinese-poems.com). **Finding: no verbatim or near-verbatim reproduction of any single published translation.** Every English section is a fresh literal rendering that shares vocabulary with published versions (as expected for literal translation of classical Chinese), but no full poem matches any one named translator.

**Run-to-run variation is the strongest signal.** A memorized text would be identical across runs; the model drifts on every poem. For 春望 (Spring Prospect) alone:

| Run | Opening line | "flowers..." line |
| :--- | :--- | :--- |
| mistral_1 (night) | "The state is broken, hills and rivers remain" | "flowers shed tears" |
| mistral_glm52 (night) | "The state is shattered, but the mountains and rivers remain" | "flowers bring forth tears" |
| mistral_glm52 (morning) | "The state is shattered, but the mountains and trees grow thick" | "flowers draw tears" |
| mistral_glm52 (afternoon) | "The state is shattered, but mountains and rivers remain" | "flowers draw tears" |

**Distinctive canonical "fingerprints" are absent.** Each major translator has a recognizable tell; none appear:

| Translator | Distinctive tell | Representative model output |
| :--- | :--- | :--- |
| Bynner (*The Jade Mountain*) | "The country is broken, though hills and rivers remain"; "birds alarm the heart"; "Beacon fires join three months" | "The state is shattered... birds startle the heart... The beacon fires have burned for three months" — differs |
| Hawkes (*A Little Primer of Tu Fu*) | "The state may fall, but the hills and streams remain" | differs |
| Watson (*The Columbia Book of Chinese Poetry*) | terse, compressed ("Swift wind, heaven high, an ape's cry of grief") | full sentences ("The wind is swift, the sky is high, the apes wail in sorrow") — differs |
| Seth (*Three Chinese Poets*) | rhyming metrical ("The state lies ruined; hills and streams survive") | no rhyme anywhere — differs |

**Partial line overlaps are coincidental, not copying.** Two glm52 runs produce "Feeling the times, flowers draw tears," identical to Bynner's first couplet, but Bynner's surrounding lines ("birds alarm the heart", "Beacon fires join three months", "I scratch my head") all differ from the model's ("birds startle the heart", "The beacon fires have burned for three months", "I scratch my white hair"). This is convergence on the most literal reading of 感时花溅泪, not reproduction. The same holds for 绝句 ("Two golden orioles sing in the green willows" is close to chinese-poems.com but diverges in every subsequent line).

**Reasoning-mode traces confirm on-the-fly composition.** The hf1_glm52 files contain a visible chain-of-thought block before the poem, explicitly drafting and rejecting translation choices before emitting the final three sections.

**Scope and caveat.** This audit checked the most anthologized translators (Bynner, Hawkes, Watson, Seth, Waley) plus chinese-poems.com. It did not exhaustively check every academic translator (e.g., Stephen Owen, McCraw). The run-to-run drift and the absence of any single translator's fingerprint across a full poem make verbatim copying very unlikely, but a line-level overlap with a less-canonical source cannot be fully ruled out without checking every published Du Fu translation.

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
