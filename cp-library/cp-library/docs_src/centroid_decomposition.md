---
title: Centroid decomposition
level: Master
summary: Recursively split a tree at its centre; every path passes through exactly one "centroid ancestor" — counting paths and nearest-marked-vertex queries in O(n log n).
---
## Part 1 — Using it (black box)

**In one line:** breaks a tree into a hierarchy of "centres" of depth O(log n), so that every path in the tree passes through exactly one centre — the key to counting paths and to "nearest marked vertex" queries.

### When to use it

Two families of problems:

1. **Questions about all paths** of the tree: "how many pairs of vertices are at distance exactly k (or ≤ k)?", "is there a path of length k with total weight w?", "the longest path with some property". Brute force is O(n²) pairs; centroid decomposition makes it O(n log n) or O(n log² n).
2. **Online distance queries with updates**: "mark vertex v", "distance from v to the nearest marked vertex". Each vertex has only O(log n) centroid ancestors, and the shortest path to any vertex passes through one of them.

**Signals in the statement:** "number of pairs (u, v) with dist(u, v) = k", "nearest red/marked vertex", "paths of length k", tree with n ≤ 2·10⁵.

**Use something else when:** paths have one fixed endpoint (the root) → simple DFS; path sums with updates → HLD; subtree aggregates → DSU on tree / Euler tour.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `CentroidDecomposition cd(adj)` | builds everything (the tree must be connected) | O(n log n) time & memory |
| `cd.root` | root of the centroid tree | |
| `cd.cpar[v]` | parent of v in the **centroid tree** (−1 for the root) | O(1) |
| `cd.level[v]` | depth in the centroid tree (≤ log₂ n) | O(1) |
| `cd.anc[v]` | `vector<int>`: the centroid ancestors of v, from the top centroid down to v itself | |
| `cd.dist[v]` | `vector<int>`: tree distance from v to each `anc[v][i]` | |
| `cd.decompose(process)` | calls `process(c, blocked)` for every centroid c, top-down; `blocked[x]` is true for c and every earlier centroid, so a DFS from c that skips blocked vertices sees exactly c's current piece | O(n log n) + your work |

### How to use it, step by step

**Pattern A — nearest marked vertex:** keep `best[c]` = distance from centroid c to the nearest marked vertex in its piece.

- mark v: for each i, `best[anc[v][i]] = min(best[...], dist[v][i])`;
- query v: answer = min over i of `best[anc[v][i]] + dist[v][i]`.

**Pattern B — count paths (divide & conquer):** in `decompose`, for centroid c, DFS into each neighbouring subtree (skipping blocked vertices) collecting depths; combine counts from different subtrees (paths through c); also count paths that end at c.

### Worked example

*Problem (pattern A):* initially only vertex 1 is red. Queries: `1 v` paints v red; `2 v` prints the distance from v to the nearest red vertex.

```example
// paste: centroid_decomposition
int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    CentroidDecomposition cd(adj);
    const int INF = 1e9;
    vector<int> best(n, INF);
    auto paint = [&](int v) {
        for (size_t i = 0; i < cd.anc[v].size(); i++)
            best[cd.anc[v][i]] = min(best[cd.anc[v][i]], cd.dist[v][i]);
    };
    auto ask = [&](int v) {
        int res = INF;
        for (size_t i = 0; i < cd.anc[v].size(); i++)
            res = min(res, best[cd.anc[v][i]] + cd.dist[v][i]);
        return res;
    };
    paint(0);
    while (q--) {
        int type, v;
        cin >> type >> v;
        v--;
        if (type == 1) paint(v);
        else cout << ask(v) << '\n';
    }
}
```

```input
5 4
1 2
2 3
2 4
4 5
2 1
2 5
1 2
2 5
```

```output
0
3
2
```

### Gotchas

- Memory n·log n for `anc`/`dist` — about 18 entries per vertex for 2·10⁵; fine.
- `INF + dist` must not overflow — keep INF around 10⁹ with `int`.
- In pattern B, don't count a pair twice: combine each subtree only with the subtrees processed *before* it (or subtract same-subtree pairs).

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
