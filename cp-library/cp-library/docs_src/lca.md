---
title: Lowest Common Ancestor (binary lifting)
level: Specialist
summary: Deepest shared ancestor of two vertices, distances in a tree, k-th ancestor — O(log n) each.
---
## Part 1 — Using it (black box)

**In one line:** finds the lowest common ancestor of two vertices of a rooted tree — and with it distances, k-th ancestors and k-th vertices on a path — in O(log n).

### When to use it

The LCA of u and v is the deepest vertex that is an ancestor of both — the place where the paths from u and v up to the root meet. Every path u → v goes **up** to the LCA and then **down**, which is why LCA is the key to almost every path question on a static tree:

- distance between u and v: `depth[u] + depth[v] − 2·depth[lca]`;
- weighted distance: same formula with root-distances;
- "does w lie on the path u–v?" ⇔ `dist(u, w) + dist(w, v) == dist(u, v)`;
- "the vertex k steps from u towards v" (`kth_on_path`);
- path sums via prefix sums from the root: `S[u] + S[v] − 2·S[lca] + val[lca]`;
- counting how many paths pass through each edge (add +1 at u, +1 at v, −2 at lca, then subtree sums).

**Signals in the statement:** a tree with up to 2·10⁵ vertices and many queries "u v" about the path between them, no changes to the tree's values (or changes handled by Euler tour + LCA).

**Use something else when:** path values change and you query path sums/max → HLD; the tree itself changes (link/cut) → link-cut tree.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `LCA lc(adj, root)` | preprocess a tree given as `vector<vector<int>>` (root default 0) | O(n log n) time & memory |
| `lc.lca(u, v)` | lowest common ancestor | O(log n) |
| `lc.dist(u, v)` | number of edges between u and v | O(log n) |
| `lc.kth_ancestor(v, k)` | the vertex k levels above v; −1 if k > depth[v] | O(log n) |
| `lc.kth_on_path(u, v, k)` | the vertex at distance k from u on the path to v (k = 0 → u); −1 if k > dist | O(log n) |
| `lc.depth[v]` | depth (root has 0) | O(1) |
| `lc.parent(v)` | parent, −1 for the root | O(1) |

### How to use it, step by step

1. Build the adjacency list (0-indexed), choose the root.
2. Construct `LCA lc(adj, root)`.
3. For weighted trees, do one BFS/DFS from the root yourself to compute `rootdist[v]`, then use the formula above.
4. Answer each query with the calls above.

### Worked example

*Problem:* a weighted tree. For each query "u v" print the LCA, the number of edges and the total weight of the path u–v, and the middle vertex of the path (the vertex ⌊dist/2⌋ steps from u).

```example
// paste: lca
int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    vector<vector<pair<int, long long>>> wadj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b; long long w;
        cin >> a >> b >> w;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
        wadj[a].push_back({b, w}), wadj[b].push_back({a, w});
    }
    LCA lc(adj, 0);
    vector<long long> rootdist(n, -1);          // weighted depth, by BFS
    vector<int> bfs = {0};
    rootdist[0] = 0;
    for (size_t i = 0; i < bfs.size(); i++)
        for (auto [to, w] : wadj[bfs[i]])
            if (rootdist[to] == -1) rootdist[to] = rootdist[bfs[i]] + w, bfs.push_back(to);
    while (q--) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        int w = lc.lca(u, v), d = lc.dist(u, v);
        long long weight = rootdist[u] + rootdist[v] - 2 * rootdist[w];
        cout << w + 1 << ' ' << d << ' ' << weight << ' ' << lc.kth_on_path(u, v, d / 2) + 1 << '\n';
    }
}
```

```input
6 2
1 2 3
1 3 4
2 4 5
2 5 1
3 6 2
4 6
5 4
```

```output
1 4 14 1
2 2 6 2
```

(Path 4 → 2 → 1 → 3 → 6 has 4 edges, weight 5 + 3 + 4 + 2 = 14, LCA 1, and the vertex 2 steps from 4 is 1. Path 5 → 2 → 4 has LCA 2 and weight 1 + 5 = 6.)

### Gotchas

- Memory is n·⌈log₂ n⌉ ints (≈ 18 per vertex for 2·10⁵) — fine, but for 10⁶ vertices consider HLD's O(n) LCA.
- The tree must be connected; for a forest, add a dummy root linked to each component.
- Path *sums* need values on vertices or edges — decide which, and remember the LCA's own value is counted once.

## Part 2 — How it works inside

**Jump tables.** `up[k][v]` = the ancestor 2ᵏ steps above v. `up[0]` is the parent; then `up[k][v] = up[k−1][ up[k−1][v] ]` — two jumps of 2ᵏ⁻¹ make one of 2ᵏ. (The root's parent is set to the root itself, so jumping "too high" just stays at the root.)

**k-th ancestor.** Write k in binary: k = 13 = 8 + 4 + 1. Jump 8, then 4, then 1 — one table lookup per set bit, at most log n.

**LCA(a, b).**

1. Lift the deeper vertex until both have the same depth.
2. If they're now equal, that's the answer.
3. Otherwise, for k from large to small: if `up[k][a] ≠ up[k][b]`, jump both. Jumping keeps them *below* the LCA (their ancestors differ), and by trying big jumps first we get as close as possible.
4. Now a and b are children of the LCA: answer `up[0][a]`.

Analogy: two people at the same floor of different staircases of a building climbing to the floor where the staircases merge — try big leaps first, but never leap past the merge point.

**kth_on_path.** The path u → v goes up from u to w = LCA, then down to v. If k ≤ depth[u] − depth[w] it's an ancestor of u; otherwise it is an ancestor of v counted from the other end.

## Practice problems

- [CF 1328E — Tree Queries](https://codeforces.com/problemset/problem/1328/E) — all vertices near one root-to-vertex path (ancestor checks).
- [CF 191C — Fools and Roads](https://codeforces.com/problemset/problem/191/C) — path updates with LCA + subtree sums.
- [CF 609E — Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) — max edge on a path via lifting.
