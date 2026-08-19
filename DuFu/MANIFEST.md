# DuFu TPS Performance Traces Manifest

This manifest catalogs all **72 TPS trace CSV files** generated during performance evaluations of **Mistral 1** vs **GLM 5.2** (`mistral_glm52` / `hf1_glm52`) in classical Chinese poetry generation tests.

---

## Executive Summary Table

| # | Run Batch | Timestamp Window (EDT) | Model | Mode | Files | Total Tokens | Avg TTFT | Active TPS | E2E TPS |
| :-: | :--- | :--- | :--- | :--- | :-: | :-: | :-: | :-: | :-: |
| **1** | **mistral_1 (Night Baseline)** | `2026-08-17 23:50:27` to `23:52:03` | `mistral_1` | Direct Generation | 10 | 1,857 | 0.0s | **21.34** | **21.34** |
| **2** | **mistral_glm52 (Night Initial Run)** | `2026-08-17 23:53:49` to `00:01:57` | `mistral_glm52` | Direct (High Latency) | 10 | 981 | 42.7s | **10.22** | **1.88** |
| **3** | **mistral_glm52 (Early Morning Test)** | `2026-08-18 07:30:48` | `mistral_glm52` | Direct (Single Test) | 1 | 70 | 14.0s | **14.00** | **3.68** |
| **4** | **mistral_1 (Early Morning Batch 1)** | `2026-08-18 07:37:10` to `07:47:18` | `mistral_1` | Direct Generation | 11 | 2,263 | 0.0s | **18.86** | **18.86** |
| **5** | **mistral_1 (Morning Run 2)** | `2026-08-18 07:49:12` to `07:50:49` | `mistral_1` | Direct Generation | 10 | 1,838 | 0.4s | **21.62** | **20.65** |
| **6** | **mistral_glm52 (Morning Run)** | `2026-08-18 07:52:53` to `07:55:33` | `mistral_glm52` | Direct (Recovered Latency) | 10 | 995 | 11.5s | **18.77** | **5.92** |
| **7** | **hf1_glm52 (Afternoon Reasoning Run)** | `2026-08-18 15:49:39` to `15:52:57` | `hf1_glm52` | Reasoning (`<think>` Enabled) | 10 | 2,755 | 0.7s | **14.27** | **13.78** |
| **8** | **mistral_glm52 (Afternoon High-Perf)** | `2026-08-18 16:10:19` to `16:10:53` | `mistral_glm52` | Direct (Optimized High-TPS) | 10 | 1,018 | 0.0s | **44.26** | **44.26** |

---

## Detailed Manifest by Batch

### 1. mistral_1 (Night Baseline)
* **Time Range**: `2026-08-17 23:50:27` to `2026-08-17 23:52:03`
* **Model**: `mistral_1`
* **Execution Mode**: Direct Generation
* **Description**: Baseline 10-poem generation run for Mistral 1.
* **Summary**: 10 files | 1,857 tokens (Think: 0, Regular: 1,857) | Avg TTFT: 0.0s | Active TPS: 21.34 | E2E TPS: 21.34

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260817_235027.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235027.csv) | 23:50:27 | Poem 01 | 0 | 138 | **138** | 0s | 6s | 6s | 23.00 | 23.00 | 28 |
| [tps+20260817_235038.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235038.csv) | 23:50:38 | Poem 02 | 0 | 182 | **182** | 0s | 9s | 9s | 20.22 | 20.22 | 39 |
| [tps+20260817_235046.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235046.csv) | 23:50:46 | Poem 03 | 0 | 137 | **137** | 0s | 6s | 6s | 22.83 | 22.83 | 28 |
| [tps+20260817_235114.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235114.csv) | 23:51:14 | Poem 04 | 0 | 524 | **524** | 0s | 27s | 27s | 19.41 | 19.41 | 25 |
| [tps+20260817_235125.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235125.csv) | 23:51:25 | Poem 05 | 0 | 202 | **202** | 0s | 9s | 9s | 22.44 | 22.44 | 28 |
| [tps+20260817_235131.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235131.csv) | 23:51:31 | Poem 06 | 0 | 105 | **105** | 0s | 5s | 5s | 21.00 | 21.00 | 28 |
| [tps+20260817_235138.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235138.csv) | 23:51:38 | Poem 07 | 0 | 106 | **106** | 0s | 5s | 5s | 21.20 | 21.20 | 29 |
| [tps+20260817_235145.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235145.csv) | 23:51:45 | Poem 08 | 0 | 142 | **142** | 0s | 6s | 6s | 23.67 | 23.67 | 28 |
| [tps+20260817_235153.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235153.csv) | 23:51:53 | Poem 09 | 0 | 134 | **134** | 0s | 6s | 6s | 22.33 | 22.33 | 28 |
| [tps+20260817_235203.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235203.csv) | 23:52:03 | Poem 10 | 0 | 187 | **187** | 0s | 8s | 8s | 23.38 | 23.38 | 28 |

---

### 2. mistral_glm52 (Night Initial Run)
* **Time Range**: `2026-08-17 23:53:49` to `2026-08-18 00:01:57`
* **Model**: `mistral_glm52`
* **Execution Mode**: Direct Generation (High Latency)
* **Description**: Initial GLM 5.2 run showing ~43s initial scheduling/pre-fill delay per poem.
* **Summary**: 10 files | 981 tokens (Think: 0, Regular: 981) | Avg TTFT: 42.7s | Active TPS: 10.22 | E2E TPS: 1.88

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260817_235349.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235349.csv) | 23:53:49 | Poem 01 | 0 | 71 | **71** | 43s | 6s | 49s | 11.83 | 1.45 | 23 |
| [tps+20260817_235450.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235450.csv) | 23:54:50 | Poem 02 | 0 | 93 | **93** | 46s | 13s | 59s | 7.15 | 1.58 | 37 |
| [tps+20260817_235609.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235609.csv) | 23:56:09 | Poem 03 | 0 | 283 | **283** | 51s | 27s | 78s | 10.48 | 3.63 | 34 |
| [tps+20260817_235659.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235659.csv) | 23:56:59 | Poem 04 | 0 | 85 | **85** | 42s | 6s | 48s | 14.17 | 1.77 | 36 |
| [tps+20260817_235750.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235750.csv) | 23:57:50 | Poem 05 | 0 | 48 | **48** | 45s | 5s | 50s | 9.60 | 0.96 | 22 |
| [tps+20260817_235834.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235834.csv) | 23:58:34 | Poem 06 | 0 | 51 | **51** | 41s | 2s | 43s | 25.50 | 1.19 | 50 |
| [tps+20260817_235928.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260817_235928.csv) | 23:59:28 | Poem 07 | 0 | 70 | **70** | 44s | 8s | 52s | 8.75 | 1.35 | 29 |
| [tps+20260818_000021.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_000021.csv) | 00:00:21 | Poem 08 | 0 | 76 | **76** | 41s | 10s | 51s | 7.60 | 1.49 | 33 |
| [tps+20260818_000103.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_000103.csv) | 00:01:03 | Poem 09 | 0 | 102 | **102** | 36s | 5s | 41s | 20.40 | 2.49 | 41 |
| [tps+20260818_000157.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_000157.csv) | 00:01:57 | Poem 10 | 0 | 102 | **102** | 38s | 14s | 52s | 7.29 | 1.96 | 27 |

---

### 3. mistral_glm52 (Early Morning Single Test)
* **Time Range**: `2026-08-18 07:30:48`
* **Model**: `mistral_glm52`
* **Execution Mode**: Direct Generation (Single Test)
* **Description**: Single-poem sanity test for GLM 5.2.
* **Summary**: 1 file | 70 tokens (Think: 0, Regular: 70) | Avg TTFT: 14.0s | Active TPS: 14.00 | E2E TPS: 3.68

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_073048.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073048.csv) | 07:30:48 | Poem 01 | 0 | 70 | **70** | 14s | 5s | 19s | 14.00 | 3.68 | 31 |

---

### 4. mistral_1 (Early Morning Batch 1)
* **Time Range**: `2026-08-18 07:37:10` to `2026-08-18 07:47:18`
* **Model**: `mistral_1`
* **Execution Mode**: Direct Generation
* **Description**: Early morning test batch for Mistral 1 (11 CSVs including poem 1 repeat).
* **Summary**: 11 files | 2,263 tokens (Think: 0, Regular: 2,263) | Avg TTFT: 0.0s | Active TPS: 18.86 | E2E TPS: 18.86

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_073710.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073710.csv) | 07:37:10 | Poem 01 (v1) | 0 | 135 | **135** | 0s | 6s | 6s | 22.50 | 22.50 | 27 |
| [tps+20260818_073724.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073724.csv) | 07:37:24 | Poem 02 | 0 | 189 | **189** | 0s | 12s | 12s | 15.75 | 15.75 | 19 |
| [tps+20260818_073734.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073734.csv) | 07:37:34 | Poem 03 | 0 | 135 | **135** | 0s | 9s | 9s | 15.00 | 15.00 | 24 |
| [tps+20260818_073744.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073744.csv) | 07:37:44 | Poem 04 | 0 | 141 | **141** | 0s | 8s | 8s | 17.62 | 17.62 | 23 |
| [tps+20260818_073754.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073754.csv) | 07:37:54 | Poem 05 | 0 | 188 | **188** | 0s | 8s | 8s | 23.50 | 23.50 | 28 |
| [tps+20260818_073805.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073805.csv) | 07:38:05 | Poem 06 | 0 | 201 | **201** | 0s | 10s | 10s | 20.10 | 20.10 | 26 |
| [tps+20260818_073837.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073837.csv) | 07:38:37 | Poem 07 | 0 | 520 | **520** | 0s | 31s | 31s | 16.77 | 16.77 | 25 |
| [tps+20260818_073845.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073845.csv) | 07:38:45 | Poem 08 | 0 | 106 | **106** | 0s | 6s | 6s | 17.67 | 17.67 | 25 |
| [tps+20260818_073852.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073852.csv) | 07:38:52 | Poem 09 | 0 | 109 | **109** | 0s | 5s | 5s | 21.80 | 21.80 | 27 |
| [tps+20260818_073911.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_073911.csv) | 07:39:11 | Poem 10 | 0 | 404 | **404** | 0s | 17s | 17s | 23.76 | 23.76 | 48 |
| [tps+20260818_074718.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_074718.csv) | 07:47:18 | Poem 01 (v2) | 0 | 135 | **135** | 0s | 8s | 8s | 16.88 | 16.88 | 22 |

---

### 5. mistral_1 (Morning Run 2)
* **Time Range**: `2026-08-18 07:49:12` to `2026-08-18 07:50:49`
* **Model**: `mistral_1`
* **Execution Mode**: Direct Generation
* **Description**: Formal morning comparison run for Mistral 1 (Run ID: `20260818_074906`).
* **Summary**: 10 files | 1,838 tokens (Think: 0, Regular: 1,838) | Avg TTFT: 0.4s | Active TPS: 21.62 | E2E TPS: 20.65

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_074912.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_074912.csv) | 07:49:12 | Poem 01 | 0 | 140 | **140** | 0s | 6s | 6s | 23.33 | 23.33 | 27 |
| [tps+20260818_074924.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_074924.csv) | 07:49:24 | Poem 02 | 0 | 180 | **180** | 2s | 8s | 10s | 22.50 | 18.00 | 27 |
| [tps+20260818_074933.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_074933.csv) | 07:49:33 | Poem 03 | 0 | 136 | **136** | 1s | 7s | 8s | 19.43 | 17.00 | 26 |
| [tps+20260818_074957.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_074957.csv) | 07:49:57 | Poem 04 | 0 | 527 | **527** | 0s | 22s | 22s | 23.95 | 23.95 | 28 |
| [tps+20260818_075007.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075007.csv) | 07:50:07 | Poem 05 | 0 | 195 | **195** | 1s | 8s | 9s | 24.38 | 21.67 | 35 |
| [tps+20260818_075014.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075014.csv) | 07:50:14 | Poem 06 | 0 | 105 | **105** | 0s | 5s | 5s | 21.00 | 21.00 | 27 |
| [tps+20260818_075023.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075023.csv) | 07:50:23 | Poem 07 | 0 | 102 | **102** | 0s | 7s | 7s | 14.57 | 14.57 | 19 |
| [tps+20260818_075031.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075031.csv) | 07:50:31 | Poem 08 | 0 | 138 | **138** | 0s | 7s | 7s | 19.71 | 19.71 | 43 |
| [tps+20260818_075041.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075041.csv) | 07:50:41 | Poem 09 | 0 | 178 | **178** | 0s | 8s | 8s | 22.25 | 22.25 | 44 |
| [tps+20260818_075049.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075049.csv) | 07:50:49 | Poem 10 | 0 | 137 | **137** | 0s | 7s | 7s | 19.57 | 19.57 | 26 |

---

### 6. mistral_glm52 (Morning Run)
* **Time Range**: `2026-08-18 07:52:53` to `2026-08-18 07:55:33`
* **Model**: `mistral_glm52`
* **Execution Mode**: Direct Generation (Recovered Latency)
* **Description**: Morning comparison run for GLM 5.2 (Run ID: `20260818_075232`) showing ~11.5s TTFT.
* **Summary**: 10 files | 995 tokens (Think: 0, Regular: 995) | Avg TTFT: 11.5s | Active TPS: 18.77 | E2E TPS: 5.92

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_075253.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075253.csv) | 07:52:53 | Poem 01 | 0 | 70 | **70** | 16s | 5s | 21s | 14.00 | 3.33 | 35 |
| [tps+20260818_075313.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075313.csv) | 07:53:13 | Poem 02 | 0 | 91 | **91** | 15s | 3s | 18s | 30.33 | 5.06 | 43 |
| [tps+20260818_075344.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075344.csv) | 07:53:44 | Poem 03 | 0 | 277 | **277** | 11s | 18s | 29s | 15.39 | 9.55 | 48 |
| [tps+20260818_075400.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075400.csv) | 07:54:00 | Poem 04 | 0 | 86 | **86** | 7s | 8s | 15s | 10.75 | 5.73 | 24 |
| [tps+20260818_075419.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075419.csv) | 07:54:19 | Poem 05 | 0 | 79 | **79** | 14s | 3s | 17s | 26.33 | 4.65 | 36 |
| [tps+20260818_075432.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075432.csv) | 07:54:32 | Poem 06 | 0 | 98 | **98** | 8s | 4s | 12s | 24.50 | 8.17 | 46 |
| [tps+20260818_075455.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075455.csv) | 07:54:55 | Poem 07 | 0 | 50 | **50** | 20s | 2s | 22s | 25.00 | 2.27 | 42 |
| [tps+20260818_075508.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075508.csv) | 07:55:08 | Poem 08 | 0 | 44 | **44** | 9s | 3s | 12s | 14.67 | 3.67 | 21 |
| [tps+20260818_075522.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075522.csv) | 07:55:22 | Poem 09 | 0 | 97 | **97** | 8s | 4s | 12s | 24.25 | 8.08 | 44 |
| [tps+20260818_075533.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_075533.csv) | 07:55:33 | Poem 10 | 0 | 103 | **103** | 7s | 3s | 10s | 34.33 | 10.30 | 47 |

---

### 7. hf1_glm52 (Afternoon Reasoning Run)
* **Time Range**: `2026-08-18 15:49:39` to `2026-08-18 15:52:57`
* **Model**: `hf1_glm52`
* **Execution Mode**: Reasoning (`<think>` Enabled)
* **Description**: Afternoon run enabling internal reasoning tokens (Run ID: `20260818_154924`).
* **Summary**: 10 files | 2,755 tokens (Think: 2,124, Regular: 631) | Avg TTFT: 0.7s | Active TPS: 14.27 | E2E TPS: 13.78

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_154939.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_154939.csv) | 15:49:39 | Poem 01 | 157 | 60 | **217** | 1s | 14s | 15s | 15.50 | 14.47 | 33 |
| [tps+20260818_155003.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155003.csv) | 15:50:03 | Poem 02 | 200 | 58 | **258** | 1s | 22s | 23s | 11.73 | 11.22 | 31 |
| [tps+20260818_155014.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155014.csv) | 15:50:14 | Poem 03 | 91 | 63 | **154** | 0s | 9s | 9s | 17.11 | 17.11 | 31 |
| [tps+20260818_155036.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155036.csv) | 15:50:36 | Poem 04 | 206 | 81 | **287** | 1s | 20s | 21s | 14.35 | 13.67 | 29 |
| [tps+20260818_155105.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155105.csv) | 15:51:05 | Poem 05 | 341 | 76 | **417** | 1s | 26s | 27s | 16.04 | 15.44 | 32 |
| [tps+20260818_155123.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155123.csv) | 15:51:23 | Poem 06 | 209 | 75 | **284** | 0s | 17s | 17s | 16.71 | 16.71 | 30 |
| [tps+20260818_155138.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155138.csv) | 15:51:38 | Poem 07 | 147 | 40 | **187** | 2s | 11s | 13s | 17.00 | 14.38 | 34 |
| [tps+20260818_155205.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155205.csv) | 15:52:05 | Poem 08 | 265 | 57 | **322** | 1s | 25s | 26s | 12.88 | 12.38 | 32 |
| [tps+20260818_155236.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155236.csv) | 15:52:36 | Poem 09 | 276 | 62 | **338** | 0s | 29s | 29s | 11.66 | 11.66 | 31 |
| [tps+20260818_155257.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_155257.csv) | 15:52:57 | Poem 10 | 232 | 59 | **291** | 0s | 20s | 20s | 14.55 | 14.55 | 33 |

---

### 8. mistral_glm52 (Afternoon High-Performance Run)
* **Time Range**: `2026-08-18 16:10:19` to `2026-08-18 16:10:53`
* **Model**: `mistral_glm52`
* **Execution Mode**: Direct Generation (Optimized High-TPS)
* **Description**: Optimized afternoon run achieving 44.26 TPS and 0.0s TTFT (Run ID: `20260818_161017`).
* **Summary**: 10 files | 1,018 tokens (Think: 0, Regular: 1,018) | Avg TTFT: 0.0s | Active TPS: 44.26 | E2E TPS: 44.26

| File Name | Timestamp | Target | Think | Regular | Total | TTFT | Active Sec | Total Sec | Active TPS | E2E TPS | Peak TPS |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| [tps+20260818_161019.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161019.csv) | 16:10:19 | Poem 01 | 0 | 71 | **71** | 0s | 3s | 3s | 23.67 | 23.67 | 31 |
| [tps+20260818_161022.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161022.csv) | 16:10:22 | Poem 02 | 0 | 99 | **99** | 0s | 2s | 2s | 49.50 | 49.50 | 56 |
| [tps+20260818_161026.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161026.csv) | 16:10:26 | Poem 03 | 0 | 80 | **80** | 0s | 2s | 2s | 40.00 | 40.00 | 42 |
| [tps+20260818_161032.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161032.csv) | 16:10:32 | Poem 04 | 0 | 285 | **285** | 0s | 4s | 4s | **71.25** | **71.25** | **82** |
| [tps+20260818_161036.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161036.csv) | 16:10:36 | Poem 05 | 0 | 95 | **95** | 0s | 2s | 2s | 47.50 | 47.50 | 62 |
| [tps+20260818_161039.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161039.csv) | 16:10:39 | Poem 06 | 0 | 105 | **105** | 0s | 2s | 2s | 52.50 | 52.50 | 64 |
| [tps+20260818_161042.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161042.csv) | 16:10:42 | Poem 07 | 0 | 46 | **46** | 0s | 2s | 2s | 23.00 | 23.00 | 42 |
| [tps+20260818_161046.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161046.csv) | 16:10:46 | Poem 08 | 0 | 105 | **105** | 0s | 2s | 2s | 52.50 | 52.50 | 66 |
| [tps+20260818_161050.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161050.csv) | 16:10:50 | Poem 09 | 0 | 74 | **74** | 0s | 2s | 2s | 37.00 | 37.00 | 37 |
| [tps+20260818_161053.csv](file:///Users/jon2allen/projects/glm/DuFu/tps+20260818_161053.csv) | 16:10:53 | Poem 10 | 0 | 58 | **58** | 0s | 2s | 2s | 29.00 | 29.00 | 32 |
