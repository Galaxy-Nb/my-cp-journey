---
title: Persistent segment tree
level: Candidate Master
summary: Keep every past version of a segment tree for O(log n) extra memory per update. Classic use: k-th smallest in a range.
---
## Part 1 — Using it (black box)

**In one line:** a segment tree where every update creates a **new version** while all old versions stay available, for only O(log n) extra memory per update.

### When to use it

Two big uses:

1. **Time travel** — "undo to version k", "answer the query as of the array after the j-th update", branching histories.
2. **Prefix versions as a 2D structure** — build version i from version i−1 by inserting element i. Then "version r minus version l" describes exactly the elements of a[l..r). This answers, online:
   - the **k-th smallest number in a[l..r]**;
   - how many numbers in a[l..r] lie in [x, y];
   - number of distinct values in a[l..r] (with the "last occurrence" trick).

**Signals in the statement:** "k-th smallest on a segment" with online queries (each query depends on the previous answer), "return to an earlier state", "for each prefix…".

**Use something else when:** queries can be processed offline in a smart order → Mo's algorithm or offline sweep with a Fenwick tree (less memory); no history needed → plain segment tree.

### Interface

Positions `0..n−1`. Versions are identified by their **root id** (an `int`).

| Call | What it does / returns | Time / memory |
|---|---|---|
| `PersistentSegTree pst(n, e, op)` | empty structure; `op` associative with identity `e` (types deduced). Optional 4th argument: number of nodes to reserve | O(1) |
| `pst.empty_root()` | the version where every element is `e` (always 0) | O(1) |
| `pst.build(vec)` | a version holding `vec` (size n) | O(n) / 2n nodes |
| `pst.update(root, pos, f)` | **new** version where a[pos] = f(old a[pos]); `root` stays valid | O(log n) / log n + 1 nodes |
| `pst.set(root, pos, x)` | new version with a[pos] = x | O(log n) |
| `pst.query(root, l, r)` | `op` over a[l..r) in that version | O(log n) |
| `pst.get(root, pos)` | a[pos] in that version | O(log n) |
| `pst.kth_smallest(root_l, root_r, k)` | for **count trees** (values are counts, op = +) built as prefix versions: the k-th (0-indexed) smallest position whose count differs between the two versions — i.e. the k-th smallest compressed value in a[l..r) | O(log n) |

### How to use it, step by step

For k-th smallest in a range:

1. Compress the array values to 0..m−1.
2. Create `PersistentSegTree<int, …> cnt(m, 0, plus)` — positions are **values**, contents are **counts**.
3. `roots[0] = empty_root()`; for i = 0..n−1: `roots[i+1] = update(roots[i], comp[i], +1)`.
4. Query a[l..r) (0-indexed, half-open): `kth_smallest(roots[l], roots[r], k)` gives a compressed value; convert back.
5. Reserve memory: about n·(⌈log₂ m⌉ + 1) nodes.

### Worked example

*Problem:* n numbers (up to 10⁹), q queries "l r k": print the k-th smallest (1-indexed k) among a[l..r] (1-indexed).

```example
// paste: coordinate_compression, persistent_segment_tree
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    Compressor<long long> cp(a);
    int m = cp.size();
    PersistentSegTree<int, plus<int>> cnt(m, 0, plus<int>(), n * 20);
    vector<int> roots = {cnt.empty_root()};
    for (int i = 0; i < n; i++)
        roots.push_back(cnt.update(roots.back(), cp.get(a[i]), [](int c) { return c + 1; }));
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        int value_id = cnt.kth_smallest(roots[l - 1], roots[r], k - 1);
        cout << cp[value_id] << '\n';
    }
}
```

```input
6 3
50 10 40 10 30 20
1 6 3
2 4 2
3 6 4
```

```output
20
10
40
```

(Sorted a[1..6] = 10 10 20 30 40 50 → 3rd is 20; a[2..4] = 10 40 10 → 2nd is 10; a[3..6] = 40 10 30 20 → 4th is 40.)

### Gotchas

- Memory is the limit: each update allocates log₂ n + 1 nodes (12 bytes each for `int`). 2·10⁵ updates over 2·10⁵ positions ≈ 3.6 M nodes ≈ 45 MB — fine; but don't put this inside another loop that multiplies it.
- `kth_smallest` returns the **compressed** value; translate it back with `cp[...]`.
- Versions are just integers — store them in a vector, never "modify" one.

## Part 2 — How it works inside

**Path copying.** An update changes only the nodes on one root-to-leaf path (log n of them). Instead of modifying them, we **create copies** of exactly those nodes; each copy points to the old untouched children on the other side. The new root therefore sees the new array, and the old root still sees the old one — the two versions share everything that didn't change. Like saving a new version of a document where only the edited page is reprinted and the other pages are shared.

**Node 0 trick.** Node 0 means "a segment full of identity values" and its children are itself. An empty tree is just root 0, so no initial build is needed.

**k-th smallest in a range.** Build version i = counts of the first i compressed values. Then `roots[r]` minus `roots[l]` (node by node) is the count tree of exactly `a[l..r)`. Walk down both trees together: if the left child has ≥ k+1 elements in this difference, go left; otherwise subtract and go right. This is like a binary search over values, guided by counts, in O(log n).

## Practice problems

- [CF 840D — Destiny](https://codeforces.com/problemset/problem/840/D) — element occurring more than (r−l)/k times via count trees.
- [CF 813E — Army Creation](https://codeforces.com/problemset/problem/813/E) — online counting with versions over prefixes.
- [CF 707D — Persistent Bookcase](https://codeforces.com/problemset/problem/707/D) — revert to an older version.
