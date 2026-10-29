---
title: Number theory toolkit
level: Specialist
summary: Modular power, extended gcd, inverses for any modulus, Chinese Remainder Theorem, Euler's phi, divisors, discrete log.
---
## Part 1 — Using it (black box)

**In one line:** the everyday number-theory functions — modular power for 64-bit moduli, extended gcd, inverses for any modulus, Chinese Remainder Theorem, Euler's φ, divisors, factorisation, discrete logarithm, correct floor/ceil division.

### When to use it

| Question | Function |
|---|---|
| aᵉ mod m with m up to 10¹⁸ (where `a * b` overflows `long long`) | `pow_mod`, `mul_mod` |
| solve a·x + b·y = c in integers (lines, jugs, steps of two sizes) | `ext_gcd` |
| inverse of a mod m when m is **not** prime | `inv_mod` |
| x ≡ r₁ (mod m₁), x ≡ r₂ (mod m₂), … — find x (calendars, periodic events) | `crt` |
| how many numbers in 1..n are coprime with n; exponent reduction aᵉ ≡ a^(e mod φ(m)) | `phi` |
| list all divisors / prime factors of n ≤ 10¹² | `divisors`, `factorize` |
| smallest x with aˣ ≡ b (mod m) | `discrete_log` |
| ⌊a/b⌋ and ⌈a/b⌉ when a or b may be negative (C++ `/` rounds toward 0!) | `floor_div`, `ceil_div` |

**Signals in the statement:** gcd/lcm, "find integers x, y", remainders, periodicity, modulus not prime, "exponent tower", negative numbers divided by something.

**Use something else when:** you need factorisations of **many** numbers ≤ 10⁷ → sieve (O(log n) each); numbers up to 10¹⁸ → Pollard's rho.

### Interface

| Call | Returns | Time |
|---|---|---|
| `mul_mod(a, b, m)` | a·b mod m without overflow (uses `__int128`) | O(1) |
| `pow_mod(a, e, m)` | aᵉ mod m (a may be negative, e ≥ 0) | O(log e) |
| `auto [g, x, y] = ext_gcd(a, b)` | g = gcd(a, b) and x, y with a·x + b·y = g | O(log) |
| `inv_mod(a, m)` | a⁻¹ mod m in [0, m), or **−1** if gcd(a, m) ≠ 1 | O(log m) |
| `auto [x, M] = crt(r, m)` | `r`, `m` are vectors; x is the smallest non-negative solution and M = lcm of all mᵢ; **{−1, −1}** if no solution. Moduli need not be coprime | O(k log) |
| `phi(n)` | Euler's totient | O(√n) |
| `divisors(n)` | sorted `vector<long long>` of all divisors | O(√n) |
| `factorize(n)` | `vector<pair<prime, exponent>>` | O(√n) |
| `discrete_log(a, b, m)` | smallest x ≥ 0 with aˣ ≡ b (mod m), or −1 (any m, not necessarily prime) | O(√m) |
| `floor_div(a, b)`, `ceil_div(a, b)` | mathematically correct ⌊a/b⌋, ⌈a/b⌉ | O(1) |

### How to use it, step by step

1. Paste `number_theory.cpp`; all functions work on `long long`.
2. For a·x + b·y = c: solvable iff g = gcd(a, b) divides c; then multiply the `ext_gcd` x, y by c/g. All solutions: x + k·(b/g), y − k·(a/g).
3. For CRT, collect remainders and moduli into two vectors and call `crt` once.

### Worked example

*Problem:* demonstrate each function: solve 12x + 42y = 6, inverses, a system of congruences, φ, divisors, a discrete log, and negative division.

```example
// paste: number_theory
int main() {
    auto [g, x, y] = ext_gcd(12, 42);
    cout << g << ' ' << 12 * x + 42 * y << '\n';            // gcd and the check a*x + b*y
    cout << inv_mod(3, 10) << ' ' << inv_mod(4, 10) << '\n';  // 3*7 = 21 ≡ 1; 4 has no inverse mod 10
    auto [r, M] = crt({2, 3, 2}, {3, 5, 7});
    cout << r << ' ' << M << '\n';                          // x ≡ 2 (3), 3 (5), 2 (7)
    auto [r2, M2] = crt({1, 2}, {4, 6});
    cout << r2 << ' ' << M2 << '\n';                        // odd and even at once: impossible
    cout << phi(36) << " :";
    for (long long d : divisors(36)) cout << ' ' << d;
    cout << '\n' << discrete_log(2, 3, 11) << '\n';         // 2^8 = 256 ≡ 3 (mod 11)
    cout << floor_div(-7, 2) << ' ' << ceil_div(-7, 2) << ' ' << (-7 / 2) << '\n';
    cout << pow_mod(2, 1000000000000000000LL, 1000000000000000003LL) << '\n';
}
```

```input
```

```output
6 6
7 -1
23 105
-1 -1
12 : 1 2 3 4 6 9 12 18 36
8
-4 -3 -3
250000000000000001
```

### Gotchas

- C++ `-7 / 2 == -3` and `-7 % 2 == -1`: use `floor_div`, and `((a % m) + m) % m` for a non-negative remainder.
- `crt` needs lcm(m₁, …) to fit in `long long` (≤ 9·10¹⁸).
- `phi`, `divisors`, `factorize` are O(√n): fine for one n ≤ 10¹², too slow for 10⁵ numbers of that size.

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
