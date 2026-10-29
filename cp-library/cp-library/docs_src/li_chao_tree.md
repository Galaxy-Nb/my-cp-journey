---
title: Li Chao tree (lines, min/max at a point)
level: Candidate Master
summary: Insert lines y = kx + m in any order and ask for the minimum (or maximum) value at any x — O(log range) each.
---
## Part 1 — Using it (black box)

**In one line:** a collection of straight lines y = k·x + m where you can add lines and ask "which line is lowest (or highest) at this x?" in O(log range).

### When to use it

The classic setting is the **convex hull trick** in dynamic programming. A DP transition looks like

dp[i] = min over j < i of ( dp[j] + b[j]·x[i] + c[j] ) + d[i].

For a fixed j, the bracket is a **line in x[i]**: slope `b[j]`, intercept `dp[j] + c[j]`. So: after computing dp[j], add its line; to compute dp[i], query the minimum at x = x[i]. That turns O(n²) into O(n log C).

Other uses: "for each point, the max of a·x + b over a set of pairs (a, b)", lines that are valid only on an interval (`add_segment`), kinetic-style problems.

**Signals in the statement:** an O(n²) DP whose transition expands into `(something of j) × (something of i) + (only j) + (only i)`; queries "maximise a·x + b".

**Use something else when:** slopes are added in sorted order **and** queries come in sorted order → `MonotoneCHT` in `dp_optimizations` (O(1) amortised, simpler); the function isn't linear in x → think again (maybe Divide & Conquer optimization).

### Interface

x must be an **integer** in `[lo, hi]` (the range can be huge, e.g. ±10⁹; memory grows only with lines added).

| Call | What it does / returns | Time |
|---|---|---|
| `LiChao<T> lc(lo, hi)` | empty, answers **minimum** | O(1) |
| `LiChao<T, true> lc(lo, hi)` | empty, answers **maximum** | O(1) |
| `lc.add_line(k, m)` | add y = k·x + m (valid everywhere) | O(log(hi − lo)) |
| `lc.add_segment(k, m, l, r)` | add the line only for x in `[l, r]` | O(log²(hi − lo)) |
| `lc.query(x)` | min (or max) of all lines covering x; returns `LiChao<T>::INF` (or −INF) if none | O(log(hi − lo)) |

`T` is the type of k, m, x and the answer — usually `long long`; use `__int128`-safe values if `k·x` can overflow.

### How to use it, step by step

1. Expand your DP transition and identify, for each j, the slope and intercept, and for each i, the query point x.
2. Find the range of all query points → `[lo, hi]`.
3. Loop i in DP order: query → compute dp[i] → add dp[i]'s line for future states.
4. For maximisation use `LiChao<long long, true>`.

### Worked example

*Problem:* frog jumps. Stones 1..n with heights h[i]; jumping from j to i (j < i) costs (h[i] − h[j])² + C. Minimise the cost from stone 1 to stone n.
dp[i] = h[i]² + C + min over j of ( −2·h[j]·h[i] + dp[j] + h[j]² ) — the bracket is a line with slope −2h[j] and intercept dp[j] + h[j]², evaluated at x = h[i].

```example
// paste: li_chao_tree
int main() {
    int n;
    long long C;
    cin >> n >> C;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;
    LiChao<long long> lc(0, 1000000);            // heights are in [0, 1e6]
    vector<long long> dp(n);
    dp[0] = 0;
    lc.add_line(-2 * h[0], dp[0] + h[0] * h[0]);
    for (int i = 1; i < n; i++) {
        dp[i] = lc.query(h[i]) + h[i] * h[i] + C;
        lc.add_line(-2 * h[i], dp[i] + h[i] * h[i]);
    }
    cout << dp[n - 1] << '\n';
}
```

```input
5 6
1 2 3 4 5
```

```output
20
```

(Best: 1 → 3 → 5, costs (2² + 6) + (2² + 6) = 20.)

### Gotchas

- Overflow: `k * x` is computed in `T`. With |k|, |x| ≤ 10⁶ and |m| ≤ 10¹⁸ it's fine in `long long`; with |k|, |x| up to 10⁹ and big m it is not.
- Queries outside `[lo, hi]` are not supported — choose the range from the input bounds.
- `query` on an empty structure returns INF; check for it if "no line" is possible.

## Part 2 — How it works inside

**A segment tree over x.** Each node covers an interval [l, r] of x values and stores **one** line: the one that is best at the node's middle point. A query walks from the root to the leaf for x and takes the best value among the lines on that path (log levels).

**Inserting a line** into a node that already has one:

1. Compare the two lines at `mid`. Keep the winner in the node.
2. Two straight lines cross at most once. If the loser wins at the left end `l`, the crossing is in the left half, so the loser can only be useful there → recurse left. Otherwise it can only be useful in the right half → recurse right.

So each insertion follows a single path — O(log range). Nothing is ever deleted; a line that loses everywhere simply sinks to the bottom.

**Why correctness holds.** For any x, consider the best line overall. At every node on the path to x, either that line is stored there, or it was pushed further down *toward x's side*, because it only beats the stored line on that side. So it is found somewhere on the path.

**Segments.** A segment [l, r] is split like a range update into O(log) fully covered nodes, and inserted into each of those subtrees (each O(log)).

**Lazy nodes.** Children are created only when needed, so ranges like [−10⁹, 10⁹] cost no memory up front.

## Practice problems

- [CF 1179D — Fedor Runs for President](https://codeforces.com/problemset/problem/1179/D) — tree DP + line container.
- [CF 932F — Escape Through Leaf](https://codeforces.com/problemset/problem/932/F) — Li Chao trees merged small-to-large on a tree.
- [CF 319C — Kalila and Dimna in the Logging Industry](https://codeforces.com/problemset/problem/319/C) — classic convex hull trick DP.
