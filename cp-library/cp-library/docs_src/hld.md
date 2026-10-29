---
title: Heavy-Light Decomposition
level: Candidate Master
summary: Turn any tree path into O(log n) array ranges, so path updates/queries run on a segment tree in O(log² n).
---
## Part 1 — Using it (black box)

**When to use.** Updates **and** queries on tree paths: "add x to every vertex on path u–v", "max edge on path u–v with edge weight changes". (Subtree queries also work: subtrees are ranges too.)

```cpp
HLD hld(adj, root);
// put value of vertex v at position hld.pos[v] of your structure:
SegTree seg(n, 0LL, [](long long a, long long b) { return max(a, b); });
for (int v = 0; v < n; v++) seg.set(hld.pos[v], val[v]);

long long best = LLONG_MIN;      // path max (vertex values)
hld.path(u, v, false, [&](int l, int r) { best = max(best, seg.query(l, r)); });

auto [l, r] = hld.subtree(v);    // subtree of v = positions [l, r)
hld.lca(u, v);  hld.dist(u, v);
```

**Edge values:** store the weight of edge (parent[v], v) at `pos[v]` and call `path(u, v, true, f)` — it skips the LCA's slot.

| Operation | Time |
|---|---|
| build | O(n) |
| `path` | O(log n) ranges → O(log² n) with a segment tree |
| `lca` | O(log n) |

> **Gotcha.** Ranges are reported in no particular order, so your operation should be commutative (sum, min, max, xor, gcd). For non-commutative ones (e.g. composing functions along the path) you must handle the up-part and down-part separately.

## Part 2 — How it works inside

**Heavy child.** For each vertex, its *heavy* child is the child with the biggest subtree. The edge to it is *heavy*; all other edges are *light*.

**Key fact.** Going down a light edge from v to c means size(c) ≤ size(v)/2 (otherwise c would be the heavy child). Sizes halve at every light edge, so **any path from the root crosses at most log₂ n light edges**. The heavy edges form vertical *chains*; a path is therefore a few chain pieces glued by light edges.

**Numbering.** Assign positions so every chain is contiguous: start at a chain's head, number the whole heavy path downwards, and only then number the chains hanging off it. (Doing this with a stack also keeps every subtree contiguous, which is why `subtree(v)` works.)

**Answering path(u, v).** While u and v are on different chains, take the one whose chain head is deeper, report the range `[pos[head], pos[x]]`, and jump to the head's parent. Once they share a chain, report the range between them. Each jump crosses a light edge, so there are O(log n) ranges. The final shallower vertex is the LCA, which is how `lca` works too.

## Practice problems

- [CF 165D — Beard Graph](https://codeforces.com/problemset/problem/165/D) — edge colour toggles + path queries.
- [CF 343D — Water Tree](https://codeforces.com/problemset/problem/343/D) — subtree fill, path empty (lazy segtree on HLD order).
- [CF 593D — Happy Tree Party](https://codeforces.com/problemset/problem/593/D) — path products with edge updates.
