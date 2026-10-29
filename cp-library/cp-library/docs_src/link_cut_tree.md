---
title: Link-Cut Tree
level: LGM
summary: A forest that supports adding and removing edges online, with path aggregates — all in O(log n) amortised.
---
## Part 1 — Using it (black box)

**When to use.** The tree itself changes *online* (link, cut) and you query paths: dynamic connectivity in forests, path sums/max on changing trees, maintaining an MST with edge insertions, LCA with changing roots.

```cpp
LinkCutTree lct(n, 0LL, [](long long a, long long b) { return a + b; });   // identity 0, op +
lct.set(v, x);  lct.get(v);
lct.link(u, v);          // add edge u-v; false if already connected
lct.cut(u, v);           // remove edge u-v; false if there is no such edge
lct.connected(u, v);
lct.path_query(u, v);    // op of vertex values along u -> v (order respected)
lct.make_root(r);  lct.lca(u, v);   // LCA w.r.t. root r (other operations may change the root!)
```

**Edge weights:** add an extra vertex per edge carrying the weight, and link `u – e – v`.

| Operation | Time |
|---|---|
| all operations | O(log n) amortised |

> **Gotchas.** `link`, `cut` and `path_query` call `make_root` internally, so call `make_root(r)` again right before `lca`. The op may be non-commutative; values are combined in path order u → v.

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
