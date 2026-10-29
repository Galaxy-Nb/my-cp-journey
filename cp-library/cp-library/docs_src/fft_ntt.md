---
title: FFT / NTT (fast polynomial multiplication)
level: Master
summary: Multiply two polynomials (convolution) of size n in O(n log n) — mod 998244353, with doubles, or mod any number.
---
## Part 1 — Using it (black box)

**When to use.** You need all sums `c[k] = Σ a[i]·b[k−i]` — that is polynomial multiplication. It appears in: counting pairs with a given sum, string matching with wildcards, combining generating functions, "number of ways to get total k from two groups".

```cpp
using mint = ModInt<998244353>;
vector<mint> c = convolution(a, b);                 // mod 998244353 (NTT)
vector<long long> d = convolution_fft(x, y);        // exact integers while |results| < ~1e15
vector<long long> e = convolution_mod(x, y, 1000000007);  // ANY modulus (3 NTTs + CRT)
// result size = |a| + |b| - 1
```

| Function | Time | Notes |
|---|---|---|
| `convolution` (NTT) | O(n log n) | needs an NTT prime (998244353) |
| `convolution_fft` | O(n log n) | floating point; exact for moderate values |
| `convolution_mod` | 3× NTT | for 10⁹+7 etc. |

> **Gotcha.** `convolution_fft` with values up to 10⁶ and length 10⁶ gives results up to 10¹⁸ — beyond double precision. Use `convolution_mod` (with a modulus larger than the answer) when values are big.

## Part 2 — How it works inside

**Two ways to describe a polynomial.** By its n coefficients, or by its **values at n points**. Multiplying is O(n²) with coefficients, but with values it's trivial: (A·B)(x) = A(x)·B(x), one multiplication per point. So: evaluate A and B at enough points, multiply pointwise, convert back. The trick is to make evaluating and converting back fast.

**Clever points: roots of unity.** Use the n-th roots of unity w⁰, w¹, …, wⁿ⁻¹ (complex numbers on the unit circle, or, for NTT, numbers mod p with wⁿ = 1). Split A(x) into even and odd coefficients: A(x) = E(x²) + x·O(x²). Squaring the n roots of unity gives only n/2 distinct values (the n/2-th roots), so evaluating A at n points = evaluating E and O at n/2 points + O(n) work. Recursively: T(n) = 2T(n/2) + O(n) = **O(n log n)**. This is the Fast Fourier Transform.

**Inverse.** Converting back is the same transform with w⁻¹ instead of w, then dividing by n.

**Iterative version.** The recursion's leaf order is the *bit-reversed* index order, so we first permute the array (bit-reversal) and then do the "butterfly" merges for lengths 2, 4, 8, …

**NTT vs FFT.** FFT uses complex doubles (rounding errors). NTT does the same with integers mod a prime p where p − 1 is divisible by a big power of 2 (998244353 = 119·2²³ + 1, primitive root 3), so it's exact.

**Any modulus (Garner/CRT).** Convolve mod three NTT primes (≈ 2·10²⁶ product, more than any real result 10⁹·10⁹·10⁶), then rebuild each result with the Chinese Remainder Theorem and reduce mod the target.

## Practice problems

- [CF 993E — Nikita and Order Statistics](https://codeforces.com/problemset/problem/993/E) — count subarrays by prefix counts: one convolution.
- [CF 528D — Fuzzy Search](https://codeforces.com/problemset/problem/528/D) — string matching with tolerance, one FFT per letter.
- [CF 1096G — Lucky Tickets](https://codeforces.com/problemset/problem/1096/G) — raise a polynomial to a power with NTT.
