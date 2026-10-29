---
title: Floyd-Warshall (all-pairs shortest paths)
level: Pupil
summary: Shortest distances between every pair of vertices in O(V³) — three nested loops.
---
## Part 1 — Using it (black box)

**When to use.** V ≤ ~500 and you need distances between *all* pairs, or the graph changes by adding vertices one by one.

```cpp
auto d = make_dist_matrix<long long>(n);       // 0 on the diagonal, INF elsewhere
for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);   // (and d[v][u] for undirected)
floyd_warshall(d);
d[u][v];                // shortest distance (>= numeric_limits<long long>::max() / 2 means unreachable)
d[i][i] < 0             // i lies on a negative cycle
```

| | Time | Memory |
|---|---|---|
| `floyd_warshall` | O(V³) | O(V²) |

> **Gotcha.** INF is `max/2` so that `INF + INF` doesn't overflow; the loop also skips INF entries. Keep the loop order **k outermost**.

## Part 2 — How it works inside

**DP over allowed stopovers.** Let `d_k[i][j]` = shortest path from i to j that only uses vertices `0..k−1` as intermediate stops. Allowing one more vertex k, the best path either doesn't use k (`d_k[i][j]`) or goes i → k → j (`d_k[i][k] + d_k[k][j]`). So

`d[i][j] = min(d[i][j], d[i][k] + d[k][j])` for k = 0, 1, …, n−1.

It's safe to update the matrix in place because row k and column k don't change during iteration k. That's why k must be the outer loop — with k inside, you'd use paths that aren't computed yet.

**Reverse use.** Problems that *remove* vertices one by one: reverse time, *add* vertices in reverse order, and after adding vertex k answer using only the added ones — exactly the loop above (CF 295B).

## Practice problems

- [CF 295B — Greg and Graph](https://codeforces.com/problemset/problem/295/B) — add vertices in reverse order.
- [CF 1204C — Anna, Svyatoslav and Maps](https://codeforces.com/problemset/problem/1204/C) — shortest path lengths between all pairs.
- [CF 33B — String Problem](https://codeforces.com/problemset/problem/33/B) — 26-letter graph, all-pairs costs.
