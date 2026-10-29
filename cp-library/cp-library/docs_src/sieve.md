---
title: Sieve (linear sieve, smallest prime factor)
level: Pupil
summary: All primes up to N, smallest prime factors, φ and Möbius for every number in O(N); factorise any x ≤ N in O(log x).
---
## Part 1 — Using it (black box)

**In one line:** in O(N) time, finds every prime up to N and the smallest prime factor of every number, so each later factorisation takes only O(log x).

### When to use it

Whenever a problem involves primes or factorisations of **many** numbers up to ~10⁷:

- list primes, count primes up to N, test many numbers for primality;
- factorise every array element (values ≤ 10⁷) quickly — gcd tricks, "group numbers by prime factors", number of divisors;
- precomputed **Euler's φ** for all numbers (count coprime pairs, sums over gcds);
- precomputed **Möbius μ** for inclusion–exclusion ("count pairs with gcd = 1": Σ μ(d)·C(cnt[d], 2));
- primes in a window [L, R] with R up to 10¹² (`segmented_sieve`).

**Signals in the statement:** values ≤ 10⁶–10⁷, "prime", "divisor", "coprime", "gcd equals 1", many queries about factorisations.

**Use something else when:** one or two numbers up to 10¹² → trial division (`number_theory`); numbers up to 10¹⁸ → Pollard's rho.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `Sieve sv(N)` | precompute everything for 0..N | O(N); ~0.25 s and ~160 MB for N = 10⁷ |
| `sv.is_prime(x)` | x is prime (0 ≤ x ≤ N) | O(1) |
| `sv.primes` | `vector<int>` of all primes ≤ N, increasing | |
| `sv.spf[x]` | smallest prime factor of x (x ≥ 2) | O(1) |
| `sv.factorize(x)` | `vector<pair<prime, exponent>>`, increasing primes | O(log x) |
| `sv.divisors(x)` | sorted divisors of x | O(d(x) log d(x)) |
| `sv.phi[x]`, `sv.mu[x]` | Euler's totient and Möbius function | O(1) |
| `segmented_sieve(L, R)` | `vector<long long>` of primes in [L, R] (R ≤ ~10¹², R − L ≤ ~10⁷) | O((R − L) log log R + √R) |

### How to use it, step by step

1. Find the largest value you need to factorise → N.
2. Build `Sieve sv(N)` **once** (not per test case).
3. Use `factorize` / `divisors` / `spf` / `phi` / `mu` in your loops.

### Worked example

*Problem:* print the number of primes ≤ 100, the factorisation of 84, the divisors of 12, φ(10) and μ(30), and the primes between 100 and 130.

```example
// paste: sieve
int main() {
    Sieve sv(100);
    cout << sv.primes.size() << '\n';
    for (auto [p, e] : sv.factorize(84)) cout << p << '^' << e << ' ';
    cout << '\n';
    for (int d : sv.divisors(12)) cout << d << ' ';
    cout << '\n' << sv.phi[10] << ' ' << sv.mu[30] << '\n';
    for (long long p : segmented_sieve(100, 130)) cout << p << ' ';
    cout << '\n';
}
```

```input
```

```output
25
2^2 3^1 7^1
1 2 3 4 6 12
4 -1
101 103 107 109 113 127
```

### Gotchas

- Memory: four `int` arrays of size N + 1. For N = 10⁷ that's 160 MB — check the limit; if you only need `spf`, delete the `phi`/`mu` arrays.
- `factorize(1)` returns an empty list; `spf[0]` and `spf[1]` are 0.
- Build once, outside the test-case loop.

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
