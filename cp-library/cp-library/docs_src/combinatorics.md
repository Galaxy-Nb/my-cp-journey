---
title: Combinatorics (n choose k mod p)
level: Specialist
summary: Factorials, inverse factorials, C(n, k), permutations, Catalan, stars and bars — O(1) per query; Lucas for huge n.
---
## Part 1 — Using it (black box)

**In one line:** after an O(N) precomputation, gives "n choose k", permutations and related counts modulo a prime in O(1) each.

### When to use it

Counting problems are built from a handful of formulas:

| Question | Formula | Call |
|---|---|---|
| ways to choose k items out of n (order irrelevant) | n! / (k!(n−k)!) | `C(n, k)` |
| ways to arrange k of n items in order | n! / (n−k)! | `P(n, k)` |
| ways to put n identical balls into k boxes | C(n + k − 1, k − 1) | `stars_and_bars(n, k)` |
| lattice paths from (0,0) to (a,b) with right/up steps | C(a + b, a) | `C(a + b, a)` |
| balanced bracket sequences with n pairs, binary trees with n nodes | C(2n, n) / (n+1) | `catalan(n)` |
| C(n, k) mod a small prime p, n up to 10¹⁸ | Lucas' theorem | `lucas(n, k, p)` |

**Signals in the statement:** "number of ways", "number of sequences/paths/subsets", modulo a prime, n up to 10⁶; inclusion–exclusion sums with binomials.

### Interface

| Call | Meaning | Time |
|---|---|---|
| `Combinatorics<mint> comb(N)` | precompute factorials and inverse factorials up to N | O(N) |
| `comb.C(n, k)` | binomial coefficient; **0** if k < 0, k > n or n < 0 | O(1) |
| `comb.P(n, k)` | number of ordered selections; 0 if invalid | O(1) |
| `comb.fact[n]`, `comb.inv_fact[n]` | n! and 1/n! | O(1) |
| `comb.inv(n)` | 1/n for 1 ≤ n ≤ N | O(1) |
| `comb.catalan(n)` | n-th Catalan number (needs 2n ≤ N) | O(1) |
| `comb.stars_and_bars(n, k)` | ways to put n identical balls into k boxes (needs n + k − 1 ≤ N) | O(1) |
| `lucas(n, k, p)` | C(n, k) mod p for a **small prime** p and huge n, k (plain `long long`, no ModInt) | O(p · log_p n) |

**Requires:** `ModInt` (`05_math/modint/modint.cpp`).

### How to use it, step by step

1. `using mint = ModInt<1000000007>;`
2. Find the largest n you will plug into C (careful with `C(2n, n)` or `C(n + k − 1, ...)`), and create `Combinatorics<mint> comb(that bound)` once — not per test case.
3. Use `C`, `P` etc. in your formulas; they return `mint`.

### Worked example

*Problem:* for each test "n k" print C(n, k), the number of paths in an n × k grid from one corner to the opposite (C(n + k, n)), and the k-th Catalan number.

```example
// paste: modint, combinatorics
int main() {
    using mint = ModInt<1000000007>;
    Combinatorics<mint> comb(2000000);          // once, before the tests
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        cout << comb.C(n, k) << ' ' << comb.C(n + k, n) << ' ' << comb.catalan(k) << '\n';
    }
    cout << lucas(1000000000000LL, 3, 7) << '\n';
}
```

```input
3
5 2
10 0
3 5
```

```output
10 21 2
1 1 1
0 56 42
0
```

(C(3, 5) = 0 because you can't choose 5 of 3; the last line is C(10¹², 3) mod 7 via Lucas.)

### Gotchas

- N must be ≥ every n passed to `C`; going past it reads outside the arrays.
- The modulus must be a prime larger than N.
- `C(n, k)` with k > n returns 0 (convenient in inclusion–exclusion sums).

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
