---
title: Modular arithmetic (ModInt)
level: Pupil
summary: A number type that automatically stays "mod p" — write normal formulas and never forget a % again.
---
## Part 1 — Using it (black box)

**In one line:** a number type that automatically keeps every result "modulo p", so you can write normal formulas (including division) and never forget a `% MOD`.

### When to use it

Counting problems often have astronomically large answers (number of paths, arrangements, probabilities), so the statement asks for the answer **modulo** a prime, usually 10⁹ + 7 or 998244353. Doing `% MOD` by hand after every operation is error-prone (forgotten mods, negative results, overflow in `a * b`). `ModInt` does it for you, and also supports **division**, which is not obvious modulo p.

It is also the standard way to output **probabilities/expected values as fractions**: "print P · Q⁻¹ mod p" simply means compute the fraction with `ModInt` and print it.

**Signals in the statement:** "print the answer modulo 10⁹+7 / 998244353", "the answer can be represented as P/Q, print P·Q⁻¹ mod …".

**Use `DynamicModInt`** when the modulus comes from the input (it may even be non-prime, then division works only for numbers coprime to it).

### Interface

| Call | Meaning | Time |
|---|---|---|
| `using mint = ModInt<998244353>;` | choose the (prime) modulus at compile time | |
| `mint a = x;` | from any integer, also negative or ≥ MOD (`mint(-1)` = MOD − 1) | O(1) |
| `a + b`, `a - b`, `a * b`, `a / b`, `-a`, `+=`, `-=`, `*=`, `/=`, `==`, `!=` | modular arithmetic; division requires b ≢ 0 | O(1); `/` is O(log MOD) |
| `a.pow(e)` | aᵉ for `long long` e (negative e = inverse power) | O(log e) |
| `a.inv()` | 1 / a | O(log MOD) |
| `a.val()` | the value in `[0, MOD)` as an `unsigned` | O(1) |
| `cin >> a`, `cout << a` | read / print | |
| `DynamicModInt::set_mod(m)` | set the runtime modulus (before creating values) | |
| `DynamicModInt x = 5;` | same interface as `ModInt` | |

### How to use it, step by step

1. `using mint = ModInt<1000000007>;` (exactly the modulus from the statement).
2. Declare your DP arrays / answers as `mint` instead of `long long`.
3. Write formulas normally. For fractions, `mint(p) / mint(q)`.
4. Print with `cout << ans` (or `ans.val()`).

### Worked example

*Problem:* print (a + b) · c, then a / b, then 2¹⁰⁰⁰, then the probability of getting exactly 1 head in 3 fair coin tosses (3/8), all modulo 10⁹ + 7.

```example
// paste: modint
int main() {
    using mint = ModInt<1000000007>;
    long long a, b, c;
    cin >> a >> b >> c;
    mint A = a, B = b, C = c;
    cout << (A + B) * C << '\n';
    cout << A / B << '\n';                       // the x with x * b ≡ a (mod p)
    cout << mint(2).pow(1000) << '\n';
    mint prob = mint(3) / mint(8);
    cout << prob << ' ' << (prob * 8).val() << '\n';   // multiplying back gives 3
    DynamicModInt::set_mod(10);
    DynamicModInt x = 7;
    cout << x * x << ' ' << x.inv() << '\n';     // 49 mod 10 = 9, 7*3 = 21 ≡ 1
}
```

```input
1000000006 3 5
```

```output
10
666666671
688423210
375000003 3
9 3
```

(1000000006 ≡ −1, so a / b is the inverse of −3: indeed 666666671 · 3 ≡ −1. The fraction 3/8 is stored as 375000003, and multiplying it by 8 gives back 3.)

### Gotchas

- `mint(a) / mint(0)` is meaningless (no inverse); with a prime modulus everything else is fine.
- Comparisons like `<` are not defined on purpose — residues have no meaningful order.
- To get the value as a normal integer (e.g. for an index), use `.val()`.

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
