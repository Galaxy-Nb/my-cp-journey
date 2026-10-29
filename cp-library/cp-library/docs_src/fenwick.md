---
title: Fenwick tree (Binary Indexed Tree)
level: Specialist
summary: Point update + prefix/range sum in O(log n) with tiny code. Also range-add/range-sum and 2D versions.
---
## Part 1 — Using it (black box)

**When to use.** The array changes, and you keep asking for sums of ranges. Counting "how many earlier elements are smaller" (inversions), order statistics with `lower_bound`, frequency tables. Any *invertible* operation works (sum, xor), but **not** min/max — use a segment tree for those.

```cpp
Fenwick<long long> fw(n);        // all zeros   (or Fenwick<long long> fw(a); O(n) build)
fw.add(i, v);                    // a[i] += v
fw.prefix(r);                    // a[0] + ... + a[r-1]
fw.sum(l, r);                    // a[l] + ... + a[r-1]
fw.lower_bound(k);               // first index p where a[0..p] reaches k (values must be >= 0)

RangeFenwick<long long> rf(n);   rf.add(l, r, v);  rf.sum(l, r);   // range add, range sum
Fenwick2D<long long> f2(n, m);   f2.add(x, y, v);  f2.sum(x1, y1, x2, y2);
```

| Operation | Time |
|---|---|
| `add`, `prefix`, `sum`, `lower_bound` | O(log n) |
| 2D `add`, `sum` | O(log n · log m) |
| memory | n + 1 numbers |

> **Gotcha.** The interface is 0-indexed with half-open ranges, like the rest of the library; the 1-indexing happens only inside.

## Part 2 — How it works inside

**The idea.** Each cell `tree[i]` (1-indexed) stores the sum of a block of the array that **ends at i** and has length `lowbit(i) = i & -i` (the value of the lowest set bit of i):

```
i (binary)   lowbit   tree[i] covers
1  = 0001      1      a[1]
2  = 0010      2      a[1..2]
3  = 0011      1      a[3]
4  = 0100      4      a[1..4]
6  = 0110      2      a[5..6]
8  = 1000      8      a[1..8]
```

**Prefix sum up to r.** Take `tree[r]` (covers the last `lowbit(r)` elements), then jump to `r − lowbit(r)` and repeat until 0. Each jump removes one set bit of r, so at most log n steps. Example r = 7 (0111): tree[7] (a7) + tree[6] (a5..a6) + tree[4] (a1..a4).

**Point update at i.** Which blocks contain position i? Exactly those reached by `i, i + lowbit(i), …` — adding the lowest bit climbs to the next bigger block that still covers i. Again ≤ log n steps.

**O(n) build.** Put each a[i] in tree[i], then push each tree[i] into its parent `i + lowbit(i)` once.

**lower_bound (descending binary lifting).** Start at pos 0 and try steps of 2ᵏ, 2ᵏ⁻¹, … 1. Block `tree[pos + step]` is exactly the next `step` elements, so if their sum is still `< k`, take them all (jump) and reduce k. Total O(log n) instead of binary search × prefix = O(log² n).

**Range add + range sum.** Write the prefix sum after range additions as `prefix(r) = B1(r)·r + B2(r)` where B1, B2 are two ordinary Fenwick trees. Adding v on [l, r) does `B1: +v at l, −v at r` and `B2: −v·l at l, +v·r at r`. Expanding shows every prefix gets exactly the right amount.

## Practice problems

- [CF 1311F — Moving Points](https://codeforces.com/problemset/problem/1311/F) — two BITs over compressed speeds.
- [CF 61E — Enemy is weak](https://codeforces.com/problemset/problem/61/E) — count triples with BIT from both sides.
- [CF 1288E — Messenger Simulator](https://codeforces.com/problemset/problem/1288/E) — moving elements to the front with a BIT over positions.
