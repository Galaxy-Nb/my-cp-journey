---
title: Euler tour (tree flattening)
level: Specialist
summary: Number the vertices in DFS order so that every subtree becomes one contiguous range of an array.
---
## Part 1 — Using it (black box)

**When to use.** Subtree questions: "add x to every vertex in v's subtree", "sum / max / distinct colours in v's subtree", "is u an ancestor of v?". After flattening, a subtree is a range `[tin[v], tout[v])`, so any array structure (Fenwick, segment tree, lazy segment tree, Mo) works on trees.

```cpp
EulerTour et(adj, root);            // adj: vector<vector<int>>, undirected tree
et.tin[v];  et.tout[v];             // subtree of v = positions [tin[v], tout[v])
et.order[i];                        // vertex at position i
et.parent[v];  et.depth[v];  et.subtree_size(v);
et.is_ancestor(u, v);               // u is an ancestor of v (or u == v), O(1)

// subtree sum with point updates:
Fenwick<long long> fw(n);
for (int v = 0; v < n; v++) fw.add(et.tin[v], val[v]);
fw.sum(et.tin[v], et.tout[v]);
```

| Operation | Time |
|---|---|
| build | O(n), iterative (no stack overflow on a 10⁶ chain) |
| `is_ancestor`, `subtree_size` | O(1) |

## Part 2 — How it works inside

**DFS order.** Walk the tree depth-first and write each vertex down the first time you arrive (`tin`). A DFS enters v, then visits *all* of v's descendants, and only then leaves v. So v's descendants are written down **right after v, consecutively**, before anything else. `tout[v]` = the position just after the last descendant.

```
        0
      /   \
     1     4
    / \
   2   3
order = 0 1 2 3 4
tin   : 0:0 1:1 2:2 3:3 4:4      tout: 0:5 1:4 2:3 3:4 4:5
subtree(1) = [1, 4) = {1, 2, 3}
```

**Ancestor test.** u is an ancestor of v exactly when v's interval sits inside u's interval: `tin[u] ≤ tin[v]` and `tout[v] ≤ tout[u]` (intervals of a DFS are nested or disjoint, never crossing).

**Iterative DFS.** Instead of recursion, keep an explicit stack and, for each vertex, an index of the next neighbour to try. This mimics recursion exactly but uses heap memory, so very deep trees (chains of 10⁶) don't crash.

## Practice problems

- [CF 620E — New Year Tree](https://codeforces.com/problemset/problem/620/E) — subtree assign colour, count colours (bitmask lazy segtree).
- [CF 383C — Propagating tree](https://codeforces.com/problemset/problem/383/C) — subtree updates with alternating sign by depth.
- [CF 343D — Water Tree](https://codeforces.com/problemset/problem/343/D) — fill subtree / empty path.
