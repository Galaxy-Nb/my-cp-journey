---
title: Sparse table
level: Specialist
summary: O(1) range minimum / maximum / gcd on a static array after O(n log n) preparation.
---
## Part 1 — Using it (black box)

**In one line:** after O(n log n) preparation, answers "minimum (or max / gcd) of a[l..r)" in O(1) — on an array that never changes.

### When to use it

When the array is **static** and you have a huge number of range-min/max/gcd questions, or the questions sit inside another loop (e.g. binary search over r, each step asking a range question). O(1) per query beats a segment tree's O(log n).

The operation must be **idempotent**: combining a value with itself changes nothing — `min(x, x) = x`, `max`, `gcd`, `&`, `|`. That's what allows overlapping blocks.

**Signals in the statement:** "q ≤ 10⁶ queries: maximum on [l, r]", "longest subarray with gcd > 1 / with max − min ≤ k" (binary search or two pointers + range queries), LCA via Euler tour + RMQ, LCP of suffixes (suffix array).

**Use something else when:** the array changes → segment tree; the operation is a sum/xor (not idempotent) → prefix sums; memory is tight (n log n values) → segment tree.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `SparseTable st(a, op)` | `a`: `vector<T>`, `op(x, y) -> T` idempotent & associative (usually a lambda); template types are deduced | O(n log n) time and memory |
| `st.query(l, r)` | op over `a[l..r)`; **requires l < r** (non-empty) | O(1) |

Common `op`s: `[](int x, int y) { return min(x, y); }`, `max`, `[](long long x, long long y) { return gcd(x, y); }`, `[](int x, int y) { return x & y; }`.

### How to use it, step by step

1. Build the vector you query over.
2. Write `op` as a lambda and create the table.
3. Convert 1-indexed inclusive queries to `query(l − 1, r)`.
4. If you also need the *position* of the minimum, store `pair<value, index>` and take `min` of pairs.

### Worked example

*Problem:* print the range minimum and range gcd for each query, then the length of the longest subarray whose gcd is greater than 1 (two pointers + O(1) gcd queries).

```example
// paste: sparse_table
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    SparseTable mn(a, [](long long x, long long y) { return min(x, y); });
    SparseTable g(a, [](long long x, long long y) { return gcd(x, y); });
    while (q--) {
        int l, r;
        cin >> l >> r;                          // 1-indexed inclusive
        cout << mn.query(l - 1, r) << ' ' << g.query(l - 1, r) << '\n';
    }
    int best = 0;
    for (int l = 0, r = 0; l < n; l++) {        // grow r while gcd(a[l..r]) > 1
        r = max(r, l);
        while (r < n && g.query(l, r + 1) > 1) r++;
        best = max(best, r - l);
    }
    cout << best << '\n';
}
```

```input
6 3
12 18 9 7 14 21
1 3
2 6
4 6
```

```output
9 3
7 1
7 7
3
```

### Gotchas

- `query(l, l)` (empty range) is not allowed — it asserts.
- Memory: ⌈log₂ n⌉ + 1 copies of the array. For n = 10⁶ of `long long`: 21 · 8 MB ≈ 170 MB.
- Using it with `+` gives **wrong answers silently** (the overlapping part is counted twice).

## Part 2 — How it works inside

**Precompute powers of two.** `table[k][i]` = op over the block of length 2ᵏ starting at i. Level 0 is the array itself; a block of length 2ᵏ is two blocks of length 2ᵏ⁻¹ side by side:

`table[k][i] = op(table[k−1][i], table[k−1][i + 2ᵏ⁻¹])`

**Answer any range with two blocks.** For `[l, r)` let len = r − l and k = ⌊log₂ len⌋ (precomputed in `lg[]`). Two blocks of length 2ᵏ — one starting at l, one ending at r — together cover the whole range. They usually **overlap** in the middle, but for min/max/gcd counting an element twice doesn't change the answer. That's why idempotence is required.

```
range [2, 9), len 7, k = 2 (block length 4)
blocks: [2,6) and [5,9)  -> overlap at 5, harmless for min
```

## Practice problems

- [CF 1547F — Array Stabilization (GCD version)](https://codeforces.com/problemset/problem/1547/F) — range gcd + binary search.
- [CF 359D — Pair of Numbers](https://codeforces.com/problemset/problem/359/D) — range min and range gcd together.
- [CF 689D — Friends and Subsequences](https://codeforces.com/problemset/problem/689/D) — range max of a vs range min of b with binary search.
