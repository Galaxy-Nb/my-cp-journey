---
title: Miller-Rabin & Pollard's rho (64-bit factorisation)
level: Grandmaster
summary: Test primality of numbers up to 1.8·10¹⁹ deterministically and factorise them in about n^(1/4) steps.
---
## Part 1 — Using it (black box)

**In one line:** tells whether a number up to 1.8·10¹⁹ is prime (deterministically) and splits it into prime factors in a fraction of a millisecond.

### When to use it

Trial division up to √n needs 10⁹ steps for n ≈ 10¹⁸ — far too slow. These two algorithms handle 64-bit numbers:

- **Miller-Rabin** — "is n prime?" with 7 fixed checks that are proven correct for every n < 2⁶⁴;
- **Pollard's rho** — finds a factor of a composite n in about n^(1/4) steps, applied recursively to get the full factorisation.

Uses: number of divisors of a 10¹⁸ number, "is this huge number prime", randomised gcd tricks (factor a few random candidates, try each prime), totients of huge numbers, primitive roots of big moduli.

**Signals in the statement:** n up to 10¹⁸ with "prime", "divisors", "factorise"; only a few hundred numbers (each factorisation takes ~0.03 ms but with a noticeable constant).

**Use something else when:** numbers ≤ 10⁷ → sieve; ≤ 10¹² and only a few → trial division (`number_theory::factorize`).

### Interface

| Call | Returns | Time |
|---|---|---|
| `is_prime_u64(n)` | `bool`, exact for all `unsigned long long` n | ~7 modular exponentiations |
| `factor_u64(n)` | sorted `vector<unsigned long long>` of prime factors **with repetition** (`factor_u64(12) = {2, 2, 3}`); empty for n = 1 | expected O(n^(1/4)) |
| `factor_pairs(n)` | `vector<pair<prime, exponent>>` (`12 → {(2,2), (3,1)}`) | same |

### How to use it, step by step

1. Paste `miller_rabin_pollard.cpp`.
2. Read the number as `unsigned long long` (or `long long` if ≤ 9·10¹⁸).
3. Call `factor_pairs(n)`; the number of divisors is Π (eᵢ + 1), their sum Π (pᵢ^(eᵢ+1) − 1)/(pᵢ − 1).

### Worked example

*Problem:* for each number print whether it is prime, its factorisation and its number of divisors.

```example
// paste: miller_rabin_pollard
int main() {
    int t;
    cin >> t;
    while (t--) {
        unsigned long long n;
        cin >> n;
        cout << (is_prime_u64(n) ? "prime" : "composite") << " :";
        unsigned long long divisors = 1;
        for (auto [p, e] : factor_pairs(n)) {
            cout << ' ' << p << '^' << e;
            divisors *= e + 1;
        }
        cout << " | divisors " << divisors << '\n';
    }
}
```

```input
4
1000000007
600851475143
1000000000000000000
999999999999999989
```

```output
prime : 1000000007^1 | divisors 2
composite : 71^1 839^1 1471^1 6857^1 | divisors 16
composite : 2^18 5^18 | divisors 361
prime : 999999999999999989^1 | divisors 2
```

### Gotchas

- Pollard's rho is randomised; the seed is fixed, so results are reproducible, and hacking it is impractical.
- Each factorisation of a ~10¹⁸ number with two large prime factors costs ~10⁴–10⁵ multiplications — fine for 100s of numbers, not for 10⁶ of them.
- n = 0 and n = 1 are neither prime nor factorisable (`factor_u64(1)` is empty).

## Part 2 — How it works inside

**Fermat test idea.** For prime p, a^(p−1) ≡ 1 (mod p). If it fails for some a, n is composite. Some composites fool it (Carmichael numbers), so Miller-Rabin uses a stronger version.

**Miller-Rabin.** Write n − 1 = d·2ˢ with d odd. For prime n, the sequence a^d, a^(2d), a^(4d), …, a^(n−1) must end at 1, and the first time it becomes 1 it must come from −1 (because x² ≡ 1 mod a prime means x ≡ ±1). If the sequence doesn't start at 1 and never hits −1, n is definitely composite. Testing the 7 specific bases {2, 325, 9375, 28178, 450775, 9780504, 1795265022} has been proven to catch **every** composite below 2⁶⁴ — so the test is deterministic.

**Pollard's rho.** Pick a pseudo-random sequence xᵢ₊₁ = xᵢ² + c (mod n). Suppose p is an unknown prime factor of n. Taken mod p, the sequence lives in only p values, so it must start repeating after about √p steps (birthday paradox) — its picture looks like the Greek letter ρ: a tail into a loop. When two values collide mod p, their difference is divisible by p, so `gcd(|x − y|, n)` reveals a factor. Since p ≤ √n, this takes about n^(1/4) steps.

**Brent's improvements** (used here): detect the cycle with doubling segment lengths instead of two pointers, and multiply 128 differences together before taking one gcd — far fewer slow gcd calls.

**Full factorisation.** If n is prime, done; otherwise find a factor d with rho and recurse on d and n/d. Small primes are stripped first by trial division.

**`__int128`.** Multiplying two 64-bit numbers mod n needs 128 bits temporarily; GCC's `unsigned __int128` handles that.

## Practice problems

- [CF 1033D — Divisors](https://codeforces.com/problemset/problem/1033/D) — numbers up to 2·10¹⁸ with 3–5 divisors.
- [CF 1305F — Kuroni and the Punishment](https://codeforces.com/problemset/problem/1305/F) — factor random candidates ≈ 10¹².
- [Library Checker — Factorize](https://judge.yosupo.jp/problem/factorize) — benchmark: 100 numbers up to 10¹⁸.
