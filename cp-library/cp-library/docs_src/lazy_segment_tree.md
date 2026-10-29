---
title: Lazy segment tree (range update, range query)
level: Expert
summary: Apply an update to a whole range and query a range, both in O(log n), by postponing work.
---
## Part 1 — Using it (black box)

**When to use.** Both updates and queries are on ranges: "add v to [l, r)", "set [l, r) to v", "flip bits in [l, r)", then ask sum/min/max over ranges.

You describe the problem with 4 functions and 2 identities:

| Piece | Meaning | Range add + range sum example |
|---|---|---|
| `S` | info about a segment | `struct S { long long sum; int len; };` |
| `op(a, b)` | combine neighbours | `{a.sum + b.sum, a.len + b.len}` |
| `e` | identity of op | `{0, 0}` |
| `F` | a pending update | `long long add` |
| `mapping(f, x)` | apply f to a segment | `{x.sum + f * x.len, x.len}` |
| `compose(f, g)` | "g then f" as one update | `f + g` |
| `id` | do-nothing update | `0` |

```cpp
struct S { long long sum; int len; };
vector<S> init(n, S{0, 1});                         // every leaf has length 1
LazySegTree seg(init, S{0, 0},
    [](S a, S b) { return S{a.sum + b.sum, a.len + b.len}; },
    0LL,
    [](long long f, S x) { return S{x.sum + f * x.len, x.len}; },
    [](long long f, long long g) { return f + g; });

seg.apply(l, r, 5);        // add 5 to a[l..r)
seg.query(l, r).sum;       // sum of a[l..r)
seg.set(p, S{7, 1});  seg.get(p);  seg.all();
seg.max_right(l, pred);  seg.min_left(r, pred);   // same as SegTree
```

**Range assign + range min:** `F = optional value` (use e.g. `LLONG_MIN` as "none"), `mapping(f, x) = f == NONE ? x : f`, `compose(f, g) = f == NONE ? g : f`.

| Operation | Time |
|---|---|
| build | O(n) |
| `apply`, `query`, `set`, `get`, `max_right`, `min_left` | O(log n) |

> **Gotchas.** If an update depends on segment length (adding to a sum), store the length inside `S`. Check `compose` order: `compose(f, g)` means g was applied *first*. Wrong order is the #1 lazy-segtree bug for non-commuting updates (e.g. "assign" then "add").

## Part 2 — How it works inside

**The problem with plain segment trees.** "Add 5 to [0, n)" would touch every leaf: O(n).

**Lazy idea.** Like a manager who receives "give everyone in the department a raise" — they update the department's total immediately but only tell the individual teams when someone actually asks about a team. Concretely: a range is covered by O(log n) nodes; for each of them we update its stored value with `mapping(f, node)` and leave a note `lazy[node] = compose(f, lazy[node])` meaning "my children still owe this update".

**push.** Whenever we are about to look inside a node (go to its children), we first `push` it: apply its note to both children (updating their values and their notes) and clear the note. So information flows down only when needed.

**pull.** After changing children, recompute the parent: `tree[k] = op(tree[2k], tree[2k+1])`.

**Iterative version.** Before touching the boundary leaves of `[l, r)`, push all their ancestors top-down (the `push(l >> i)` loop). Then do the same bottom-up walk as a normal segment tree, applying `f` to fully covered nodes. Finally pull the boundary ancestors back up. Only O(log n) nodes are touched.

**Why `S` needs to be a monoid and `F` must distribute.** The trick only works if applying an update to a combined segment equals combining the updated parts: `mapping(f, op(a, b)) = op(mapping(f, a), mapping(f, b))`. That is true for "add" with sums (if lengths are stored), "assign", "flip", "multiply"…, and is the condition to check when designing your own.

## Practice problems

- [CF 52C — Circular RMQ](https://codeforces.com/problemset/problem/52/C) — range add, range min.
- [CF 242E — XOR on Segment](https://codeforces.com/problemset/problem/242/E) — per-bit counts with range xor.
- [CF 1114F — Please, another Queries on Array?](https://codeforces.com/problemset/problem/1114/F) — range multiply, product + set of primes as a bitmask.
