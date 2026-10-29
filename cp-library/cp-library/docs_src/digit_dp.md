---
title: Digit DP
level: Expert
summary: Count numbers in [0, N] (N up to 10¹⁸ or a 10⁵-digit string) whose digits satisfy a rule, by describing the rule as a small state machine.
---
## Part 1 — Using it (black box)

**When to use.** "How many numbers between L and R have property P", where P can be checked by reading digits left to right while remembering a little: digit sum mod k, last digit, count of non-zero digits, whether some digit appeared, remainder mod m…

You describe the rule as a state machine with S states:

| Piece | Meaning |
|---|---|
| `init_state` | state before any digit |
| `step(state, digit, started)` | next state after appending `digit`, or −1 to reject the number |
| `accept(state, started)` | does a finished number with this state count? |

Leading zeros are skipped automatically (`step` is only called once the number has started; `started` is false for the number 0 itself).

```cpp
// numbers in [0, N] whose digit sum is divisible by k
long long c = digit_dp<long long>(to_string(N), k, 0,
    [&](int s, int d, bool) { return (s + d) % k; },
    [&](int s, bool) { return s == 0; });

// numbers with no two equal adjacent digits: state = last digit + 1
digit_dp<long long>(N, 11, 0, [&](int s, int d, bool) { return s == d + 1 ? -1 : d + 1; },
                    [&](int, bool) { return true; });

// range [L, R]:
auto f = [&](const string& x) { return x == "-1" ? 0LL : digit_dp<long long>(x, ...); };
long long ans = f(R) - f(decrement_string(L));
```

| | Time |
|---|---|
| `digit_dp` | O(len · S · 10) |

> **Gotchas.** Use `T = ModInt` when the count is asked modulo something. States must be numbered 0..S−1 — encode tuples, e.g. `state = rem * 2 + flag`.

## Part 2 — How it works inside

**Brute force** would check every number up to N. Instead, count *digit strings* of length |N| (with leading zeros) that are ≤ N.

**The "tight" idea.** Reading the digits of a candidate x from the left, compare with N. As long as x's prefix equals N's prefix, x is *tight*: the next digit can't exceed N's digit. As soon as some digit is smaller, x is *loose* — already below N, all later digits are free (0..9).

There is exactly one tight prefix at each length (N's own prefix), so the code tracks:

- `loose[state][started]` = how many loose prefixes of the current length are in each state;
- the single tight path's state (or "dead" if the rule rejected it).

At each position, every loose prefix branches into 10 digits; the tight path branches into the digits below N's digit (which become loose) and continues tight with N's own digit. At the end, sum the accepted states, plus the tight path itself (that is the number N).

**Why it's fast.** Numbers with the same length, state and started flag behave identically from now on, so we only need their *count* — len · S · 2 counters instead of N numbers.

## Practice problems

- [CF 1036C — Classy Numbers](https://codeforces.com/problemset/problem/1036/C) — at most 3 non-zero digits (state = count).
- [CF 628D — Magic Numbers](https://codeforces.com/problemset/problem/628/D) — digit d exactly on even positions, number divisible by m.
- [CF 55D — Beautiful numbers](https://codeforces.com/problemset/problem/55/D) — divisible by all its digits: state = (value mod 2520, lcm of digits).
