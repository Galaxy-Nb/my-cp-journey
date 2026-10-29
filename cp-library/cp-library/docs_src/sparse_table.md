---
title: Sparse table
level: Specialist
summary: O(1) range minimum / maximum / gcd on a static array after O(n log n) preparation.
---
## Part 1 — Using it (black box)

**When to use.** The array never changes, you have *many* range queries (up to 10⁶–10⁷), and the operation is **idempotent**: `op(x, x) = x`. That means min, max, gcd, bitwise and/or — **not** sum.

```cpp
SparseTable mn(a, [](int x, int y) { return min(x, y); });
SparseTable g(a, [](long long x, long long y) { return gcd(x, y); });
mn.query(l, r);    // min of a[l..r), requires l < r
```

| Operation | Time | Memory |
|---|---|---|
| build | O(n log n) | n log n values |
| `query` | O(1) | |

> **Gotchas.** No updates — if the array changes, use a segment tree. For sums use prefix sums. Memory n·log n: for n = 10⁶ with `long long` that is ≈ 160 MB — check the limit.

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
