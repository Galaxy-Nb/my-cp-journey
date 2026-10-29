---
title: Two pointers (sliding window)
level: Pupil
summary: For every left end, find the farthest right end of a "good" window — in O(n) total.
---
## Part 1 — Using it (black box)

**When to use.** You need, for every `l`, the longest window `[l, r)` satisfying a condition — **and** the condition survives shrinking (if a window is good, every smaller window inside it is good). Examples: "sum ≤ S" with non-negative numbers, "at most k distinct values", "no repeated character".

```cpp
long long cur = 0;   // your window state
auto R = two_pointers(n,
    [&](int r) { return cur + a[r] <= S; },   // can_add: is window + a[r] still good?
    [&](int r) { cur += a[r]; },              // add
    [&](int l) { cur -= a[l]; });             // remove
// R[l] = largest r such that [l, r) is good; longest window = max over l of R[l] - l
```

Time: O(n) calls of each callback in total (each element is added once and removed once).

> **Gotchas.** With negative numbers, "sum ≤ S" is *not* closed under shrinking — two pointers fails; use prefix sums + a sorted structure instead. Counting **all** good subarrays: answer = Σ (R[l] − l).

## Part 2 — How it works inside

**Brute force** tries every `l` and extends `r` from scratch: O(n²).

**Key observation.** If `[l, r)` is good then `[l+1, r)` is good too (it's a smaller window). So when we move `l` one step right, the best `r` can only stay or move right — never left. Both pointers only ever move forward.

```
r = 0
for l in 0..n-1:
    if r < l: r = l                    // window became empty
    while r < n and can_add(r): add(r); r++
    R[l] = r
    if r > l: remove(l)                // slide the left edge
```

`r` moves forward at most n times overall and `l` moves n times, so total work is O(n) — that's the whole trick. Picture a caterpillar: the head stretches as far as it can, then the tail catches up one step.

## Practice problems

- [CF 279B — Books](https://codeforces.com/problemset/problem/279/B) — longest window with sum ≤ t.
- [CF 1354B — Ternary String](https://codeforces.com/problemset/problem/1354/B) — shortest window containing 1, 2 and 3.
- [CF 602B — Approximating a Constant Range](https://codeforces.com/problemset/problem/602/B) — longest window with max − min ≤ 1.
