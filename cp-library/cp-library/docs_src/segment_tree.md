---
title: Segment tree (point update, range query)
level: Specialist
summary: Any associative operation over a changing array — sum, min, max, gcd, matrix product, custom structs — in O(log n).
---
## Part 1 — Using it (black box)

**In one line:** an array where you can change single elements and ask "combine everything in a[l..r)" for *any* associative operation, both in O(log n).

### When to use it

The segment tree is the Swiss-army knife of range queries. Use it when elements change (point updates) and you ask questions about ranges, and the question can be answered by **combining answers of two neighbouring pieces**:

- sum, min, max, gcd, xor, product mod p;
- min **and its position** (combine pairs);
- custom "node" information: maximum subarray sum, number of matched brackets, longest run of 1s, a 2×2 matrix (DP transitions composed along the range)…

**Signals in the statement:** "change a[i]" + "query on [l, r]"; "find the first index ≥ l where the prefix sum exceeds k" or "first element ≥ x to the right of l" (use `max_right`); n, q up to 2–5·10⁵.

**Use something else when:** no updates → prefix sums / sparse table (simpler, faster); updates touch whole ranges → lazy segment tree; only sums → Fenwick (shorter, ~2× faster).

### Interface

You choose a type `T`, an **operation** `op(T, T) -> T` that is associative (`op(op(a,b),c) == op(a,op(b,c))`), and its **identity** `e` (`op(e, x) == op(x, e) == x`). Common choices:

| Query | `T` | `e` | `op` |
|---|---|---|---|
| sum | `long long` | `0` | `a + b` |
| min | `int` | `INT_MAX` | `min(a, b)` |
| max | `long long` | `LLONG_MIN` | `max(a, b)` |
| gcd | `long long` | `0` | `gcd(a, b)` |
| min + position | `pair<int,int>` | `{INT_MAX, -1}` | `min(a, b)` |

| Call | What it does / returns | Time |
|---|---|---|
| `SegTree seg(n, e, op)` | n elements, all equal to `e` | O(n) |
| `SegTree seg(vec, e, op)` | built from a `vector<T>` | O(n) |
| `seg.set(i, x)` | a[i] = x | O(log n) |
| `seg.get(i)` | a[i] | O(1) |
| `seg.query(l, r)` | op(a[l], …, a[r−1]) in order; `e` if l == r | O(log n) |
| `seg.all()` | op over the whole array | O(1) |
| `seg.max_right(l, pred)` | the largest r such that `pred(query(l, r))` is true. `pred` must be true for `e` and become false at most once as r grows | O(log n) |
| `seg.min_left(r, pred)` | the smallest l such that `pred(query(l, r))` is true | O(log n) |

To change by a delta: `seg.set(i, seg.get(i) + d)`.

### How to use it, step by step

1. Decide what one element stores (`T`) and how two neighbouring ranges combine (`op`) — check it's associative.
2. Pick the identity `e` (must be truly neutral: for min it's +∞, not 0).
3. Build with a vector of leaf values.
4. Answer queries with `query(l − 1, r)` for 1-indexed inclusive input, updates with `set`.
5. For "first position where…" questions, use `max_right` / `min_left` with a predicate on the accumulated value.

### Worked example

*Problem:* q operations on an array: `1 i x` sets a[i] = x; `2 l r` prints the minimum of a[l..r] and where it is (leftmost); `3 l k` prints the first index p ≥ l with a[l] + … + a[p] ≥ k (or −1). 1-indexed.

```example
// paste: segment_tree
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    vector<pair<long long, int>> leaves(n);
    for (int i = 0; i < n; i++) leaves[i] = {a[i], i};
    SegTree mn(leaves, pair<long long, int>{LLONG_MAX, -1},
               [](pair<long long, int> x, pair<long long, int> y) { return min(x, y); });
    SegTree sum(a, 0LL, [](long long x, long long y) { return x + y; });
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i; long long x;
            cin >> i >> x;
            mn.set(i - 1, {x, i - 1});
            sum.set(i - 1, x);
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            auto [value, pos] = mn.query(l - 1, r);
            cout << value << " at " << pos + 1 << '\n';
        } else {
            int l; long long k;
            cin >> l >> k;
            // largest r with sum(l-1, r) < k  ->  element r is where the sum reaches k
            int r = sum.max_right(l - 1, [&](long long s) { return s < k; });
            cout << (r == n ? -1 : r + 1) << '\n';
        }
    }
}
```

```input
5 5
4 2 6 2 8
2 1 5
3 2 7
1 2 9
2 1 5
3 4 100
```

```output
2 at 2
3
2 at 4
-1
```

### Gotchas

- A wrong identity is the classic bug: `e = 0` for min makes every answer 0.
- `query` keeps the left-to-right order, so non-commutative operations (matrix products, string hashes) work.
- `max_right`'s predicate must be **monotone** (true, true, …, false, false) as the range grows — "sum < k" is monotone only if values are non-negative.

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
