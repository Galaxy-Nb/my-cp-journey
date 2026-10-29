---
title: Modular arithmetic (ModInt)
level: Pupil
summary: A number type that automatically stays "mod p" — write normal formulas and never forget a % again.
---
## Part 1 — Using it (black box)

**When to use.** "Print the answer modulo 10⁹+7 / 998244353" — i.e. almost every counting problem.

```cpp
using mint = ModInt<998244353>;     // or ModInt<1000000007>
mint a = 5, b = -3;                 // negative values are fine
mint c = a * b + a / b - 1;         // + - * / all work; division needs a PRIME modulus
c.pow(1000000000000LL);  c.inv();  c.val();
cin >> a;  cout << c << '\n';

DynamicModInt::set_mod(m);          // modulus known only at runtime (from input)
DynamicModInt x = 7;  x.inv();      // inverse via extended Euclid: works for any m if gcd(x, m) = 1
```

| Operation | Time |
|---|---|
| `+ − *` | O(1) |
| `/`, `inv` | O(log MOD) |
| `pow(e)` | O(log e) |

> **Gotchas.** `mint(a) / mint(b)` is only meaningful if `b` is not a multiple of the (prime) modulus. Read big inputs as `long long` before converting. For ModInt, `==` compares residues, so `mint(p) == mint(0)`.

## Part 2 — How it works inside

**Storage.** The value is kept in `[0, MOD)` as an `unsigned`. Addition: add, subtract MOD once if needed (no slow `%`). Multiplication: multiply in 64 bits (the product of two values < 2³⁰ fits easily) and take `%`.

**Division = multiplying by an inverse.** We need `b⁻¹` with `b · b⁻¹ ≡ 1 (mod p)`. **Fermat's little theorem**: for prime p and b not divisible by p, `b^(p−1) ≡ 1`, so `b^(p−2)` is the inverse.

**Fast power (binary exponentiation).** To compute bᵉ, look at e in binary. `b¹³ = b⁸ · b⁴ · b¹`. Square b repeatedly (b, b², b⁴, b⁸…) and multiply the ones where e has a 1-bit: O(log e) multiplications instead of e.

**Runtime modulus.** `DynamicModInt` keeps the modulus in a static variable. Its inverse uses the extended Euclidean algorithm (finds x with b·x + m·y = 1), which works even when m isn't prime, as long as gcd(b, m) = 1.

**Why templates.** `ModInt<P>` is a different type for each P, so the compiler turns `% MOD` into fast multiplications with a constant, and you can't accidentally mix numbers from different moduli.

## Practice problems

- [CF 1279D — Santa's Bot](https://codeforces.com/problemset/problem/1279/D) — probabilities as fractions mod p.
- [CF 300C — Beautiful Numbers](https://codeforces.com/problemset/problem/300/C) — factorials and inverses.
- [CF 1084C — The Fair Nut and String](https://codeforces.com/problemset/problem/1084/C) — product of (count + 1) mod p.
