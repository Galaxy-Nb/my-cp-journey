---
title: Euler tour (tree flattening)
level: Specialist
summary: Number the vertices in DFS order so that every subtree becomes one contiguous range of an array.
---
## Part 1 — Using it (black box)

**In one line:** relabels the vertices of a tree so that **every subtree is one contiguous block** of positions — turning subtree problems into array problems.

### When to use it

Trees are awkward for data structures; arrays are easy. After an Euler tour, "the subtree of v" is exactly the positions `[tin[v], tout[v])`, so:

- "add x to every vertex in the subtree of v" → range add on an array;
- "sum / max / number of distinct colours in the subtree of v" → range query (Fenwick, segment tree, Mo);
- "is u an ancestor of v?" → compare two intervals, O(1);
- "paint the subtree of v with colour c" → lazy segment tree range assign.

**Signals in the statement:** "subtree" appears in the queries, the tree is rooted (usually at vertex 1), there are updates.

**Use something else when:** the queries are about **paths** between two vertices → LCA (static) or HLD (with updates); you need the answer for *every* subtree without updates → DSU on tree or a simple DFS.

### Interface

The tree is an undirected adjacency list `vector<vector<int>> adj` with vertices 0..n−1.

| Call / field | Meaning | Time |
|---|---|---|
| `EulerTour et(adj, root)` | run the (iterative) DFS from `root` (default 0) | O(n) |
| `et.tin[v]` | position of v in DFS order (0..n−1) | O(1) |
| `et.tout[v]` | one past the last position of v's subtree | O(1) |
| `et.order[i]` | the vertex at position i (inverse of `tin`) | O(1) |
| `et.parent[v]` | parent (−1 for the root) | O(1) |
| `et.depth[v]` | distance from the root | O(1) |
| `et.subtree_size(v)` | `tout[v] − tin[v]` | O(1) |
| `et.is_ancestor(u, v)` | u is an ancestor of v (or u == v) | O(1) |

### How to use it, step by step

1. Read the tree into `adj` (convert 1-indexed input to 0-indexed).
2. Build `EulerTour et(adj, root)`.
3. Create your array structure of size n and put the value of vertex v at index `tin[v]`.
4. Subtree of v → range `[tin[v], tout[v])`.

### Worked example

*Problem:* a tree rooted at 1 with values on vertices. Queries: `1 v x` adds x to the value of vertex v; `2 v` prints the sum of values in v's subtree; `3 u v` prints whether u is an ancestor of v.

```example
// paste: fenwick, euler_tour
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> val(n);
    for (auto& x : val) cin >> x;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    EulerTour et(adj, 0);
    Fenwick<long long> fw(n);
    for (int v = 0; v < n; v++) fw.add(et.tin[v], val[v]);
    while (q--) {
        int type, v;
        cin >> type >> v;
        v--;
        if (type == 1) { long long x; cin >> x; fw.add(et.tin[v], x); }
        else if (type == 2) cout << fw.sum(et.tin[v], et.tout[v]) << '\n';
        else { int u; cin >> u; u--; cout << (et.is_ancestor(v, u) ? "yes" : "no") << '\n'; }
    }
}
```

```input
5 4
1 2 3 4 5
1 2
1 3
2 4
2 5
2 2
1 4 10
2 1
3 2 5
```

```output
11
25
yes
```

### Gotchas

- `tout` is exclusive (one past the end), matching the library's `[l, r)` convention.
- Mixing up `tin[v]` (a position) and `v` (a vertex) is the classic bug — values go to `tin[v]`, and `order[i]` maps back.
- For a forest, build one tour per component or add a virtual root connected to every component.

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
