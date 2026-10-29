---
title: SOS DP (sum over subsets)
level: Candidate Master
summary: For every mask, the sum (or max, min…) of f over all its submasks — or supersets — in O(n·2ⁿ) instead of O(3ⁿ).
---
## Part 1 — Using it (black box)

**When to use.** Values indexed by bitmasks (often the numbers themselves, < 2²⁰) and you need, for every mask, an aggregate over all its submasks/supersets: "how many array elements are submasks of x", "is there an element y with x & y = 0", counting AND = 0 subsets with inclusion–exclusion.

```cpp
vector<long long> f(1 << B);        // f[mask]
subset_sum_transform(f);            // f[mask] = Σ f[sub], sub ⊆ mask
subset_sum_inverse(f);              // undo (Möbius)
superset_sum_transform(f);          // f[mask] = Σ f[sup], sup ⊇ mask
superset_sum_inverse(f);
sos_combine(f, [](auto a, auto b) { return max(a, b); });          // max over submasks
sos_combine(f, op, /*over_subsets=*/false);                         // over supersets
```

| | Time |
|---|---|
| every transform | O(B · 2ᴮ) |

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
