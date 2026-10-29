---
title: Fenwick tree (Binary Indexed Tree)
level: Specialist
summary: Point update + prefix/range sum in O(log n) with tiny code. Also range-add/range-sum and 2D versions.
---
## Part 1 — Using it (black box)

**In one line:** an array where you can change an element *and* ask for the sum of any range, both in O(log n), with very short and fast code.

### When to use it

Prefix sums give O(1) range sums but break as soon as the array changes (rebuilding is O(n)). A Fenwick tree (also called Binary Indexed Tree, BIT) supports both changes and sums in O(log n).

**Signals in the statement:**

- "update a[i]" and "sum on [l, r]" queries mixed together;
- **counting with a BIT over values**: walking through the array, "how many earlier elements are smaller than a[i]" (inversions, ranks) — index the BIT by (compressed) value, store counts;
- "k-th smallest element in a changing multiset of small integers" (`lower_bound`);
- range add + point query (BIT over the difference array), range add + range sum (`RangeFenwick`);
- 2D: points appearing in a grid with rectangle-count queries (`Fenwick2D`, for grids up to ~2000×2000).

**Use something else when:** the operation is min/max/gcd (not invertible) → segment tree; no updates at all → prefix sums; complex range updates → lazy segment tree.

### Interface

0-indexed, half-open ranges `[l, r)` — `sum(2, 5)` = a[2] + a[3] + a[4].

| Call | What it does / returns | Time |
|---|---|---|
| `Fenwick<T> fw(n)` | n zeros; `T` = `long long`, `int`, `ModInt`… (needs `+`, `-`) | O(n) |
| `Fenwick<T> fw(a)` | built from a vector | O(n) |
| `fw.add(i, v)` | a[i] += v (to **set** a[i] = x, add `x − old` and keep `old` yourself) | O(log n) |
| `fw.prefix(r)` | a[0] + … + a[r−1] | O(log n) |
| `fw.sum(l, r)` | a[l] + … + a[r−1] (0 if l ≥ r) | O(log n) |
| `fw.lower_bound(k)` | smallest index p with a[0] + … + a[p] ≥ k (all values must be ≥ 0); **n** if the total is < k | O(log n) |
| `RangeFenwick<T> rf(n)` | n zeros | O(n) |
| `rf.add(l, r, v)` | a[i] += v for all i in [l, r) | O(log n) |
| `rf.sum(l, r)`, `rf.prefix(r)` | range sum / prefix sum | O(log n) |
| `Fenwick2D<T> f2(n, m)` | n × m zeros (memory n·m) | O(n·m) |
| `f2.add(x, y, v)` | cell (x, y) += v | O(log n · log m) |
| `f2.sum(x1, y1, x2, y2)` | sum over rows [x1, x2) × cols [y1, y2) | O(log n · log m) |

### How to use it, step by step

1. Decide what the BIT is indexed by: **positions** (range sums over the array) or **values** (counting how many numbers ≤ x seen so far). For values up to 10⁹, compress first.
2. Create it with the right size and type (`long long` for sums).
3. Translate 1-indexed inclusive "l r" to `sum(l − 1, r)`.
4. For "set" updates, keep the current array separately and add the difference.

### Worked example

*Problem:* array of n numbers; q queries of two types: `1 i x` sets a[i] = x, `2 l r` prints the sum of a[l..r] (1-indexed). Finally, print how many pairs i < j have a[i] > a[j] in the final array (counting with a BIT over values ≤ 100).

```example
// paste: fenwick
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    Fenwick<long long> fw(a);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i; long long x;
            cin >> i >> x;
            i--;
            fw.add(i, x - a[i]);      // set = add the difference
            a[i] = x;
        } else {
            int l, r;
            cin >> l >> r;
            cout << fw.sum(l - 1, r) << '\n';
        }
    }
    Fenwick<int> seen(101);           // indexed by value 0..100
    long long inversions = 0;
    for (int i = 0; i < n; i++) {
        inversions += seen.sum(a[i] + 1, 101);   // earlier values greater than a[i]
        seen.add(a[i], 1);
    }
    cout << inversions << '\n';
}
```

```input
4 4
5 3 8 6
2 1 4
1 2 10
2 2 3
2 1 1
```

```output
22
18
5
3
```

(The final array is 5 10 8 6; its inversions are (10, 8), (10, 6) and (8, 6).)

### Gotchas

- `lower_bound` requires non-negative values (it walks down assuming prefix sums only grow).
- `Fenwick2D` uses n·m memory: fine for 2000×2000, impossible for 10⁵×10⁵ (use offline sweeps instead).
- Values used as indices must be in `[0, n)`: compress large values first.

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
