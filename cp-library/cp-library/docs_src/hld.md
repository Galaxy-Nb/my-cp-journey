---
title: Heavy-Light Decomposition
level: Candidate Master
summary: Turn any tree path into O(log n) array ranges, so path updates/queries run on a segment tree in O(log² n).
---
## Part 1 — Using it (black box)

**In one line:** cuts any tree path into at most O(log n) contiguous array ranges, so path updates and path queries can be done with an ordinary segment tree.

### When to use it

LCA handles questions on paths when nothing changes. Heavy-Light Decomposition is for when values on the tree **change** and you ask about **paths**:

- "set the value of vertex v" + "maximum value on the path u–v";
- "add x to every vertex on the path u–v" + "sum on the path" (with a lazy segment tree);
- edge weights that change + "maximum edge on the path";
- subtree queries at the same time (subtrees are contiguous in HLD order too).

**Signals in the statement:** "path between u and v" together with updates; n, q ≤ 10⁵–2·10⁵; time O(q log² n) is acceptable.

**Use something else when:** only subtree queries → Euler tour (simpler); static values → LCA + prefix sums; the tree's edges change → link-cut tree.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `HLD hld(adj, root)` | decompose the tree (root default 0); iterative | O(n) |
| `hld.pos[v]` | index of vertex v in the base array (0..n−1) | O(1) |
| `hld.path(u, v, edge_values, f)` | calls `f(l, r)` for each half-open range `[l, r)` of positions that together form the path u–v | O(log n) calls |
| `hld.subtree(v)` | `pair{l, r}`: positions of v's subtree = `[l, r)` | O(1) |
| `hld.lca(u, v)`, `hld.dist(u, v)` | lowest common ancestor / number of edges | O(log n) |
| `hld.parent[v]`, `hld.depth[v]`, `hld.size[v]`, `hld.head[v]` | raw decomposition data | O(1) |

**Vertex values** (`edge_values = false`): store the value of v at `pos[v]`.
**Edge values** (`edge_values = true`): store the weight of edge (parent[v], v) at `pos[v]` — the deeper endpoint "owns" the edge; the LCA's slot is skipped automatically.

### How to use it, step by step

1. Build `HLD hld(adj, root)`.
2. Build your segment tree (or lazy segment tree / Fenwick) over positions: `base[hld.pos[v]] = value[v]`.
3. Point update of vertex v → update index `pos[v]`.
4. Path query: start an accumulator with the identity, and in `f(l, r)` combine it with `seg.query(l, r)`.
5. Path update: in `f(l, r)` call `seg.apply(l, r, x)`.

### Worked example

*Problem:* a tree with values on vertices. `1 v x` sets the value of v to x; `2 u v` prints the maximum and the sum of the values on the path u–v.

```example
// paste: segment_tree, hld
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
    HLD hld(adj, 0);
    vector<long long> base(n);
    for (int v = 0; v < n; v++) base[hld.pos[v]] = val[v];
    SegTree mx(base, LLONG_MIN, [](long long a, long long b) { return max(a, b); });
    SegTree sm(base, 0LL, [](long long a, long long b) { return a + b; });
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int v; long long x;
            cin >> v >> x;
            v--;
            mx.set(hld.pos[v], x), sm.set(hld.pos[v], x);
        } else {
            int u, v;
            cin >> u >> v;
            u--, v--;
            long long best = LLONG_MIN, total = 0;
            hld.path(u, v, false, [&](int l, int r) {
                best = max(best, mx.query(l, r));
                total += sm.query(l, r);
            });
            cout << best << ' ' << total << '\n';
        }
    }
}
```

```input
5 4
5 3 8 1 7
1 2
1 3
2 4
2 5
2 4 3
1 1 -10
2 4 3
2 4 5
```

```output
8 17
8 2
7 11
```

### Gotchas

- Path ranges come in arbitrary order — fine for commutative operations (max, sum, xor). For order-dependent ones you must collect the up-part and the down-part separately.
- With edge values, the root's slot `pos[root]` is unused (it has no parent edge); put the identity there.
- Total cost per path query is O(log² n) with a segment tree — fast enough for 2·10⁵ queries.

## Part 2 — How it works inside

**Heavy child.** For each vertex, its *heavy* child is the child with the biggest subtree. The edge to it is *heavy*; all other edges are *light*.

**Key fact.** Going down a light edge from v to c means size(c) ≤ size(v)/2 (otherwise c would be the heavy child). Sizes halve at every light edge, so **any path from the root crosses at most log₂ n light edges**. The heavy edges form vertical *chains*; a path is therefore a few chain pieces glued by light edges.

**Numbering.** Assign positions so every chain is contiguous: start at a chain's head, number the whole heavy path downwards, and only then number the chains hanging off it. (Doing this with a stack also keeps every subtree contiguous, which is why `subtree(v)` works.)

**Answering path(u, v).** While u and v are on different chains, take the one whose chain head is deeper, report the range `[pos[head], pos[x]]`, and jump to the head's parent. Once they share a chain, report the range between them. Each jump crosses a light edge, so there are O(log n) ranges. The final shallower vertex is the LCA, which is how `lca` works too.

## Practice problems

- [CF 165D — Beard Graph](https://codeforces.com/problemset/problem/165/D) — edge colour toggles + path queries.
- [CF 343D — Water Tree](https://codeforces.com/problemset/problem/343/D) — subtree fill, path empty (lazy segtree on HLD order).
- [CF 593D — Happy Tree Party](https://codeforces.com/problemset/problem/593/D) — path products with edge updates.
