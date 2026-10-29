---
title: Coordinate compression
level: Pupil
summary: Replace huge or negative values by their rank 0..k-1 so they can index arrays and Fenwick trees.
---
## Part 1 — Using it (black box)

**When to use.** Values go up to 10⁹ (or are negative / doubles), but only their **order** matters. Compression maps them to `0..k−1` so you can use them as array indices.

```cpp
Compressor<long long> cp(a);   // or: Compressor<int> cp; cp.add(x); ...; cp.build();
int id = cp.get(x);            // rank of x (x must have been added)
cp[id];                        // original value back
cp.size();                     // number of distinct values
cp.lower(x);  cp.upper(x);     // #distinct values < x, <= x  (x need not be added)
vector<int> b = cp.compress(a);
```

| Operation | Time |
|---|---|
| `build` | O(n log n) |
| `get`, `lower`, `upper` | O(log n) |

> **Gotcha.** Add **all** values first (array values and query values), then `build()`, then `get`. Calling `get` on a value never added triggers an assert; use `lower/upper` for those.

## Part 2 — How it works inside

Sort the values and remove duplicates; the position of a value in that sorted list is its new name.

```
a      = [100, -5, 100, 7]
sorted, unique = [-5, 7, 100]
ranks  = [  2,  0,   2, 1]
```

`get(x)` is a binary search (`lower_bound`) in the sorted list. Because sorting preserves order, `x < y` ⇔ `get(x) < get(y)`: any algorithm that only *compares* values gives the same answer on the ranks. Typical combo: compress, then use a Fenwick tree indexed by rank (e.g. counting inversions or "how many earlier elements are smaller").

## Practice problems

- [CF 1311F — Moving Points](https://codeforces.com/problemset/problem/1311/F) — compress speeds, then two Fenwick trees.
- [CF 61E — Enemy is weak](https://codeforces.com/problemset/problem/61/E) — triples of inversions; values up to 10⁹.
- [CF 652D — Nested Segments](https://codeforces.com/problemset/problem/652/D) — compress endpoints, then BIT.
