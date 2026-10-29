---
title: Prefix sums & difference arrays
level: Newbie
summary: O(1) range sums after O(n) preparation, and O(1) range additions when you read the array only at the end.
---
## Part 1 — Using it (black box)

**In one line:** spend O(n) once so that every "sum of a range" afterwards costs O(1) — and the reverse trick for "add to a range".

### When to use it

Four tools for two situations:

| Situation | Tool |
|---|---|
| The array is **fixed**, many questions "sum of a[l..r)" | `PrefixSum` |
| A **fixed grid**, many questions "sum of a rectangle" | `PrefixSum2D` |
| Many updates "add v to a[l..r)", and you only look at the array **at the end** | `DifferenceArray` |
| Many "add v to a rectangle", then read the final grid | `DifferenceArray2D` |

**Signals in the statement:** "q queries, each asks for the sum / count / number of X in a segment" with no updates; "m operations add to a segment, then print the array"; "count subarrays with sum k" (prefix sums + map); "how many points/cells inside a rectangle".

**Use something else when:** updates and questions are **mixed** (update, ask, update, ask…) → Fenwick tree or segment tree. The query is min/max, not sum → sparse table.

### Interface

All indices are 0-based and all ranges are **half-open** `[l, r)`: `sum(2, 5)` means a[2] + a[3] + a[4]. Empty ranges (l ≥ r) give 0.

| Call | What it does / returns | Time |
|---|---|---|
| `PrefixSum<T> ps(a)` | build from a `vector` (any number type); `T` is the type sums are stored in | O(n) |
| `ps.sum(l, r)` | a[l] + … + a[r−1] | O(1) |
| `ps.pre[i]` | sum of the first i elements (`pre[0] = 0`) | O(1) |
| `PrefixSum2D<T> p2(grid)` | build from `vector<vector<…>>` | O(n·m) |
| `p2.sum(r1, c1, r2, c2)` | sum over rows `[r1, r2)` × columns `[c1, c2)` | O(1) |
| `DifferenceArray<T> d(n)` | n zeros | O(n) |
| `d.add(l, r, v)` | remember "a[l..r) += v" | O(1) |
| `d.build()` | returns the final `vector<T>` after all adds | O(n) |
| `DifferenceArray2D<T> d2(n, m)` | n × m zeros | O(n·m) |
| `d2.add(r1, c1, r2, c2, v)` | rectangle rows `[r1, r2)` × cols `[c1, c2)` += v | O(1) |
| `d2.build()` | returns the final grid | O(n·m) |

### How to use it, step by step

1. Paste `prefix_sums.cpp`.
2. Convert the problem's indices: a 1-indexed inclusive query "l r" becomes `sum(l − 1, r)`.
3. Choose `T = long long` unless values are tiny (2·10⁵ values of 10⁹ overflow `int`).
4. Static queries: build once, answer each query with `sum`. Range additions: call `add` for each operation, then `build()` once.

### Worked example

*Problem:* an array of n numbers and q queries "l r" (1-indexed, inclusive) asking for the sum. Then m operations "l r v" add v to every element of that range of a separate zero array; print that final array.

```example
// paste: prefix_sums
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    PrefixSum<long long> ps(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << ps.sum(l - 1, r) << '\n';     // 1-indexed inclusive -> [l-1, r)
    }
    int m;
    cin >> m;
    DifferenceArray<long long> d(n);
    while (m--) {
        int l, r;
        long long v;
        cin >> l >> r >> v;
        d.add(l - 1, r, v);
    }
    for (long long x : d.build()) cout << x << ' ';
    cout << '\n';
}
```

```input
5 2
3 1 4 1 5
1 3
2 5
2
1 4 10
3 5 -2
```

```output
8
11
10 10 8 8 -2
```

### Gotchas

- Off-by-one is the main enemy: always translate to `[l, r)` first.
- Prefix sums also count things: put 1 where a condition holds, 0 elsewhere, and `sum(l, r)` counts them.
- "Number of subarrays with sum k": two prefix sums with `pre[j] − pre[i] = k` — count earlier `pre` values in a `map` while scanning.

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
