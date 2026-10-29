---
title: Bit manipulation
level: Pupil
summary: Reading, setting and iterating bits; submask enumeration; the handful of tricks that keep coming back.
---
## Part 1 — Using it (black box)

| Function | Meaning | Example |
|---|---|---|
| `bit_popcount(x)` | number of 1-bits | 13 = 1101₂ → 3 |
| `top_bit(x)` | index of the highest 1 (⌊log₂ x⌋), −1 for 0 | 13 → 3 |
| `low_bit(x)` | index of the lowest 1, −1 for 0 | 12 = 1100₂ → 2 |
| `has_bit(x, i)`, `set_bit`, `clear_bit`, `flip_bit` | single bit ops | |
| `lowest_one(x)` | value of the lowest set bit, `x & -x` | 12 → 4 |
| `is_pow2(x)`, `ceil_pow2(x)` | power of two checks | 17 → 32 |
| `submasks(mask)` | all submasks, largest first | 101₂ → 101,100,001,000 |
| `next_same_popcount(x)` | next number with the same count of 1s | 0111 → 1011 |
| `xor_upto(n)` | 0 ^ 1 ^ … ^ n in O(1) | |

Everything is O(1) except `submasks` (O(number of submasks)). Over all masks of n bits, enumerating every submask costs O(3ⁿ) in total.

> **Gotchas.** `1 << 40` overflows an `int` — write `1LL << 40`. Operator precedence: `x & 1 == 0` means `x & (1 == 0)`; always bracket: `(x & 1) == 0`.

## Part 2 — How it works inside

**Bits as sets.** A number with n bits can represent a subset of n items: bit i = 1 means "item i is in". Then `a | b` is union, `a & b` intersection, `a ^ b` symmetric difference, `a & ~b` difference.

**`x & -x`.** In two's complement, `-x = ~x + 1`. Flipping all bits turns the trailing zeros into ones and the lowest 1 into a 0; adding 1 ripples back exactly to that position. So `x` and `-x` share only the lowest set bit. (This is also the heart of the Fenwick tree.)

**`x & (x − 1)`** removes the lowest set bit (subtracting 1 turns `…1000` into `…0111`). So `x & (x−1) == 0` means "at most one bit set" — the power-of-two test.

**Submask loop.** `s = (s − 1) & mask` steps to the next smaller submask: subtracting 1 lowers the number, and `& mask` throws away bits not allowed. It visits every submask exactly once, ending at 0.

**Why 3ⁿ.** For every element, across all (mask, submask) pairs it is either in neither, in the mask only, or in both: 3 choices per element → 3ⁿ pairs.

**`__builtin` functions** compile to single CPU instructions (`popcnt`, `lzcnt`, `tzcnt`). They are undefined for x = 0, which is why the wrappers check for 0.

## Practice problems

- [CF 1097B — Petr and a Combination Lock](https://codeforces.com/problemset/problem/1097/B) — iterate all 2ⁿ sign choices.
- [CF 1527A — And Then There Were K](https://codeforces.com/problemset/problem/1527/A) — answer is 2^(top_bit) − 1.
- [CF 1362C — Johnny and Another Rating Drop](https://codeforces.com/problemset/problem/1362/C) — sum of popcounts of consecutive differences.
