---
title: Binary search on the answer
level: Newbie
summary: Find the boundary of a yes/no question that flips only once — in O(log range) checks.
---
## Part 1 — Using it (black box)

**When to use.** You have a yes/no question `pred(x)` that is **monotone**: all *false* up to some point, then all *true* (like "can we finish the job in x days?" — if 5 days work, 6 days work too). You want the first `x` where it becomes true.

```cpp
// smallest x in [lo, hi) with pred(x) true, or hi if none
long long x = first_true(0LL, (long long)2e18, [&](long long x) { return can_do(x); });
// largest x in [lo, hi) with pred(x) true (pred is true ... true false ... false), or lo-1 if none
int y = last_true(0, n, [&](int x) { return ok(x); });
// real numbers: boundary between false and true on [lo, hi]
double r = first_true_real(0.0, 1e9, [&](double x) { return f(x) >= target; });
```

| Function | Returns | Checks of `pred` |
|---|---|---|
| `first_true(lo, hi, pred)` | first true in `[lo, hi)`, else `hi` | ⌈log₂(hi−lo)⌉ |
| `last_true(lo, hi, pred)` | last true in `[lo, hi)`, else `lo − 1` | same |
| `first_true_real(lo, hi, pred, it=100)` | boundary, precision (hi−lo)/2¹⁰⁰ | `it` |

Total time = O(log(range) × cost of one `pred`).

> **Gotchas.** The predicate *must* be monotone — draw it as F F F T T T before coding. Pick `hi` larger than any possible answer (and make sure `pred` cannot overflow there). For real numbers, iterate a fixed number of times instead of `while (hi - lo > eps)`, which can loop forever because of rounding.

## Part 2 — How it works inside

**The guessing game.** I think of a number between 1 and 100; you guess, I say "higher/lower". Asking the middle every time halves the possibilities, so after 7 questions only one number is left (2⁷ = 128 ≥ 100). Binary search is exactly this.

**Invariant.** We keep a half-open window `[lo, hi)` and promise: *the answer is somewhere in `[lo, hi]`* — everything left of `lo` is false, `hi` is true (or "no answer").

```
loop while lo < hi:
    mid = lo + (hi - lo) / 2        // written this way so lo + hi can't overflow
    if pred(mid): hi = mid          // mid is true -> answer is mid or to its left
    else:         lo = mid + 1      // mid is false -> answer is strictly right
```

Each step shrinks the window by about half and keeps the promise, so when `lo == hi` that point is the first true. `mid` is always `< hi`, so the window strictly shrinks — no infinite loops.

**Trace** with pred = (x ≥ 6) on [0, 10): (0,10) → mid 5 false → (6,10) → mid 8 true → (6,8) → mid 7 true → (6,7) → mid 6 true → (6,6). Answer 6 after 4 checks.

**`last_true`** is the same search on the opposite predicate: the last true is one before the first "not true".

**Why "binary search on the answer" is so powerful.** Many problems ask "what is the minimum X such that…". Checking a *given* X is often easy (greedy simulation), while computing X directly is hard. Binary search turns the hard question into log(range) easy ones.

## Practice problems

- [CF 1201C — Maximum Median](https://codeforces.com/problemset/problem/1201/C) — is median ≥ x reachable with k operations?
- [CF 760B — Frodo and pillows](https://codeforces.com/problemset/problem/760/B) — binary search Frodo's pillows.
- [CF 1613C — Poisoned Dagger](https://codeforces.com/problemset/problem/1613/C) — smallest k that deals enough damage.
