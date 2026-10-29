---
title: Combinatorics (n choose k mod p)
level: Specialist
summary: Factorials, inverse factorials, C(n, k), permutations, Catalan, stars and bars — O(1) per query; Lucas for huge n.
---
## Part 1 — Using it (black box)

```cpp
// Requires ModInt (05_math/modint/modint.cpp)
using mint = ModInt<1000000007>;
Combinatorics<mint> comb(2000000);     // precompute up to N (choose N >= largest n you will use)
comb.C(n, k);                          // n choose k (0 if k < 0 or k > n)
comb.P(n, k);                          // n! / (n-k)!
comb.fact[n];  comb.inv_fact[n];  comb.inv(n);   // n!, 1/n!, 1/n
comb.catalan(n);                       // C(2n, n) / (n + 1)
comb.stars_and_bars(n, k);             // ways to put n identical balls into k boxes = C(n+k-1, k-1)
lucas(n, k, p);                        // C(n, k) mod small prime p, n and k up to 1e18
```

| Operation | Time |
|---|---|
| constructor | O(N) |
| `C`, `P`, `inv`, `catalan` | O(1) |
| `lucas` | O(p · log_p n) worst case per call (p small) |

> **Gotcha.** The modulus must be prime and larger than N (otherwise N! ≡ 0 and inverses don't exist).

## Part 2 — How it works inside

**Formula.** C(n, k) = n! / (k! (n−k)!). Division mod p means multiplying by inverses, so we precompute `fact[i] = i!` and `inv_fact[i] = 1 / i!`.

**Inverse factorials in O(N) total.** Computing each inverse with a pow would be O(N log p). Instead compute only `inv_fact[N] = 1 / N!` with one pow, then go down: `1/(i−1)! = i · (1/i!)`. So every step is a single multiplication.

**1/n for free.** `1/n = (n−1)! / n! = fact[n−1] · inv_fact[n]`.

**Catalan numbers.** Count balanced bracket sequences, binary tree shapes, monotone lattice paths under the diagonal: `Cat(n) = C(2n, n) − C(2n, n+1)`.

**Stars and bars.** n identical balls into k boxes = arrange n stars and k−1 bars in a row: C(n+k−1, k−1).

**Lucas' theorem.** For prime p, write n and k in base p; then C(n, k) ≡ Π C(nᵢ, kᵢ) (mod p) digit by digit. So huge n reduce to many small binomials with numbers < p.

## Practice problems

- [CF 1288C — Two Arrays](https://codeforces.com/problemset/problem/1288/C) — answer is a single binomial.
- [CF 869C — The Intriguing Obsession](https://codeforces.com/problemset/problem/869/C) — sums of C·C·k! between colour groups.
- [CF 1000D — Yet Another Problem On a Subsequence](https://codeforces.com/problemset/problem/1000/D) — DP with binomial transitions.
