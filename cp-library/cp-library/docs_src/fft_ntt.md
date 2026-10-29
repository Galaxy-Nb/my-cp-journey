---
title: FFT / NTT (fast polynomial multiplication)
level: Master
summary: Multiply two polynomials (convolution) of size n in O(n log n) — mod 998244353, with doubles, or mod any number.
---
## Part 1 — Using it (black box)

**In one line:** multiplies two polynomials (equivalently: computes all sums c[k] = Σ a[i]·b[k−i]) in O(n log n) instead of O(n²).

### When to use it

The operation c[k] = Σᵢ a[i]·b[k − i] is called a **convolution** — exactly what you get when multiplying polynomials. It appears whenever you combine two independent choices and only the **sum** matters:

- a[i] = number of ways the first part gives value i, b[j] = same for the second part → c[k] = ways the total is k;
- count pairs (x from A, y from B) with x + y = k for every k (a, b are counts of values);
- string matching with wildcards / with up to k mismatches (one convolution per letter);
- raising a generating function to a power (dice sums, lucky tickets);
- big-number multiplication.

**Signals in the statement:** n up to 2·10⁵–10⁶ with "for every k, count pairs with sum k", "number of ways to get total k", polynomials, modulo 998244353 (a strong hint: it's the NTT prime).

### Interface

The result has size |a| + |b| − 1; `c[k]` = coefficient of xᵏ.

| Call | Use when | Time |
|---|---|---|
| `convolution(a, b)` | `a, b` are `vector<ModInt<998244353>>` (or another NTT prime) — exact | O(n log n) |
| `convolution_mod(a, b, m)` | `vector<long long>`, **any** modulus m (e.g. 10⁹+7) — exact, via 3 NTTs + CRT | ~3× NTT |
| `convolution_fft(a, b)` | `vector<long long>` with small values, no modulus — exact while every result < ~10¹⁵ | O(n log n) |

**Requires:** `ModInt` (`05_math/modint/modint.cpp`).

### How to use it, step by step

1. Turn your data into coefficient vectors (e.g. `cnt[v]` = how many times value v occurs).
2. Pick the variant: answer mod 998244353 → `convolution`; mod 10⁹+7 → `convolution_mod`; plain counts that stay below 10¹⁵ → `convolution_fft`.
3. Read `c[k]`.

### Worked example

*Problem:* multiply (1 + 2x + 3x²) by (4 + 5x); then, given two lists of numbers, print for every s the number of pairs (one from each list) with sum s.

```example
// paste: modint, fft_ntt
int main() {
    using mint = ModInt<998244353>;
    vector<mint> p = {1, 2, 3}, q = {4, 5};
    for (mint c : convolution(p, q)) cout << c << ' ';
    cout << '\n';
    int n, m;
    cin >> n >> m;
    vector<long long> A(11, 0), B(11, 0);            // values are 0..10
    for (int i = 0; i < n; i++) { int x; cin >> x; A[x]++; }
    for (int i = 0; i < m; i++) { int x; cin >> x; B[x]++; }
    vector<long long> pairs = convolution_fft(A, B);
    for (int s = 0; s < (int)pairs.size(); s++)
        if (pairs[s]) cout << s << ':' << pairs[s] << ' ';
    cout << '\n';
    cout << convolution_mod({1000000006, 2}, {1000000006, 3}, 1000000007)[0] << '\n';   // (-1)*(-1) = 1
}
```

```input
3 2
1 2 2
3 4
```

```output
4 13 22 15
4:1 5:3 6:2
1
```

### Gotchas

- `convolution` works only with NTT-friendly primes (998244353, 167772161, 469762049, 754974721). For 10⁹+7 use `convolution_mod`.
- `convolution_fft` loses precision if results exceed ~10¹⁵ — values 10⁶ with length 10⁶ already reach 10¹⁸.
- Sizes are rounded up to a power of two; memory is a few times the input size.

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
