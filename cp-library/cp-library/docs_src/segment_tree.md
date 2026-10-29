---
title: Segment tree (point update, range query)
level: Specialist
summary: Any associative operation over a changing array — sum, min, max, gcd, matrix product, custom structs — in O(log n).
---
## Part 1 — Using it (black box)

**When to use.** Point updates + range queries for **any associative** operation (`op(op(a,b),c) = op(a,op(b,c))`) with an identity element `e` (`op(e, x) = x`). Covers everything a Fenwick tree does, plus min/max/gcd and non-commutative things like "concatenate these brackets".

```cpp
SegTree sum(n, 0LL, [](long long a, long long b) { return a + b; });
SegTree mn(a, INT_MAX, [](int a, int b) { return min(a, b); });   // build from a vector

sum.set(i, v);          // a[i] = v
sum.get(i);             // a[i]
sum.query(l, r);        // op over a[l..r)
sum.all();              // op over the whole array
// binary search on the tree (pred must be true for e and monotone):
int r = sum.max_right(l, [&](long long s) { return s <= K; });  // largest r with sum(l, r) <= K
int l2 = sum.min_left(r0, [&](long long s) { return s <= K; }); // smallest l with sum(l, r0) <= K
```

**Custom node** — e.g. maximum subarray sum:

```cpp
struct Node { long long sum, pre, suf, best; };
Node e{0, LLONG_MIN / 4, LLONG_MIN / 4, LLONG_MIN / 4};   // identity
auto op = [](const Node& a, const Node& b) {
    return Node{a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf),
                max({a.best, b.best, a.suf + b.pre})};
};
SegTree seg(n, e, op);
```

| Operation | Time |
|---|---|
| build | O(n) |
| `set`, `query`, `max_right`, `min_left` | O(log n) |
| `get`, `all` | O(1) |

> **Gotchas.** `e` must truly be neutral (for min use a value larger than anything, not 0). For range *updates* use the lazy segment tree.

## Part 2 — How it works inside

**A tournament bracket.** Leaves hold the array. Each internal node holds `op` of its two children, so the root holds the answer for the whole array.

<div class="figure"><svg viewBox="0 0 560 210" width="560" role="img" aria-label="Segment tree over 8 elements; the query [1,6) uses three nodes">
<g style="stroke:var(--muted);stroke-width:1.4">
<line x1="280" y1="30" x2="140" y2="80"/><line x1="280" y1="30" x2="420" y2="80"/>
<line x1="140" y1="80" x2="70" y2="130"/><line x1="140" y1="80" x2="210" y2="130"/>
<line x1="420" y1="80" x2="350" y2="130"/><line x1="420" y1="80" x2="490" y2="130"/>
<line x1="70" y1="130" x2="35" y2="180"/><line x1="70" y1="130" x2="105" y2="180"/>
<line x1="210" y1="130" x2="175" y2="180"/><line x1="210" y1="130" x2="245" y2="180"/>
<line x1="350" y1="130" x2="315" y2="180"/><line x1="350" y1="130" x2="385" y2="180"/>
<line x1="490" y1="130" x2="455" y2="180"/><line x1="490" y1="130" x2="525" y2="180"/></g>
<g style="fill:var(--card);stroke:var(--line);stroke-width:1.5">
<rect x="245" y="15" width="70" height="28" rx="6"/><rect x="105" y="66" width="70" height="28" rx="6"/><rect x="385" y="66" width="70" height="28" rx="6"/>
<rect x="40" y="116" width="60" height="28" rx="6"/><rect x="320" y="116" width="60" height="28" rx="6"/><rect x="460" y="116" width="60" height="28" rx="6"/>
<rect x="10" y="166" width="50" height="28" rx="6"/><rect x="150" y="166" width="50" height="28" rx="6"/><rect x="220" y="166" width="50" height="28" rx="6"/>
<rect x="290" y="166" width="50" height="28" rx="6"/><rect x="360" y="166" width="50" height="28" rx="6"/><rect x="430" y="166" width="50" height="28" rx="6"/><rect x="500" y="166" width="50" height="28" rx="6"/></g>
<g style="fill:var(--accent-soft);stroke:var(--accent);stroke-width:2.2">
<rect x="80" y="166" width="50" height="28" rx="6"/><rect x="180" y="116" width="60" height="28" rx="6"/><rect x="320" y="116" width="60" height="28" rx="6"/></g>
<g style="fill:var(--fg);font-size:12px" text-anchor="middle">
<text x="280" y="34">[0,8)</text><text x="140" y="85">[0,4)</text><text x="420" y="85">[4,8)</text>
<text x="70" y="135">[0,2)</text><text x="210" y="135">[2,4)</text><text x="350" y="135">[4,6)</text><text x="490" y="135">[6,8)</text>
<text x="35" y="185">0</text><text x="105" y="185">1</text><text x="175" y="185">2</text><text x="245" y="185">3</text>
<text x="315" y="185">4</text><text x="385" y="185">5</text><text x="455" y="185">6</text><text x="525" y="185">7</text></g></svg>
<figcaption>query(1, 6) is answered by the three highlighted nodes: [1,2), [2,4), [4,6).</figcaption></div>

**Query.** Any range splits into at most ~2 log n nodes that exactly tile it (at most two per level). Combine them left to right.

**Update.** Change a leaf, then recompute its parent, grandparent… up to the root: log n nodes.

**Iterative layout (what this code does).** Round n up to a power of two `size`. Node 1 is the root; node i has children 2i and 2i+1; leaves are `size..2·size−1`. For a query, put `l` and `r` at the leaf level and walk up together: if `l` is a right child, its node is fully inside — use it and step right; if `r` is a right boundary, use the node to its left. Two accumulators (`left`, `right`) keep the order correct even if `op` is not commutative. No recursion → fast.

**max_right (binary search on the tree).** Starting at l, keep absorbing the largest aligned block whose addition still satisfies `pred`. When a block would break `pred`, descend into it, taking its left child whenever possible. Because `pred` is monotone, this finds the exact boundary in O(log n) — much faster than binary search over `query` (O(log² n)).

## Practice problems

- [CF 339D — Xenia and Bit Operations](https://codeforces.com/problemset/problem/339/D) — alternating OR/XOR levels; point updates.
- [CF 380C — Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) — custom node (matched, open, close).
- [CF 474F — Ant colony](https://codeforces.com/problemset/problem/474/F) — node = (gcd, min, count of min).
