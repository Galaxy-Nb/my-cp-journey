---
title: Fast Walsh-Hadamard transform (XOR / AND / OR convolution)
level: Grandmaster
summary: Like FFT, but combining indices with XOR, AND or OR instead of +: c[i ⊕ j] += a[i]·b[j] in O(n log n).
---
## Part 1 — Using it (black box)

**When to use.** Count pairs/combinations by the XOR (or AND/OR) of their masks: "number of pairs whose XOR is k for every k", combining independent choices where results combine by XOR (Nim games!), subset convolutions.

```cpp
auto cx = xor_convolution(a, b);   // cx[k] = Σ_{i ^ j = k} a[i] * b[j]
auto ca = and_convolution(a, b);   // i & j = k
auto co = or_convolution(a, b);    // i | j = k
// T = long long or ModInt; sizes are padded to a power of two
fwht_xor(v, false);  fwht_xor(v, true);   // the raw transforms (also fwht_and, fwht_or)
```

| | Time |
|---|---|
| any convolution of size n = 2ᵏ | O(n log n) |

> **Gotcha.** Raising to a power (combining the same distribution k times): transform once, raise each entry to the k-th power, inverse transform — O(n log n + n log k).

## Part 2 — How it works inside

**Same plan as FFT.** Find a transform T where the convolution becomes pointwise multiplication: T(a ⊛ b) = T(a) · T(b). Transform both, multiply, transform back.

**OR convolution — subset sums.** Let `Â[S] = Σ_{i ⊆ S} a[i]`. If i ⊆ S and j ⊆ S then i | j ⊆ S, and conversely; so `(a ⊛ b)^[S] = Â[S] · B̂[S]`. The transform is the SOS (sum over subsets) DP; the inverse subtracts instead of adds (Möbius). AND is the same with supersets.

**XOR — Hadamard transform.** `Â[S] = Σ_i (−1)^{popcount(i & S)} a[i]`. The sign is a "character": (−1)^{|(i ⊕ j) & S|} = (−1)^{|i & S|}·(−1)^{|j & S|}, which is exactly what makes the product rule work. Computed bit by bit: for each bit, pair up indices u (bit 0) and v (bit 1) and replace them with (u + v, u − v) — the butterfly. Applying the same transform twice multiplies by n, so the inverse is "transform again and divide by n".

## Practice problems

- [CF 1119H — Triple](https://codeforces.com/problemset/problem/1119/H) — XOR convolution of many small sets (Walsh–Hadamard insight).
- [CF 449D — Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) — AND = 0 counting via superset sums (the AND transform).
- [CF 662C — Binary Table](https://codeforces.com/problemset/problem/662/C) — XOR convolution over column masks.
