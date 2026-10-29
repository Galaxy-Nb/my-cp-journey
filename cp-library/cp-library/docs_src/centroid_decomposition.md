---
title: Centroid decomposition
level: Master
summary: Recursively split a tree at its centre; every path passes through exactly one "centroid ancestor" — counting paths and nearest-marked-vertex queries in O(n log n).
---
## Part 1 — Using it (black box)

**When to use.**
1. **Count/optimise over all paths** ("how many pairs at distance exactly k", "path with sum k using fewest edges").
2. **Online nearest queries**: "paint v red", "distance from v to the nearest red vertex".

```cpp
CentroidDecomposition cd(adj);
cd.root;  cd.cpar[v];  cd.level[v];          // the centroid tree (depth <= log2 n)
cd.anc[v][i], cd.dist[v][i];                 // centroid ancestors of v (top first) and tree distances

// nearest red vertex (CF 342E):
vector<int> best(n, INF);
auto paint = [&](int v) { for (size_t i = 0; i < cd.anc[v].size(); i++)
                             best[cd.anc[v][i]] = min(best[cd.anc[v][i]], cd.dist[v][i]); };
auto ask = [&](int v) { int r = INF; for (size_t i = 0; i < cd.anc[v].size(); i++)
                             r = min(r, best[cd.anc[v][i]] + cd.dist[v][i]); return r; };

// divide & conquer over paths:
cd.decompose([&](int c, const vector<bool>& blocked) {
    // explore c's component with a DFS from c that never enters blocked vertices,
    // count paths passing through c
});
```

| Operation | Time / memory |
|---|---|
| build (with `anc`/`dist`) | O(n log n) time and memory |
| per query in the "nearest" pattern | O(log n) |
| `decompose` total | O(n log n) if your per-component work is linear |

## Part 2 — How it works inside

**Centroid.** A vertex whose removal leaves pieces of size ≤ n/2. Every tree has one. Find it by computing subtree sizes and checking, for each vertex, its biggest piece (its largest child subtree, or everything above it, `total − size[v]`).

**Decomposition.** Pick the centroid c, *remove* it, and recurse into each remaining piece. Each piece is at most half the size, so recursion depth ≤ log₂ n. The centroids form a new tree — the **centroid tree** — where c is the parent of the centroids of its pieces.

**Why paths are easy.** Take any path u–v in the original tree. Look at the first centroid (highest in the centroid tree) that lies on it: before it was removed, u and v were in the same piece; after, they're split. So **every path passes through exactly one centroid**, namely the LCA of u and v in the centroid tree, and `dist(u, v) = dist(u, c) + dist(c, v)`. To count all paths we only count, at each centroid, the paths going through it — and each vertex takes part in only log n such counts.

**The anc/dist lists.** While processing centroid c, a BFS over its piece records `dist(v, c)` for every v in the piece. Each vertex is in ≤ log n pieces, giving n log n entries. They make "nearest marked" queries a loop over log n ancestors.

**Iterative implementation.** Both finding centroids and recording distances use BFS orders instead of recursion, so a path of 2·10⁵ vertices is no problem.

## Practice problems

- [CF 342E — Xenia and Tree](https://codeforces.com/problemset/problem/342/E) — paint red / nearest red (pattern above).
- [CF 161D — Distance in Tree](https://codeforces.com/problemset/problem/161/D) — count pairs at distance exactly k.
- [CF 321C — Ciel the Commander](https://codeforces.com/problemset/problem/321/C) — the answer *is* the centroid-tree level.
