---
title: Fast Walsh-Hadamard transform (XOR / AND / OR convolution)
level: Grandmaster
summary: Like FFT, but combining indices with XOR, AND or OR instead of +: c[i ⊕ j] += a[i]·b[j] in O(n log n).
---
## Part 1 — Using it (black box)

**In one line:** like FFT, but combines indices with XOR, AND or OR instead of addition: computes c[k] = Σ over (i ⊕ j = k) of a[i]·b[j] for all k in O(n log n).

### When to use it

When two independent choices combine by a **bitwise** operation and you need the distribution of the result:

- for every k, the number of pairs (x ∈ A, y ∈ B) with x ⊕ y = k (or x & y = k, x | y = k);
- **Nim**: the XOR of several piles' Grundy values — the distribution of the total XOR after choosing each pile independently (raise one transform to the n-th power);
- counting subsets/tuples whose AND or OR equals something (AND/OR transforms are SOS DP);
- probability of each XOR outcome in a game.

**Signals in the statement:** values < 2²⁰ (so arrays of size 2²⁰ fit), "XOR of the chosen numbers", "how many ways the result is k", many independent choices combined by XOR.

**Use something else when:** values combine by **+** → FFT/NTT; you need the XOR of a subset, not its distribution → XOR basis.

### Interface

Vectors are padded to the next power of two n ≥ max(|a|, |b|); results have size n. `T` = `long long` (counts, watch overflow) or `ModInt`.

| Call | Returns | Time |
|---|---|---|
| `xor_convolution(a, b)` | `c[k] = Σ_{i ⊕ j = k} a[i]·b[j]` | O(n log n) |
| `and_convolution(a, b)` | `c[k] = Σ_{i & j = k} a[i]·b[j]` | O(n log n) |
| `or_convolution(a, b)` | `c[k] = Σ_{i | j = k} a[i]·b[j]` | O(n log n) |
| `fwht_xor(v, invert)`, `fwht_and(v, invert)`, `fwht_or(v, invert)` | the raw transforms in place (size must already be a power of two) | O(n log n) |

### How to use it, step by step

1. Build count vectors: `a[v]` = how many ways the first choice gives value v (likewise `b`).
2. Call the convolution matching your operation.
3. For "combine k independent copies": `fwht_xor(v, false)`, raise each entry to the k-th power (ModInt `.pow`), `fwht_xor(v, true)`.

### Worked example

*Problem:* two lists A and B (values < 8). For every k print how many pairs (x from A, y from B) have x ⊕ y = k; then the number of pairs with x & y = 0.

```example
// paste: fwht
int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> A(8, 0), B(8, 0);
    for (int i = 0; i < n; i++) { int x; cin >> x; A[x]++; }
    for (int i = 0; i < m; i++) { int x; cin >> x; B[x]++; }
    auto c = xor_convolution(A, B);
    for (int k = 0; k < 8; k++) cout << c[k] << ' ';
    cout << '\n' << and_convolution(A, B)[0] << '\n';
}
```

```input
3 3
1 2 3
1 1 4
```

```output
2 0 2 2 0 1 1 1
5
```

(For example k = 0 comes from (1, 1) twice; pairs with x & y = 0 are (1,4), (2,1), (2,1), (2,4), (3,4).)

### Gotchas

- Size grows to a power of two ≥ the largest value + 1 — values up to 10⁶ mean 2²⁰-sized arrays (fine), up to 10⁹ is impossible.
- With `long long`, counts multiply: n ≤ 2·10⁵ per side gives ≤ 4·10¹⁰ — fine; raising to large powers needs `ModInt`.
- The inverse XOR transform divides by n; with `ModInt` this uses a modular inverse (n is a power of two, so the modulus must be odd).

## Part 2 — How it works inside

**Same plan as FFT.** Find a transform T where the convolution becomes pointwise multiplication: T(a ⊛ b) = T(a) · T(b). Transform both, multiply, transform back.

**OR convolution — subset sums.** Let `Â[S] = Σ_{i ⊆ S} a[i]`. If i ⊆ S and j ⊆ S then i | j ⊆ S, and conversely; so `(a ⊛ b)^[S] = Â[S] · B̂[S]`. The transform is the SOS (sum over subsets) DP; the inverse subtracts instead of adds (Möbius). AND is the same with supersets.

**XOR — Hadamard transform.** `Â[S] = Σ_i (−1)^{popcount(i & S)} a[i]`. The sign is a "character": (−1)^{|(i ⊕ j) & S|} = (−1)^{|i & S|}·(−1)^{|j & S|}, which is exactly what makes the product rule work. Computed bit by bit: for each bit, pair up indices u (bit 0) and v (bit 1) and replace them with (u + v, u − v) — the butterfly. Applying the same transform twice multiplies by n, so the inverse is "transform again and divide by n".

## Practice problems

- [CF 1119H — Triple](https://codeforces.com/problemset/problem/1119/H) — XOR convolution of many small sets (Walsh–Hadamard insight).
- [CF 449D — Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) — AND = 0 counting via superset sums (the AND transform).
- [CF 662C — Binary Table](https://codeforces.com/problemset/problem/662/C) — XOR convolution over column masks.
