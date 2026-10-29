---
title: Coordinate compression
level: Pupil
summary: Replace huge or negative values by their rank 0..k-1 so they can index arrays and Fenwick trees.
---
## Part 1 — Using it (black box)

**In one line:** renames values (huge, negative, non-integer…) to 0, 1, 2, … while keeping their order, so they can be used as array indices.

### When to use it

Many structures (Fenwick tree, segment tree, counting arrays) need values to be **small indices**. If values go up to 10⁹ but there are only n ≤ 2·10⁵ of them, and only their **relative order** matters, compress them: the smallest becomes 0, the next distinct one 1, and so on.

**Signals in the statement:** values up to 10⁹ or 10¹⁸ combined with "count how many earlier elements are smaller/greater", "inversions", "sweep line over coordinates", "segment tree over positions/time".

**Don't use it when:** the actual *distance* between values matters (e.g. "a[j] − a[i] ≤ d") — compression destroys gaps. (You can still compress and search for `x + d` with `upper`.)

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `Compressor<T> cp(v)` | add all of vector `v` and build immediately | O(n log n) |
| `Compressor<T> cp;` `cp.add(x)` / `cp.add(vec)` | collect values one by one … | O(1) each |
| `cp.build()` | … then sort + remove duplicates (call once after adding) | O(n log n) |
| `cp.size()` | number of **distinct** values k | O(1) |
| `cp.get(x)` | index of x in `0..k−1` (**x must have been added**, else assert) | O(log n) |
| `cp[i]` | the original value with index i | O(1) |
| `cp.lower(x)` | number of distinct values `< x` (x need not be added) | O(log n) |
| `cp.upper(x)` | number of distinct values `≤ x` | O(log n) |
| `cp.compress(v)` | `vector<int>` of indices for every element of `v` | O(n log n) |

### How to use it, step by step

1. Collect **every** value you will ever need an index for — array values *and* query values — with `add`.
2. Call `build()`.
3. Replace each value by `get(x)`; size your Fenwick / segment tree as `cp.size()`.
4. To translate an index back to the real value (for output), use `cp[i]`.

### Worked example

*Problem:* for each element, print how many earlier elements are **strictly smaller** (values up to 10⁹). Compress, then count with a frequency array — here a simple O(n·k) loop to keep the example focused (with a Fenwick tree it becomes O(n log n)).

```example
// paste: coordinate_compression
int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    Compressor<long long> cp(a);
    vector<int> id = cp.compress(a);          // values -> 0..k-1
    vector<int> seen(cp.size(), 0);
    for (int i = 0; i < n; i++) {
        int smaller = 0;
        for (int v = 0; v < id[i]; v++) smaller += seen[v];
        cout << smaller << ' ';
        seen[id[i]]++;
    }
    cout << '\n' << "distinct=" << cp.size() << " largest=" << cp[cp.size() - 1] << '\n';
}
```

```input
5
1000000000 -5 70 70 999
```

```output
0 0 1 1 3
distinct=4 largest=1000000000
```

### Gotchas

- Calling `get` on a value that was never added → assertion failure. For "how many values are below x" use `lower`/`upper` instead.
- Forgetting to add query values (e.g. the right ends of ranges) is the classic mistake.
- After compression, `get(x) < get(y)` ⇔ `x < y`, but `get(y) − get(x)` is **not** `y − x`.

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
