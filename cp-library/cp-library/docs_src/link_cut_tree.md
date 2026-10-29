---
title: Link-Cut Tree
level: LGM
summary: A forest that supports adding and removing edges online, with path aggregates — all in O(log n) amortised.
---
## Part 1 — Using it (black box)

**In one line:** a forest whose edges you can **add and remove online**, while asking connectivity and path questions — each in O(log n) amortised.

### When to use it

Every other tree tool here assumes the tree is fixed. A link-cut tree handles a forest that keeps changing:

- `link(u, v)` adds an edge, `cut(u, v)` removes one, and between changes you ask "are u and v connected?" or "what is the sum/max of values on the path u–v?";
- dynamic MST-like maintenance: add an edge; if it closes a cycle, find the maximum edge on the cycle's path and cut it;
- path updates/queries on a tree whose root changes (`make_root`).

**Signals in the statement:** "add an edge", "remove an edge", "the graph is always a forest", online queries that depend on previous answers, n, q ≤ 10⁵–2·10⁵.

**Use something else when:** the tree never changes → HLD or LCA (simpler and faster); you only add edges → DSU; offline add+remove on general graphs → DSU with rollback.

### Interface

Vertices `0..n−1`. Values sit on vertices; combine them with an associative `op` (identity `e`). For **edge weights**, create an extra vertex for every edge, give it the weight, and link `u – edge_vertex – v`.

| Call | What it does / returns | Time |
|---|---|---|
| `LinkCutTree lct(n, e, op)` | n isolated vertices with value `e` | O(n) |
| `lct.set(v, x)` / `lct.get(v)` | change / read the value of v | O(log n)* |
| `lct.link(u, v)` | add edge u–v; returns `false` (and does nothing) if already connected | O(log n)* |
| `lct.cut(u, v)` | remove edge u–v; returns `false` if that edge doesn't exist | O(log n)* |
| `lct.connected(u, v)` | same tree? | O(log n)* |
| `lct.path_query(u, v)` | op of the values on the path from u to v, in that order (u and v must be connected) | O(log n)* |
| `lct.make_root(r)` | re-root r's tree at r | O(log n)* |
| `lct.lca(u, v)` | LCA w.r.t. the **current** root — call `make_root(r)` right before | O(log n)* |
| `lct.find_root(v)` | the current root of v's tree | O(log n)* |

\* amortised.

### How to use it, step by step

1. Create it with your value type and `op` (sum: `0LL` and `a + b`; max: `LLONG_MIN` and `max`).
2. Set initial values with `set`.
3. Process operations online. Check `connected` before `path_query`.
4. If you need LCA with a fixed root, call `make_root(root)` before **each** `lca` call (other operations may re-root internally).

### Worked example

*Problem:* n vertices with values. Commands: `link u v`, `cut u v`, `conn u v` (print yes/no), `sum u v` (sum of values on the path, or −1 if not connected).

```example
// paste: link_cut_tree
int main() {
    int n, q;
    cin >> n >> q;
    LinkCutTree lct(n, 0LL, [](long long a, long long b) { return a + b; });
    for (int v = 0; v < n; v++) { long long x; cin >> x; lct.set(v, x); }
    while (q--) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        u--, v--;
        if (op == "link") lct.link(u, v);
        else if (op == "cut") lct.cut(u, v);
        else if (op == "conn") cout << (lct.connected(u, v) ? "yes" : "no") << '\n';
        else cout << (lct.connected(u, v) ? lct.path_query(u, v) : -1) << '\n';
    }
}
```

```input
4 7
1 10 100 1000
link 1 2
link 2 3
sum 1 3
conn 1 4
link 3 4
cut 2 3
sum 1 4
```

```output
111
no
-1
```

### Gotchas

- `path_query` on disconnected vertices returns garbage — check `connected` first.
- Values are on vertices; use the "edge vertex" trick for edge weights (2n − 1 vertices in total).
- Amortised bounds: a single operation can be slow, but any sequence of q operations is O(q log n).

## Part 2 — How it works inside

**Preferred paths.** Cut the represented tree into vertical paths ("preferred paths"). Each path is stored in a **splay tree** ordered by depth (in-order = top to bottom). Splay trees of different paths are connected by *path-parent* pointers: the root of a path's splay tree points to the parent (in the real tree) of the path's top vertex, without that parent having it as a child. That one-directional pointer is what `is_root` detects.

**access(v)** — the core operation — makes the root-to-v path a single preferred path: splay v; cut off its deeper part (right child); then walk up path-parent pointers, at each step splaying the parent and attaching the current tree as its right child. Afterwards v is the root of a splay tree containing exactly the root-to-v path.

**make_root(v)** = access(v), then *reverse* that splay tree (lazy flag): reversing the order of the root-to-v path flips which end is the top, so v becomes the root of the whole tree.

**Everything else from access + make_root:**

- `path_query(u, v)`: make u the root, access v — the splay tree now holds exactly the path u…v; read its aggregate.
- `link(u, v)`: make u the root of its tree and set its parent pointer to v.
- `cut(u, v)`: make u the root, access v; the edge exists iff u is v's left child with no right child — detach it.
- `lca(u, v)`: access u; then during access(v) the last vertex where we jump onto the root's path is the LCA.

**Aggregates with reversal.** Each node stores `agg` (top→bottom) and `ragg` (bottom→top). A reversal swaps them, so even non-commutative ops stay correct.

**Complexity.** Splay trees give O(log n) amortised per splay, and a heavy-light style argument bounds the number of preferred-path changes per access by O(log n) amortised — together O(log n) amortised overall.

## Practice problems

- [CF 1137F — Matches Are Not a Child's Play](https://codeforces.com/problemset/problem/1137/F) — access-based colouring argument.
- [CF 603E — Pastoral Oddities](https://codeforces.com/problemset/problem/603/E) — maintain a spanning forest online (one of several approaches).
- [CF 117E — Tree or not Tree](https://codeforces.com/problemset/problem/117/E) — path flips on a cycle-plus-trees graph (HLD/LCT style path updates).
