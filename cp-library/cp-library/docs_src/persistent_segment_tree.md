---
title: Persistent segment tree
level: Candidate Master
summary: Keep every past version of a segment tree for O(log n) extra memory per update. Classic use: k-th smallest in a range.
---
## Part 1 — Using it (black box)

**When to use.** You need to query *old versions* of an array, or "the array built from the first i elements" for every i. Most famous: **k-th smallest value in a[l..r)** online, and counting values in a range among elements of a subarray.

```cpp
PersistentSegTree pst(n, 0, [](int a, int b) { return a + b; });
int v0 = pst.empty_root();                                  // all values = identity
int v1 = pst.update(v0, pos, [](int old) { return old + 1; }); // new version, old one still valid
int v2 = pst.set(v1, pos, 7);
pst.query(v1, l, r);  pst.get(v2, pos);
int root = pst.build(a);                                    // version holding array a

// k-th smallest in a[l..r): compress values to 0..m-1 first
PersistentSegTree cnt(m, 0, [](int a, int b) { return a + b; });
vector<int> roots = {cnt.empty_root()};
for (int x : comp) roots.push_back(cnt.update(roots.back(), x, [](int c) { return c + 1; }));
int kth = cnt.kth_smallest(roots[l], roots[r], k);         // k is 0-indexed, returns compressed value
```

| Operation | Time | Extra memory |
|---|---|---|
| `update`, `set` | O(log n) | O(log n) nodes |
| `query`, `get`, `kth_smallest` | O(log n) | — |
| `build` | O(n) | 2n nodes |

> **Gotcha.** Memory: q updates create ≈ q·(log₂ n + 1) nodes. For 2·10⁵ updates over 2·10⁵ positions that's ~4 million nodes — pass `reserve_nodes` to the constructor to avoid reallocation spikes.

## Part 2 — How it works inside

**Path copying.** An update changes only the nodes on one root-to-leaf path (log n of them). Instead of modifying them, we **create copies** of exactly those nodes; each copy points to the old untouched children on the other side. The new root therefore sees the new array, and the old root still sees the old one — the two versions share everything that didn't change. Like saving a new version of a document where only the edited page is reprinted and the other pages are shared.

**Node 0 trick.** Node 0 means "a segment full of identity values" and its children are itself. An empty tree is just root 0, so no initial build is needed.

**k-th smallest in a range.** Build version i = counts of the first i compressed values. Then `roots[r]` minus `roots[l]` (node by node) is the count tree of exactly `a[l..r)`. Walk down both trees together: if the left child has ≥ k+1 elements in this difference, go left; otherwise subtract and go right. This is like a binary search over values, guided by counts, in O(log n).

## Practice problems

- [CF 840D — Destiny](https://codeforces.com/problemset/problem/840/D) — element occurring more than (r−l)/k times via count trees.
- [CF 813E — Army Creation](https://codeforces.com/problemset/problem/813/E) — online counting with versions over prefixes.
- [CF 707D — Persistent Bookcase](https://codeforces.com/problemset/problem/707/D) — revert to an older version.
