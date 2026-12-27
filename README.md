> 🇧🇷 **Português:** [Leia este README em Português](README.pt-BR.md)

# Minimum Escape Head Start in a Weighted Graph (TP2 - Na Tora)

Practical Assignment 2 developed for the **Algorithms I** course at the Department of Computer Science, **Federal University of Minas Gerais (DCC/UFMG)**.

---

## 📌 Project Overview

The campus map is modeled as a simple connected weighted graph with $N$ rooms and $M$ bidirectional corridors of length $d$. The protagonist starts in room $1$ heading toward the exit in room $N$, while $K$ pursuers simultaneously leave their initial rooms $k_i$ at time $t = 0$.

- The protagonist traverses a corridor of length $d$ in $d$ seconds.
- Each pursuer traverses the same corridor in $2d$ seconds.
- Reaching a room at the exact same instant as a pursuer is allowed, but passing through a room after a pursuer has already arrived is forbidden.

The goal is to determine the **minimum head start** $T \ge 0$ (departing at time $-T$) needed so that a safe route exists from room $1$ to room $N$.

---

## 🏗️ Strategy & Implementation Decisions

The solution combines **Multi-Source Dijkstra** with **Binary Search on the Answer**:

1. **Pursuer Precomputation (Multi-Source Dijkstra):**
   - All $K$ initial pursuer positions are pushed into a min-priority queue (`priority_queue`) with initial time `0`.
   - The algorithm computes `distF[v]`, the earliest time any pursuer can reach room $v$, weighting each edge as $2d$.

2. **Binary Search on the Head Start (`low` .. `high`):**
   - Escape feasibility is monotonic with respect to the head start $T$: if escaping is possible when leaving $T$ seconds early, it remains possible for any $T' > T$.
   - For each candidate `mid`, a Dijkstra search runs from room `1` starting at `start_time = -mid`.
   - An edge $(u \to v)$ of weight $d$ is relaxed only if the arrival time `d_u + w` satisfies `d_u + w <= distF[v]`, ensuring no pursuer arrives at room $v$ earlier.
   - If vertex $N$ is reached, the upper bound shrinks (`high = mid - 1`) to minimize the answer; otherwise, `low = mid + 1`.

3. **Precision & Performance:**
   - Uses 64-bit integers (`long long`) for distances and search bounds, preventing overflow for $N, M \le 10^5$ and $d \le 20000$.
   - Fast I/O via `ios_base::sync_with_stdio(false)` and `cin.tie(NULL)`.

---

## ⏱️ Complexity Analysis

* **Time:** $O\big((N + M) \log N \cdot \log(\text{MAX\_T})\big)$, where the multi-source Dijkstra runs in $O((N + M) \log N)$ and the binary search performs $O(\log(\text{MAX\_T}))$ Dijkstra checks.
* **Space:** $O(N + M)$, for the adjacency list, distance arrays (`distF`, `distA`), and priority queues.

---

## 🚀 Build & Run

```bash
# Compile with g++ (C++17)
g++ -O2 -std=c++17 tp2.cpp -o tp2

# Or via Makefile
make

# Run with standard input redirection
./tp2 < input.txt
```

### Examples

**Input 1:**
```text
4 3 1
1 2 40
2 3 10
2 4 30
3
```

**Output 1:**
```text
20
```

**Input 2:**
```text
5 4 3
1 2 10
5 2 10
3 2 6
4 5 15
1 4 3
```

**Output 2:**
```text
0
```
