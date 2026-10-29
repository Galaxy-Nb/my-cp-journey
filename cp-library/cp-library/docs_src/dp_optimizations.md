---
title: DP optimizations (D&C, Knuth, CHT, Aliens)
level: Grandmaster
summary: Four standard ways to cut a slow DP from O(k·n²) or O(n³) down to O(k·n log n), O(n²), O(n) or O(n log C).
---
## Part 1 — Using it (black box)

| Technique | DP shape | Condition | Speed-up |
|---|---|---|---|
| **Divide & Conquer** | `dp[i][j] = min_{p<j} dp[i−1][p] + cost(p, j)` | optimal p is monotone in j (cost satisfies the quadrangle inequality) | O(k n²) → O(k n log n) |
| **Knuth** | `dp[l][r] = min_{l<m<r} dp[l][m] + dp[m][r] + w(l, r)` | opt(l, r−1) ≤ opt(l, r) ≤ opt(l+1, r) | O(n³) → O(n²) |
| **Convex Hull Trick** | `dp[i] = min_j (k_j · x_i + b_j)` | slopes monotone & queries monotone (else Li Chao) | O(n²) → O(n) |
| **Aliens / WQS** | "use exactly k items" | answer(k) convex in k | removes the k dimension: × O(log C) |

```cpp
// split [0, n) into k segments minimising sum of cost(l, r):
long long best = divide_conquer_dp<long long>(n, k, [&](int l, int r) { return cost(l, r); });

// optimal merging of adjacent piles, w(l, r) = sum of a[l..r):
long long m = knuth_dp<long long>(n, [&](int l, int r) { return pre[r] - pre[l]; });

MonotoneCHT<long long> cht;         // add slopes in non-increasing order, query x non-decreasing
cht.add(k, b);  cht.query(x);       // min of k*x + b

// solve(lambda) -> {min over solutions of (cost - lambda*count), count of that optimum (largest on ties)}
long long ans = aliens(k, -1e12, 1e12, solve);
```

**Quadrangle inequality** (for D&C and Knuth): `cost(a, c) + cost(b, d) ≤ cost(a, d) + cost(b, c)` for a ≤ b ≤ c ≤ d. True for things like (segment sum)², segment variance, number of inversions in a segment… When unsure: write the O(n²) DP, print opt indices on random tests, and check they're monotone.

## Part 2 — How it works inside

**Divide & Conquer.** For one layer, compute `dp[mid]` for the middle j by trying all p in the allowed window [optL, optR]; let `best_p` be the winner. Because opt is monotone, every j < mid has opt ≤ best_p and every j > mid has opt ≥ best_p. Recurse on both halves with the narrowed windows. Each recursion level scans O(n) candidates in total and there are log n levels.

**Knuth.** Computing intervals by increasing length, the optimal split of [l, r) lies between the optimal splits of [l, r−1) and [l+1, r). Summing those window sizes over all l for a fixed length telescopes to O(n), so O(n²) overall.

**Convex Hull Trick.** Each j gives a line y = k_j·x + b_j; dp[i] is the lowest line at x_i — the *lower envelope*. With slopes added in decreasing order, a new line can only make lines at the end of the deque useless (`bad()` checks whether the middle line is ever the minimum, via intersection points, using `__int128` to avoid overflow). With non-decreasing queries, lines at the front that are no longer best never will be again, so pop them. Each line enters and leaves once: O(n).

**Aliens trick (Lagrangian relaxation).** "Exactly k items" adds a whole DP dimension. Instead give each item a reward λ (cost − λ·count) and solve without the limit — usually an easy O(n) or O(n log n) DP. A bigger λ makes the optimum use more items. If answer(k) is convex in k, some λ makes k optimal; binary search for the smallest λ whose optimum uses ≥ k items, and undo the reward: answer = value + λ·k. (Ties must report the largest count for this formula to be exact.)

## Practice problems

- [CF 321E — Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) — divide & conquer optimization (fast I/O needed).
- [CF 868F — Yet Another Minimization Problem](https://codeforces.com/problemset/problem/868/F) — D&C with a Mo-like moving cost window.
- [CF 1279F — New Year and Handle Change](https://codeforces.com/problemset/problem/1279/F) — Aliens trick over k segments.
