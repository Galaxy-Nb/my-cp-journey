---
title: Lowest Common Ancestor (binary lifting)
level: Specialist
summary: Deepest shared ancestor of two vertices, distances in a tree, k-th ancestor — O(log n) each.
---
## Part 1 — Using it (black box)

**When to use.** Any question about the path between two tree vertices: distance, "is w on the path u–v?", k-th vertex on a path, sums along paths (with prefix sums from the root).

```cpp
LCA lc(adj, root);
lc.lca(u, v);              // lowest common ancestor
lc.dist(u, v);             // number of edges between u and v
lc.kth_ancestor(v, k);     // go k steps up (-1 if above the root)
lc.kth_on_path(u, v, k);   // vertex at distance k from u along u -> v (-1 if k > dist)
lc.depth[v];  lc.parent(v);
// weighted distance:  rootdist[u] + rootdist[v] - 2 * rootdist[lc.lca(u, v)]
// "w lies on path u-v"  <=>  dist(u, w) + dist(w, v) == dist(u, v)
```

| Operation | Time | Memory |
|---|---|---|
| build | O(n log n) | n log n ints |
| `lca`, `dist`, `kth_ancestor`, `kth_on_path` | O(log n) | |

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
