---
title: DP optimizations (D&C, Knuth, CHT, Aliens)
level: Grandmaster
summary: Four standard ways to cut a slow DP from O(k·n²) or O(n³) down to O(k·n log n), O(n²), O(n) or O(n log C).
---
## Part 1 — Using it (black box)

**In one line:** four standard ways to make a correct-but-slow DP fast enough — divide & conquer optimization, Knuth's optimization, the monotone convex hull trick, and the Aliens (Lagrangian) trick.

### When to use it

You already have a DP that is too slow. Match its shape:

| Your DP looks like | Use | Speed-up |
|---|---|---|
| `dp[j][i] = min over p < i of dp[j−1][p] + cost(p, i)` — split an array into **k groups** | `divide_conquer_dp` | O(k·n²) → O(k·n log n) |
| `dp[l][r] = min over l < m < r of dp[l][m] + dp[m][r] + w(l, r)` — **merging intervals** (optimal merge, optimal BST) | `knuth_dp` | O(n³) → O(n²) |
| `dp[i] = min over j of (k_j · x_i + b_j)`, slopes added in sorted order, queries x sorted | `MonotoneCHT` | O(n²) → O(n) |
| same but arbitrary order | Li Chao tree (`02_data_structures/li_chao_tree`) | O(n log C) |
| "choose **exactly k** items/segments" and the answer is convex in k | `aliens` | removes the k dimension, × O(log C) |

**When do D&C and Knuth apply?** When `cost` satisfies the *quadrangle inequality* `cost(a, c) + cost(b, d) ≤ cost(a, d) + cost(b, c)` for a ≤ b ≤ c ≤ d. Typical costs that satisfy it: (sum of the segment)², number of pairs of equal elements inside the segment, variance-like costs, sum of the segment for interval merging. If unsure: write the slow DP, print the optimal split points on random tests, and check they're monotone.

**Signals in the statement:** "split into k contiguous groups minimising Σ cost(group)", n up to 10⁴–10⁵ with k up to a few hundred; "merge adjacent piles"; DP with a product term `b[j]·x[i]`.

### Interface

| Call | Meaning | Time |
|---|---|---|
| `divide_conquer_dp<T>(n, k, cost)` | min total cost of splitting `[0, n)` into exactly k non-empty segments; `cost(l, r)` = cost of segment `[l, r)` (should be O(1), e.g. via prefix sums) | O(k · n log n) |
| `knuth_dp<T>(n, w)` | `dp[0][n]` for `dp[l][r] = min dp[l][m] + dp[m][r] + w(l, r)`, `dp[i][i+1] = 0`; `w(l, r)` for the range `[l, r)` | O(n²) |
| `MonotoneCHT<T> cht;` `cht.add(k, b)` `cht.query(x)` | lower envelope of lines; **slopes non-increasing** over `add`s, **x non-decreasing** over queries; returns min k·x + b | O(1) amortised |
| `aliens(k, lo, hi, solve)` | `solve(λ)` must return `{min over solutions of (cost − λ·count), count of that optimum (largest on ties)}`; returns the optimal cost using exactly k | O(log(hi − lo) · solve) |

### How to use it, step by step

1. Write the slow DP and test it on small cases.
2. Identify the shape; check the condition (monotone optimum / convexity) on random tests against the slow version.
3. Replace the slow DP by the matching call, keeping `cost` O(1) with prefix sums.

### Worked example

*Problem:* split an array into exactly k contiguous groups minimising Σ (group sum)²; then compute the optimal cost of merging adjacent piles (merging two piles costs their total size) — Knuth.

```example
// paste: dp_optimizations
int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n), pre(n + 1, 0);
    for (int i = 0; i < n; i++) cin >> a[i], pre[i + 1] = pre[i] + a[i];
    auto seg_sq = [&](int l, int r) { long long s = pre[r] - pre[l]; return s * s; };
    cout << divide_conquer_dp<long long>(n, k, seg_sq) << '\n';
    cout << knuth_dp<long long>(n, [&](int l, int r) { return pre[r] - pre[l]; }) << '\n';
    // CHT: dp[i] = min_j dp[j] + (pre[i]-pre[j])^2 + 10  (any number of groups, each costs 10 extra)
    MonotoneCHT<long long> cht;
    vector<long long> dp(n + 1, 0);
    cht.add(-2 * pre[0], dp[0] + pre[0] * pre[0]);
    for (int i = 1; i <= n; i++) {
        dp[i] = cht.query(pre[i]) + pre[i] * pre[i] + 10;
        cht.add(-2 * pre[i], dp[i] + pre[i] * pre[i]);
    }
    cout << dp[n] << '\n';
}
```

```input
5 2
1 3 2 4 1
```

```output
61
26
75
```

(k = 2 groups: [1 3 2] [4 1] → 36 + 25 = 61. Merging piles 1 3 2 4 1 optimally costs 26. With an extra cost of 10 per group, the best split is [1 3] [2] [4 1]: 16 + 4 + 25 + 3·10 = 75.)

### Gotchas

- These are *optimizations*: they give wrong answers silently if the condition doesn't hold. Always verify against the slow DP on random small inputs.
- `MonotoneCHT` needs slopes added in non-increasing order and queries in non-decreasing x — with prefix sums of positive numbers both hold automatically (slopes −2·pre decrease, x = pre increases).
- `aliens` needs integer costs and a sensible λ range (e.g. ±10¹²).

## Part 2 — How it works inside

**Divide & Conquer.** For one layer, compute `dp[mid]` for the middle j by trying all p in the allowed window [optL, optR]; let `best_p` be the winner. Because opt is monotone, every j < mid has opt ≤ best_p and every j > mid has opt ≥ best_p. Recurse on both halves with the narrowed windows. Each recursion level scans O(n) candidates in total and there are log n levels.

**Knuth.** Computing intervals by increasing length, the optimal split of [l, r) lies between the optimal splits of [l, r−1) and [l+1, r). Summing those window sizes over all l for a fixed length telescopes to O(n), so O(n²) overall.

**Convex Hull Trick.** Each j gives a line y = k_j·x + b_j; dp[i] is the lowest line at x_i — the *lower envelope*. With slopes added in decreasing order, a new line can only make lines at the end of the deque useless (`bad()` checks whether the middle line is ever the minimum, via intersection points, using `__int128` to avoid overflow). With non-decreasing queries, lines at the front that are no longer best never will be again, so pop them. Each line enters and leaves once: O(n).

**Aliens trick (Lagrangian relaxation).** "Exactly k items" adds a whole DP dimension. Instead give each item a reward λ (cost − λ·count) and solve without the limit — usually an easy O(n) or O(n log n) DP. A bigger λ makes the optimum use more items. If answer(k) is convex in k, some λ makes k optimal; binary search for the smallest λ whose optimum uses ≥ k items, and undo the reward: answer = value + λ·k. (Ties must report the largest count for this formula to be exact.)

## Practice problems

- [CF 321E — Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) — divide & conquer optimization (fast I/O needed).
- [CF 868F — Yet Another Minimization Problem](https://codeforces.com/problemset/problem/868/F) — D&C with a Mo-like moving cost window.
- [CF 1279F — New Year and Handle Change](https://codeforces.com/problemset/problem/1279/F) — Aliens trick over k segments.
