---
title: SOS DP (sum over subsets)
level: Candidate Master
summary: For every mask, the sum (or max, min…) of f over all its submasks — or supersets — in O(n·2ⁿ) instead of O(3ⁿ).
---
## Part 1 — Using it (black box)

**In one line:** for every bitmask, computes the sum (or max, min, …) of a function over all its **submasks** — or supersets — in O(B·2ᴮ) instead of O(3ᴮ).

### When to use it

Values are indexed by bitmasks (very often: the array values themselves, < 2²⁰), and for each mask you need an aggregate over all masks contained in it (or containing it):

- for every x: how many array elements y are **submasks** of x (y & x = y)? → "is there a y with x & y = 0?" (look up the complement of x);
- count subsets with AND = 0 by inclusion–exclusion (superset counts + popcount parity);
- for every mask, the maximum / the two largest indices among its supersets (`sos_combine`);
- the OR/AND convolution machinery (see FWHT).

**Signals in the statement:** values < 2²⁰, "x & y = 0", "y is a submask of x", "for every x find a compatible y", AND/OR over subsets.

### Interface

`f` is a `vector<T>` of size 2ᴮ (pad with zeros).

| Call | Effect (in place) | Time |
|---|---|---|
| `subset_sum_transform(f)` | `f[mask] = Σ f[sub]` over all `sub ⊆ mask` | O(B · 2ᴮ) |
| `subset_sum_inverse(f)` | undo it (Möbius transform) | O(B · 2ᴮ) |
| `superset_sum_transform(f)` | `f[mask] = Σ f[sup]` over all `sup ⊇ mask` | O(B · 2ᴮ) |
| `superset_sum_inverse(f)` | undo it | O(B · 2ᴮ) |
| `sos_combine(f, op, over_subsets = true)` | same with any associative, commutative, idempotent-or-sum `op` (max, min, keep-best-two…) | O(B · 2ᴮ) |

### How to use it, step by step

1. Choose B with 2ᴮ > max value; create `f(1 << B)`.
2. Fill `f[v]` (counts, indices, values).
3. Call the transform; read `f[x]` for every query.

### Worked example

*Problem:* for every element x of the array, print how many elements are submasks of x; then for every element print some other element y with x & y = 0, or −1 (using the complement mask).

```example
// paste: sos_dp
int main() {
    int n;
    cin >> n;
    const int B = 4;                         // values < 16
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    vector<long long> cnt(1 << B, 0);
    for (int x : a) cnt[x]++;
    subset_sum_transform(cnt);
    for (int x : a) cout << cnt[x] << ' ';
    cout << '\n';
    vector<int> any(1 << B, -1);             // any[m] = some array value that is a submask of m
    for (int x : a) any[x] = x;
    sos_combine(any, [](int p, int q) { return p != -1 ? p : q; });
    for (int x : a) cout << any[((1 << B) - 1) ^ x] << ' ';
    cout << '\n';
}
```

```input
4
1 3 4 12
```

```output
1 2 1 2
12 12 3 3
```

(3 = 0011 contains 1 and 3; 12 = 1100 contains 4 and 12. For x = 1, any y inside the complement 1110 works — here 12; another valid answer would be 4.)

### Gotchas

- The array size is 2ᴮ regardless of n: B = 20 → 10⁶ entries, B = 25 is too much memory.
- `x & y = 0` ⇔ y ⊆ complement(x) — that's the standard trick for "compatible numbers".
- Inverse transforms only make sense for sums (they subtract); there is no inverse for max/min.

## Part 2 — How it works inside

**Naïve** — for every mask loop over its submasks: O(3ᴮ).

**One bit at a time.** Think of each mask as a point in a B-dimensional cube with side 2. "Sum over all submasks" = prefix sums in **every dimension**. Just like 2D prefix sums can be done row by row then column by column, we do one dimension (bit) at a time:

```
for each bit b:
    for each mask that has bit b:
        f[mask] += f[mask without bit b]
```

After processing bits 0..b, `f[mask]` holds the sum over submasks that may differ from mask only in bits 0..b. After all bits, every submask is included exactly once (each submask is reached by turning off its missing bits in increasing order — a unique path).

**Inverse.** Undo each dimension's prefix sum by subtracting instead — this is the Möbius transform and recovers the original f.

**Supersets.** The mirror image: add from the mask *with* bit b.

## Practice problems

- [CF 165E — Compatible Numbers](https://codeforces.com/problemset/problem/165/E) — for each x, find y ⊆ complement(x): SOS storing a witness.
- [CF 449D — Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) — superset counts + inclusion–exclusion over popcount.
- [CF 1208F — Bits And Pieces](https://codeforces.com/problemset/problem/1208/F) — superset SOS keeping the two largest indices.
