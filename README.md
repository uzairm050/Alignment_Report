# 🧬 Sequence Alignment Algorithms in C

> **Pairwise sequence alignment using Recursive and Dynamic Programming approaches**  
> Needleman-Wunsch (Global) · Smith-Waterman (Local)  
> Implemented in C

---

## 📋 Table of Contents

- [Overview](#overview)
- [Algorithms Implemented](#algorithms-implemented)
- [Repository Structure](#repository-structure)
- [Sequences & Scoring](#sequences--scoring)
- [Build & Run](#build--run)
- [Output](#output)
- [Results Summary](#results-summary)
- [Algorithm Theory](#algorithm-theory)
- [Complexity Analysis](#complexity-analysis)
- [Tool Verification](#tool-verification)
- [References](#references)

---

## Overview

This repository implements **six pairwise sequence alignment algorithms** in C, demonstrating the progression from basic recursion to optimised Dynamic Programming for two classical alignment problems:

- **Needleman-Wunsch (1970)** — Global alignment (align full sequences end-to-end)
- **Smith-Waterman (1981)** — Local alignment (find the best-matching sub-region)

Each algorithm is implemented in **three paradigms**:

| # | Paradigm | Description |
|---|----------|-------------|
| 1 | **Naive Recursive** | Direct implementation of the recurrence — no caching, exponential time |
| 2 | **Top-Down Memoization** | Recursion + 2D memo table — eliminates recomputation, O(n×m) |
| 3 | **Bottom-Up Tabulation** | Iterative matrix fill — standard production approach, O(n×m) |

Based on the reference repository:  
🔗 [`https://github.com/tahashmi/algos/tree/main/alignment`](https://github.com/tahashmi/algos/tree/main/alignment)

Results cross-verified using the **Freiburg RNA Tools Teaching** suite:  
🔗 [Needleman-Wunsch Tool](https://rna.informatik.uni-freiburg.de/Teaching/index.jsp?toolName=Needleman-Wunsch)  
🔗 [Smith-Waterman Tool](https://rna.informatik.uni-freiburg.de/Teaching/index.jsp?toolName=Smith-Waterman)

---

## Algorithms Implemented

### Needleman-Wunsch — Global Alignment

| # | File | Approach | Time | Space |
|---|------|----------|------|-------|
| 1 | `needleman-wunsch-alignment-naive-recursive.c` | Naive Recursion | O(3^(n+m)) | O(n+m) |
| 2 | `needleman-wunsch-alignment-top-down-memoization.c` | Top-Down Memoization | O(n×m) | O(n×m) |
| 3 | `needleman-wunsch-alignment-bottom-up-tabulation.c` | Bottom-Up Tabulation | O(n×m) | O(n×m) |

### Smith-Waterman — Local Alignment

| # | File | Approach | Time | Space |
|---|------|----------|------|-------|
| 4 | `smith-waterman-alignment-naive-recursive.c` | Naive Recursion | O(3^(n×m)) | O(n+m) |
| 5 | `smith-waterman-alignment-top-down-memoization.c` | Top-Down Memoization | O(n×m) | O(n×m) |
| 6 | `smith-waterman-alignment-bottom-up-tabulation.c` | Bottom-Up Tabulation | O(n×m) | O(n×m) |

---

## Repository Structure

```
alignment/
├── README.md
├── Makefile
├── alignment/
│   ├── needleman-wunsch-alignment-naive-recursive.c
│   ├── needleman-wunsch-alignment-top-down-memoization.c
│   ├── needleman-wunsch-alignment-bottom-up-tabulation.c
│   ├── smith-waterman-alignment-naive-recursive.c
│   ├── smith-waterman-alignment-top-down-memoization.c
│   └── smith-waterman-alignment-bottom-up-tabulation.c
├── images/
│   ├── nw-input.png            ← Freiburg NW tool input setup
│   ├── nw-matrix.png           ← NW scoring matrix output
│   ├── nw-traceback.png        ← NW traceback path highlighted
│   ├── sw-input.png            ← Freiburg SW tool input setup
│   ├── sw-matrix-at.png        ← SW matrix: optimal alignment AT/AT
│   └── sw-matrix-ca.png        ← SW matrix: alternative alignment CA/CA
└── output/
    └── results.txt
```

---

## Sequences & Scoring

```
Seq A : GATTACA   (length = 7)
Seq B : GCATGCU   (length = 7)
```

### Scoring Parameters

| Parameter | Score |
|-----------|:-----:|
| Match | `+1` |
| Mismatch | `-1` |
| Gap (insertion / deletion) | `-2` |
| Floor (Smith-Waterman only) | `0` |

Scoring constants are defined at the top of every `.c` file:

```c
#define MATCH     1
#define MISMATCH -1
#define GAP      -2
```

---

## Build & Run

### Requirements

- GCC (or any C99-compatible compiler)
- `make`

### Using Makefile

```bash
# Build all 6 programs
make

# Build and run all 6 programs
make run

# Clean compiled binaries
make clean
```

### Manual Compilation

```bash
# Needleman-Wunsch
gcc -Wall -std=c99 alignment/needleman-wunsch-alignment-naive-recursive.c      -o nw_naive
gcc -Wall -std=c99 alignment/needleman-wunsch-alignment-top-down-memoization.c -o nw_memo
gcc -Wall -std=c99 alignment/needleman-wunsch-alignment-bottom-up-tabulation.c -o nw_dp

# Smith-Waterman
gcc -Wall -std=c99 alignment/smith-waterman-alignment-naive-recursive.c        -o sw_naive
gcc -Wall -std=c99 alignment/smith-waterman-alignment-top-down-memoization.c   -o sw_memo
gcc -Wall -std=c99 alignment/smith-waterman-alignment-bottom-up-tabulation.c   -o sw_dp
```

---

## Output

Every program prints three things:
1. **Full scoring matrix** — D (NW) or H (SW) with all cell values
2. **Optimal alignment** — with match `|` · mismatch `.` · gap ` ` indicator
3. **Optimal score** — and traceback start cell for SW

### Needleman-Wunsch Output (all 3 methods produce identical matrix & alignment)

```
============================================================
  Needleman-Wunsch Global Alignment -- Bottom-Up Tabulation
============================================================
  Seq A : GATTACA
  Seq B : GCATGCU
  Match=1  Mismatch=-1  Gap=-2

  Scoring Matrix (D):

         -     G     C     A     T     G     C     U
  -      0    -2    -4    -6    -8   -10   -12   -14
  G     -2     1    -1    -3    -5    -7    -9   -11
  A     -4    -1     0     0    -2    -4    -6    -8
  T     -6    -3    -2    -1     1    -1    -3    -5
  T     -8    -5    -4    -3     0     0    -2    -4
  A    -10    -7    -6    -3    -2    -1    -1    -3
  C    -12    -9    -6    -5    -4    -3     0    -2
  A    -14   -11    -8    -5    -6    -5    -2    -1

  --- METHOD 3: BOTTOM-UP TABULATION ---
  Score : -1

  Seq A : GATTACA
          |..|.|.
  Seq B : GCATGCU
============================================================
```

### Smith-Waterman Output (all 3 methods produce identical matrix & alignment)

```
============================================================
  Smith-Waterman Local Alignment -- Bottom-Up Tabulation
============================================================
  Seq A : GATTACA
  Seq B : GCATGCU
  Match=1  Mismatch=-1  Gap=-2  Floor=0

  Scoring Matrix (H):

         -     G     C     A     T     G     C     U
  -      0     0     0     0     0     0     0     0
  G      0     1     0     0     0     1     0     0
  A      0     0     0     1     0     0     0     0
  T      0     0     0     0     2     0     0     0
  T      0     0     0     0     1     1     0     0
  A      0     0     0     1     0     0     0     0
  C      0     0     1     0     0     0     1     0
  A      0     0     0     2     0     0     0     0

  --- METHOD 3: BOTTOM-UP TABULATION (LOCAL) ---
  Max Score        : 2
  Traceback Start  : H[3][4]

  Seq A : AT
          ||
  Seq B : AT
============================================================
```

Full output for all six methods → [`output/results.txt`](output/results.txt)

---

## Results Summary

| Algorithm | Type | Approach | Score | Aligned Seq A | Aligned Seq B |
|-----------|------|----------|:-----:|:---:|:---:|
| NW Naive Recursive | Global | Naive | **-1** | `GATTACA` | `GCATGCU` |
| NW Top-Down Memo | Global | Memoization | **-1** | `GATTACA` | `GCATGCU` |
| NW Bottom-Up DP | Global | Tabulation | **-1** | `GATTACA` | `GCATGCU` |
| SW Naive Recursive | Local | Naive | **2** | `AT` | `AT` |
| SW Top-Down Memo | Local | Memoization | **2** | `AT` | `AT` |
| SW Bottom-Up DP | Local | Tabulation | **2** | `AT` | `AT` |

> All three implementations per algorithm produce **identical scores and alignments** — they all solve the same recurrence, just in different orders. The SW local score (2) is higher than the NW global score (−1) because local alignment ignores poor-matching ends and focuses on the best internal sub-region (`AT/AT`).

---

## Algorithm Theory

### 1. Needleman-Wunsch — Global Alignment

Aligns two sequences across their **entire length**. Every position must be aligned, with gaps penalised throughout.

**Recurrence:**
```
F(i,j) = max {
    F(i-1, j-1) + s(aᵢ, bⱼ)   -- diagonal: match / mismatch
    F(i-1, j)   + GAP           -- up:       gap in Seq B
    F(i,   j-1) + GAP           -- left:     gap in Seq A
}

Base cases:   F(0,j) = j × GAP     F(i,0) = i × GAP
Traceback:    F(n,m) → F(0,0)
```

### 2. Smith-Waterman — Local Alignment

Finds the **highest-scoring sub-region** between two sequences. Values floored at 0 so poor sub-alignments are discarded.

**Recurrence:**
```
H(i,j) = max {
    0                            -- floor:    restart (local property)
    H(i-1, j-1) + s(aᵢ, bⱼ)   -- diagonal: match / mismatch
    H(i-1, j)   + GAP           -- up:       gap in Seq B
    H(i,   j-1) + GAP           -- left:     gap in Seq A
}

Base cases:   H(0,j) = 0     H(i,0) = 0
Traceback:    max(H) → 0
```

### 3. Implementation Paradigms

**Naive Recursive** — Direct translation of the recurrence into C. No caching — same subproblems recomputed exponentially. Good for understanding the algorithm, impractical for long sequences.

**Top-Down Memoization** — Recursion + 2D `memo[][]` array. Checks if `F(i,j)` is already stored before computing. Each subproblem computed at most once → O(n×m). Combines intuitive recursive structure with practical efficiency.

**Bottom-Up Tabulation** — Iterative matrix fill using two nested loops, row by row. No recursion overhead, no stack risk. Standard production approach used in EMBOSS Needle, EMBOSS Water, and BioPython.

---

## Complexity Analysis

| Method | Time | Space | Stack Risk | Suitable for Long Sequences |
|--------|------|-------|:---:|:---:|
| Naive Recursive | O(3^(n+m)) | O(n+m) | ⚠️ Yes | ❌ |
| Top-Down Memo | O(n×m) | O(n×m) | ⚠️ Deep recursion | ⚠️ Limited |
| Bottom-Up DP | O(n×m) | O(n×m) | ✅ None | ✅ Yes |

---

## Tool Verification

All six implementations were cross-verified against the **Freiburg RNA Tools** online teaching tools using the same sequences and scoring parameters.

### Needleman-Wunsch Verification

**Input setup — Seq A: GATTACA, Seq B: GCATGCU, Match=1, Mismatch=−1, Gap=−2**

![NW Input](images/nw-input.png)

**Output matrix — Score: −1**

![NW Matrix](images/nw-matrix.png)

**Traceback path highlighted**

![NW Traceback](images/nw-traceback.png)

---

### Smith-Waterman Verification (Local Alignment)

**Input setup — Seq A: GATTACA, Seq B: GCATGCU, Match=1, Mismatch=−1, Gap=−2**

![SW Input](images/sw-input.png)

**Output matrix — Score: 2 | Traceback path for optimal local alignment AT/AT**

![SW Matrix AT](images/sw-matrix-at.png)

**Alternative optimal alignment CA/CA (score: 2)**

![SW Matrix CA](images/sw-matrix-ca.png)

> The tool reports two equally optimal local alignments: `AT/AT` and `CA/CA`, both scoring **2**. Our C implementation finds `AT/AT` (traceback from H[3][4]).

---

> ✅ Scores and alignment paths produced by all six C programs match the Freiburg tool output exactly.

---

## References

1. **Needleman, S.B. & Wunsch, C.D.** (1970). A general method applicable to the search for similarities in the amino acid sequence of two proteins. *Journal of Molecular Biology*, 48(3), 443–453.

2. **Smith, T.F. & Waterman, M.S.** (1981). Identification of common molecular subsequences. *Journal of Molecular Biology*, 147(1), 195–197.

3. **Freiburg RNA Tools** — Needleman-Wunsch Teaching Tool:  
   https://rna.informatik.uni-freiburg.de/Teaching/index.jsp?toolName=Needleman-Wunsch

4. **Freiburg RNA Tools** — Smith-Waterman Teaching Tool:  
   https://rna.informatik.uni-freiburg.de/Teaching/index.jsp?toolName=Smith-Waterman

5. **Reference Implementation Repository (tahashmi/algos)**:  
   https://github.com/tahashmi/algos/tree/main/alignment

6. **An Analysis of Pairwise Sequence Alignment Algorithm Complexities** — Needleman-Wunsch, Smith-Waterman, FASTA, BLAST and Gapped BLAST.
