---
title: Miller-Rabin & Pollard's rho (64-bit factorisation)
level: Grandmaster
summary: Test primality of numbers up to 1.8·10¹⁹ deterministically and factorise them in about n^(1/4) steps.
---
## Part 1 — Using it (black box)

**When to use.** Numbers up to 10¹⁸ (too big for √n trial division, which would be 10⁹ steps): is it prime? what are its factors / divisors?

```cpp
is_prime_u64(n);          // deterministic for all n < 2^64
factor_u64(n);            // sorted primes with repetition: 360 -> {2,2,2,3,3,5}
factor_pairs(n);          // {(2,3), (3,2), (5,1)}
```

| Function | Time |
|---|---|
| `is_prime_u64` | ~ 7 modular exponentiations (≈ 500 multiplications) |
| `factor_u64` | expected O(n^(1/4)) — about 0.03 ms for n ≈ 10¹⁸ |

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
