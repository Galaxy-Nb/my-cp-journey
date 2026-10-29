---
title: Number theory toolkit
level: Specialist
summary: Modular power, extended gcd, inverses for any modulus, Chinese Remainder Theorem, Euler's phi, divisors, discrete log.
---
## Part 1 — Using it (black box)

```cpp
pow_mod(a, e, m);              // a^e mod m, any 64-bit m (uses __int128)
mul_mod(a, b, m);              // a*b mod m without overflow
auto [g, x, y] = ext_gcd(a, b);   // a*x + b*y = g = gcd(a, b)
inv_mod(a, m);                 // inverse of a mod m, -1 if gcd(a, m) != 1 (m need not be prime)
auto [x0, M] = crt({r1, r2}, {m1, m2});   // x ≡ r_i (mod m_i); answer x0 mod M=lcm; {-1,-1} if impossible
phi(n);                        // Euler's totient: count of 1..n coprime with n
divisors(n);  factorize(n);    // O(sqrt n)
discrete_log(a, b, m);         // smallest x >= 0 with a^x ≡ b (mod m), -1 if none
floor_div(a, b);  ceil_div(a, b);   // correct for negatives (C++ '/' truncates toward 0)
```

| Function | Time |
|---|---|
| `pow_mod`, `ext_gcd`, `inv_mod` | O(log) |
| `crt` (k equations) | O(k log) |
| `phi`, `divisors`, `factorize` | O(√n) |
| `discrete_log` | O(√m) (hash map) |

> **Gotchas.** For many factorisations of numbers ≤ 10⁷ use the sieve (O(log n) each). For n up to 10¹⁸ use Pollard's rho. `crt` handles non-coprime moduli but the lcm must fit in 64 bits.

## Part 2 — How it works inside

**Euclid.** gcd(a, b) = gcd(b, a mod b) — any common divisor of a and b also divides a mod b. Numbers shrink at least by half every two steps → O(log).

**Extended Euclid.** Track, alongside each remainder, how to write it as `a·x + b·y`. The last non-zero remainder is the gcd, with its x, y. If gcd(a, m) = 1 then `a·x ≡ 1 (mod m)`: x is the inverse.

**CRT, merging two congruences.** Current solution x mod M; new condition r mod m. We need x + M·k ≡ r (mod m), i.e. M·k ≡ r − x (mod m). Solvable iff g = gcd(M, m) divides r − x; then k = ((r − x)/g) · (M/g)⁻¹ mod (m/g). The merged solution is x + M·k modulo lcm(M, m). Repeat for every equation.

**Euler's phi.** φ(n) = n · Π (1 − 1/p) over primes p dividing n. Compute by trial-dividing primes up to √n; whatever remains > 1 is one last prime.

**Divisors in √n.** Divisors come in pairs d and n/d with d ≤ √n.

**Baby-step giant-step (discrete log).** Write x = n·p − q with n ≈ √m. Then aˣ = b ⇔ a^(np) = b·a^q. Store all `a^(np)` ("giant steps") in a hash map, then try every `b·a^q` ("baby steps") for q = 0..n — a meet-in-the-middle in O(√m). The prefix loop first removes common factors of a and m so the remaining case is coprime.

## Practice problems

- [CF 7C — Line](https://codeforces.com/problemset/problem/7/C) — extended Euclid for Ax + By = −C.
- [CF 687B — Remainders Game](https://codeforces.com/problemset/problem/687/B) — CRT/lcm reasoning.
- [CF 1458A — Row GCD](https://codeforces.com/problemset/problem/1458/A) — gcd(a + x, b + x) = gcd(a + x, b − a).
