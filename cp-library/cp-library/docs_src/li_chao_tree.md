---
title: Li Chao tree (lines, min/max at a point)
level: Candidate Master
summary: Insert lines y = kx + m in any order and ask for the minimum (or maximum) value at any x — O(log range) each.
---
## Part 1 — Using it (black box)

**When to use.** DP transitions of the form `dp[i] = min over j of (k_j · x_i + m_j)` — the **convex hull trick** — when slopes or query points come in arbitrary order. Also "segments" (a line valid only on [l, r]).

```cpp
LiChao<long long> lc(-1000000000, 1000000000);   // minimum, integer x in [lo, hi]
LiChao<long long, true> mx(0, 1000000);          // maximum
lc.add_line(k, m);              // y = k*x + m
lc.add_segment(k, m, l, r);     // only for x in [l, r]
long long y = lc.query(x);      // INF (or -INF for max) if no line covers x
```

| Operation | Time |
|---|---|
| `add_line`, `query` | O(log(hi − lo)) |
| `add_segment` | O(log²(hi − lo)) |
| memory | one node per line (lines) / O(log) per segment |

> **Gotchas.** `k * x + m` must fit in `T` for every x in the range — with |k|, |x| ≤ 10⁹ and |m| ≤ 10¹⁸ that overflows `long long`; shrink the range or use `__int128`. Queries must be integers in [lo, hi].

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
