---
title: Bit manipulation
level: Pupil
summary: Reading, setting and iterating bits; submask enumeration; the handful of tricks that keep coming back.
---
## Part 1 — Using it (black box)

**In one line:** small functions for reading and changing individual bits, plus the standard tricks (submasks, powers of two, popcount).

### When to use it

Bits appear in two very different ways:

1. **Bitwise operations are part of the problem** — XOR, AND, OR of numbers. Think about each bit separately; the answer often comes from the highest bit (`top_bit`) or from counting set bits (`bit_popcount`).
2. **A number represents a set** — with n ≤ 20 items, an integer `mask` stores "which items are chosen" (bit i = 1 means item i is chosen). Then iterating over all `mask` from 0 to 2ⁿ − 1 is iterating over all subsets — the basis of bitmask DP and brute force over subsets.

**Signals in the statement:** "xor / and / or", "power of two", "n ≤ 20", "choose a subset", "binary representation".

### Interface

`T` is any integer type (`int`, `long long`, unsigned…). Bit positions count from 0 (the lowest bit).

| Call | Returns | Example |
|---|---|---|
| `bit_popcount(x)` | number of 1-bits | 13 = 1101₂ → 3 |
| `top_bit(x)` | position of the highest 1-bit = ⌊log₂ x⌋; −1 for 0 | 13 → 3, 1 → 0 |
| `low_bit(x)` | position of the lowest 1-bit; −1 for 0 | 12 = 1100₂ → 2 |
| `has_bit(x, i)` | is bit i set? | (5, 2) → true |
| `set_bit(x, i)` / `clear_bit(x, i)` / `flip_bit(x, i)` | x with bit i set / cleared / toggled | (5, 1) → 7 / 5 / 7 |
| `lowest_one(x)` | value of the lowest set bit, `x & −x` | 12 → 4 |
| `is_pow2(x)` | x > 0 and exactly one bit set | 64 → true |
| `ceil_pow2(x)` | smallest power of two ≥ x | 17 → 32 |
| `submasks(mask)` | `vector<int>` of all submasks, largest first, ending with 0 | 101₂ → {5, 4, 1, 0} |
| `next_same_popcount(x)` | next bigger number with the same number of 1s (x > 0) | 0111₂ → 1011₂ |
| `xor_upto(n)` | 0 ⊕ 1 ⊕ … ⊕ n | 5 → 1 |

All O(1) except `submasks` (O(number of submasks)).

### How to use it, step by step

1. Paste `bit_manipulation.cpp`.
2. For subset brute force: `for (int mask = 0; mask < (1 << n); mask++)`, and inside, `has_bit(mask, i)` tells whether item i is chosen.
3. For "go through all submasks of a mask" in a hot loop, write it inline: `for (int s = mask; ; s = (s − 1) & mask) { …; if (s == 0) break; }` (that's what `submasks` does).

### Worked example

*Problem:* n numbers; choose a subset whose sum is exactly S (n ≤ 20). Print how many subsets work, and the popcount and highest bit of S.

```example
// paste: bit_manipulation
int main() {
    int n;
    long long S;
    cin >> n >> S;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    int ways = 0;
    for (int mask = 0; mask < (1 << n); mask++) {     // every subset
        long long sum = 0;
        for (int i = 0; i < n; i++)
            if (has_bit(mask, i)) sum += a[i];
        if (sum == S) ways++;
    }
    cout << ways << ' ' << bit_popcount(S) << ' ' << top_bit(S) << '\n';
    cout << submasks(0b110).size() << ' ' << ceil_pow2(5) << ' ' << xor_upto(6) << '\n';
}
```

```input
4 6
1 2 3 5
```

```output
2 2 2
4 8 7
```

(Subsets with sum 6: {1, 2, 3} and {1, 5}. 6 = 110₂ has 2 set bits, highest at position 2.)

### Gotchas

- `1 << 40` overflows `int`: write `1LL << 40`.
- Precedence: `x & 1 == 0` means `x & (1 == 0)`. Always use brackets: `(x & 1) == 0`.
- `__builtin_clz(0)` is undefined; these wrappers return −1 for 0 instead.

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
