---
title: Digit DP
level: Expert
summary: Count numbers in [0, N] (N up to 10¹⁸ or a 10⁵-digit string) whose digits satisfy a rule, by describing the rule as a small state machine.
---
## Part 1 — Using it (black box)

**In one line:** counts the numbers in [0, N] (N can have 18 or even 10⁵ digits) whose digits satisfy a rule — you only describe the rule as a small state machine.

### When to use it

"How many numbers between L and R have property P?", where L, R are up to 10¹⁸ (so you can't loop) and P can be checked by reading the digits left to right while remembering a small amount of information:

- digit sum is divisible by k (state: sum mod k);
- at most 3 non-zero digits (state: count so far);
- no two equal adjacent digits (state: last digit);
- the number is divisible by m (state: value mod m);
- contains the digit 7 / the pattern "13" (state: flag / how much of the pattern matched).

**Signals in the statement:** "count numbers in [L, R] such that their digits…", L, R up to 10¹⁸, answer counts (possibly modulo p).

### Interface

```cpp
T count = digit_dp<T>(N, S, init_state, step, accept);
```

| Parameter | Meaning |
|---|---|
| `T` | count type: `long long` or `ModInt` |
| `N` | upper bound as a **decimal string**, e.g. `to_string(R)` |
| `S` | number of states; states are integers `0..S−1` |
| `init_state` | the state before reading any digit |
| `step(state, digit, started) -> int` | the state after appending `digit` (0..9), or **−1** to reject the number. Called only once the number has started (leading zeros are skipped automatically) |
| `accept(state, started) -> bool` | should a finished number with this state be counted? `started == false` only for the number 0 |
| **returns** | how many x in [0, N] are accepted |

Helper: `decrement_string(s)` returns s − 1 as a string ("1000" → "999", "0" → "−1").

Time: O(len(N) · S · 10).

**Range [L, R]:** `f(R) − f(L − 1)`, where f(x) = `digit_dp(x, …)` and f("−1") = 0.

### How to use it, step by step

1. Design the state: what must you remember about the digits read so far to decide the rule? Number the possibilities 0..S−1 (combine several pieces as `a * B + b`).
2. Write `step` (or return −1 to forbid a digit) and `accept`.
3. Call for R and for L − 1, subtract.

### Worked example

*Problem:* count numbers in [L, R] whose digit sum is divisible by 3, and numbers in [L, R] with no two equal adjacent digits.

```example
// paste: digit_dp
int main() {
    long long L, R;
    cin >> L >> R;
    auto sum_div3 = [&](const string& x) -> long long {
        if (x == "-1") return 0;
        return digit_dp<long long>(x, 3, 0,
            [](int s, int d, bool) { return (s + d) % 3; },
            [](int s, bool) { return s == 0; });
    };
    auto no_equal_adjacent = [&](const string& x) -> long long {
        if (x == "-1") return 0;
        return digit_dp<long long>(x, 11, 0,                    // state = last digit + 1, 0 = none yet
            [](int s, int d, bool) { return s == d + 1 ? -1 : d + 1; },
            [](int, bool) { return true; });
    };
    string r = to_string(R), lm1 = decrement_string(to_string(L));
    cout << sum_div3(r) - sum_div3(lm1) << ' ' << no_equal_adjacent(r) - no_equal_adjacent(lm1) << '\n';
}
```

```input
10 120
```

```output
37 91
```

(Checked by brute force over 10..120: 37 numbers have digit sum divisible by 3; 91 have no two equal neighbouring digits — the 20 excluded ones are 11, 22, …, 99, then 100, and 110–119.)

### Gotchas

- 0 counts as a number in [0, N]: with `started == false`, `accept` decides whether it's included (here digit sum 0 is divisible by 3).
- States must stay in `0..S−1`; returning a bigger value corrupts memory.
- For counts modulo p, use `T = ModInt<p>`.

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
