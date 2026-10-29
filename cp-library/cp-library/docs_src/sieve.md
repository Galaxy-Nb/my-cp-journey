---
title: Sieve (linear sieve, smallest prime factor)
level: Pupil
summary: All primes up to N, smallest prime factors, φ and Möbius for every number in O(N); factorise any x ≤ N in O(log x).
---
## Part 1 — Using it (black box)

```cpp
Sieve sv(10000000);            // N = 1e7 takes ~0.25 s and ~160 MB (4 int arrays)
sv.is_prime(x);  sv.primes;    // primes in increasing order
sv.spf[x];                     // smallest prime factor
sv.factorize(x);               // {(p, e)} in O(log x)
sv.divisors(x);                // sorted divisors
sv.phi[x];  sv.mu[x];          // Euler phi, Möbius function
auto ps = segmented_sieve(L, R);   // primes in [L, R]; R up to ~1e12, R - L up to ~1e7
```

| Operation | Time |
|---|---|
| construction | O(N) |
| `factorize` | O(log x) |
| `segmented_sieve(L, R)` | O((R − L) log log R + √R) |

> **Gotcha.** Memory: four `int` arrays of size N. If you only need primality up to 10⁸, use a `vector<bool>` Eratosthenes instead.

## Part 2 — How it works inside

**Eratosthenes (the classic).** Write all numbers, then for each prime p cross out 2p, 3p, … The numbers never crossed out are prime. Some numbers get crossed out several times (12 by 2 and by 3), giving O(N log log N).

**Linear sieve.** Make sure every composite is crossed out **exactly once — by its smallest prime factor**. For each i (prime or not) and each prime p ≤ spf[i], mark `i·p` with `spf = p`. Stopping at `p > spf[i]` is the key: for larger p the smallest factor of i·p would be spf[i], not p, and that number will be crossed out later from a different i. So each number is written once → O(N).

**φ and μ on the fly.** These are *multiplicative*: knowing the value at i lets us compute it at i·p:
- if p divides i (p = spf[i]): φ(i·p) = φ(i)·p, μ(i·p) = 0 (a square factor appears);
- otherwise: φ(i·p) = φ(i)·(p−1), μ(i·p) = −μ(i).

**Factorising with spf.** Divide x by spf[x] repeatedly; each division at least halves x → O(log x).

**Segmented sieve.** Primes ≤ √R are enough to cross out every composite in [L, R]. Sieve those small primes, then mark their multiples inside the window only.

## Practice problems

- [CF 230B — T-primes](https://codeforces.com/problemset/problem/230/B) — x has 3 divisors ⇔ x = p², p prime.
- [CF 1366D — Two Divisors](https://codeforces.com/problemset/problem/1366/D) — split x using its smallest prime factor.
- [CF 26A — Almost Prime](https://codeforces.com/problemset/problem/26/A) — count distinct prime factors.
