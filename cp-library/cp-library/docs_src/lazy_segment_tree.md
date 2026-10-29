---
title: Lazy segment tree (range update, range query)
level: Expert
summary: Apply an update to a whole range and query a range, both in O(log n), by postponing work.
---
## Part 1 — Using it (black box)

**In one line:** a segment tree where **updates also cover whole ranges** ("add 5 to a[l..r)", "set a[l..r) to 0") and queries are still O(log n).

### When to use it

Both operations are range operations:

- range add + range sum / min / max;
- range assign (set every element to x) + range sum / min;
- range flip of bits + count of ones;
- range multiply-and-add (`a[i] = a[i]·b + c`) + range sum mod p;
- range chmin/chmax-like tricks with extra info.

**Signals in the statement:** "add x to all elements from l to r", "paint the segment [l, r] with colour c", "flip all bits in [l, r]", together with questions about ranges; n, q ≤ 2·10⁵.

**Use something else when:** updates are single elements → plain segment tree; range add + point query or range add + range sum only → `RangeFenwick` (shorter); the array changes shape (insert/delete) → treap.

### Interface

You describe the problem with **two types and five pieces**:

| Piece | Meaning | Rule it must obey |
|---|---|---|
| `S` | information about a segment (e.g. `{sum, length}`) | |
| `op(S a, S b) -> S` | combine two neighbouring segments | associative |
| `e` | the empty segment | `op(e, x) == x` |
| `F` | a pending update (e.g. "add 5") | |
| `mapping(F f, S x) -> S` | what segment x looks like after update f | must work on a *whole* segment at once |
| `compose(F f, F g) -> F` | one update equal to "**first g, then f**" | |
| `id` | the update that changes nothing | `mapping(id, x) == x` |

Recipes for the common cases:

| Problem | `S` | `op` | `e` | `F` | `mapping(f, x)` | `compose(f, g)` | `id` |
|---|---|---|---|---|---|---|---|
| add, sum | `{sum, len}` | add both | `{0, 0}` | `ll` | `{x.sum + f·x.len, x.len}` | `f + g` | `0` |
| add, min | `ll` | `min` | `LLONG_MAX` | `ll` | `x == e ? x : x + f` | `f + g` | `0` |
| assign, sum | `{sum, len}` | add both | `{0, 0}` | `ll` (`NONE` = "no assign") | `f == NONE ? x : {f·x.len, x.len}` | `f == NONE ? g : f` | `NONE` |
| flip, count ones | `{ones, len}` | add both | `{0, 0}` | `bool` | `f ? {len − ones, len} : x` | `f != g` | `false` |

| Call | What it does / returns | Time |
|---|---|---|
| `LazySegTree seg(vec, e, op, id, mapping, compose)` | build from `vector<S>` (each leaf usually `{value, 1}`) | O(n) |
| `LazySegTree seg(n, e, op, id, mapping, compose)` | n copies of `e` | O(n) |
| `seg.apply(l, r, f)` | apply update f to every element of `[l, r)` | O(log n) |
| `seg.apply(i, f)` | apply f to one element | O(log n) |
| `seg.query(l, r)` | `op` over `[l, r)` | O(log n) |
| `seg.set(i, x)`, `seg.get(i)`, `seg.all()` | point set / point read / whole array | O(log n) |
| `seg.max_right(l, pred)`, `seg.min_left(r, pred)` | binary search, same as `SegTree` | O(log n) |

### How to use it, step by step

1. Write down what a query needs to know about a segment → that's `S`. If the update's effect depends on the number of elements (adding to a sum), **put the length in S**.
2. Write down what an update is → `F`.
3. Write `mapping`: "if I apply f to a whole segment whose info is x, what is the new info?"
4. Write `compose(f, g)`: "g happened first, then f — what single update is that?"
5. Choose `e` and `id`, build from leaves `{value, 1}`, and use `apply` / `query`.

### Worked example

*Problem:* array of n numbers; `1 l r v`: add v to a[l..r]; `2 l r`: print sum and minimum of a[l..r] (1-indexed). One tree does both, because S stores sum, min and length.

```example
// paste: lazy_segment_tree
struct S { long long sum, mn; int len; };
int main() {
    int n, q;
    cin >> n >> q;
    vector<S> leaves(n);
    for (auto& s : leaves) { long long x; cin >> x; s = {x, x, 1}; }
    LazySegTree seg(leaves,
        S{0, LLONG_MAX, 0},                                                   // e
        [](S a, S b) { return S{a.sum + b.sum, min(a.mn, b.mn), a.len + b.len}; },  // op
        0LL,                                                                  // id: add 0
        [](long long f, S x) { return x.len == 0 ? x : S{x.sum + f * x.len, x.mn + f, x.len}; },
        [](long long f, long long g) { return f + g; });                      // compose
    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;
        if (type == 1) {
            long long v;
            cin >> v;
            seg.apply(l - 1, r, v);
        } else {
            S res = seg.query(l - 1, r);
            cout << res.sum << ' ' << res.mn << '\n';
        }
    }
}
```

```input
5 4
1 2 3 4 5
2 1 5
1 2 4 10
2 1 3
2 3 5
```

```output
15 1
26 1
32 5
```

### Gotchas

- `compose(f, g)` means g **first**, then f. For commuting updates (add + add) the order doesn't matter; for assign + add it is the #1 source of bugs.
- `mapping` must not depend on individual elements — only on the segment summary. If it would (e.g. "set each a[i] = a[i] mod x"), lazy propagation doesn't apply directly.
- Keep `S` small; it is copied a lot.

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
