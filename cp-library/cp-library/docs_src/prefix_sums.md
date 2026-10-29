---
title: Prefix sums & difference arrays
level: Newbie
summary: O(1) range sums after O(n) preparation, and O(1) range additions when you read the array only at the end.
---
## Part 1 — Using it (black box)

**When to use.** The array doesn't change and you need many "sum of a[l..r)" answers → **prefix sums**. Or you get many "add v to a[l..r)" updates and only need the final array → **difference array**. Both in 1D and 2D (rectangles).

```cpp
PrefixSum<long long> ps(a);          ps.sum(l, r);                 // a[l] + ... + a[r-1]
PrefixSum2D<long long> p2(grid);     p2.sum(r1, c1, r2, c2);       // rows [r1,r2) x cols [c1,c2)
DifferenceArray<long long> d(n);     d.add(l, r, v);  auto a = d.build();
DifferenceArray2D<long long> d2(n, m);  d2.add(r1, c1, r2, c2, v);  auto g = d2.build();
```

| Operation | Time |
|---|---|
| build prefix sums | O(n) / O(nm) |
| `sum` query | O(1) |
| difference `add` | O(1) |
| difference `build` | O(n) / O(nm) |

All ranges are **0-indexed, half-open** `[l, r)` — the library-wide convention. "Elements 2..5 inclusive" is `sum(2, 6)`.

> **Gotchas.** Use `long long` — 2·10⁵ values of 10⁹ already overflow `int`. Need updates *and* queries mixed together? Use a Fenwick tree or segment tree instead.

## Part 2 — How it works inside

**Prefix sums.** Store `pre[i] = a[0] + … + a[i−1]` (`pre[0] = 0`). Then the sum of `[l, r)` is "everything before r" minus "everything before l":

```
a   =    3   1   4   1   5
pre = 0  3   4   8   9  14
sum(1, 4) = pre[4] - pre[1] = 9 - 3 = 6  (= 1 + 4 + 1)
```

Like a car's odometer: distance between two towns = reading at the second − reading at the first.

**2D prefix sums.** `pre[i][j]` = sum of the rectangle from (0,0) to (i−1, j−1). A rectangle sum uses *inclusion–exclusion*: take the big rectangle, subtract the strip above and the strip to the left, and add back the corner you subtracted twice:
`sum = pre[r2][c2] − pre[r1][c2] − pre[r2][c1] + pre[r1][c1]`.

**Difference array.** The reverse trick. Keep `diff` where the final array is the prefix sum of `diff`. Adding v to `[l, r)` only needs `diff[l] += v` (starting at l, everything goes up by v) and `diff[r] −= v` (from r on, cancel it). After all updates, one prefix-sum pass rebuilds the array. 2D works the same with four corners.

## Practice problems

- [CF 466C — Number of Ways](https://codeforces.com/problemset/problem/466/C) — split into three equal-sum parts with prefix sums.
- [CF 816B — Karen and Coffee](https://codeforces.com/problemset/problem/816/B) — difference array + prefix sums.
- [CF 1398C — Good Subarrays](https://codeforces.com/problemset/problem/1398/C) — prefix sums + counting equal values.
