---
title: Ternary search
level: Specialist
summary: Minimum (or maximum) of a function that goes down and then up, without derivatives.
---
## Part 1 — Using it (black box)

**In one line:** finds the lowest point of a "valley-shaped" function by repeatedly throwing away a third of the range.

### When to use it

You can compute a cost `f(x)` for any x, and the cost first **goes down, then goes up** (unimodal). You want the x with the smallest cost. Typical sources of such functions:

- "choose a meeting point / final height / threshold x minimising total cost", where cost = sum of convex pieces like |a_i − x| or (a_i − x)²;
- geometry: distance from a moving point to something, as a function of time;
- maximum of a function that rises then falls (just minimise −f).

**Signals in the statement:** a single free parameter, a cost you can evaluate in O(n), and an intuition that "too small is bad, too big is bad, somewhere in the middle is best".

**Use something else when:** the function has **flat stretches** away from the optimum (equal values) — ternary search can pick the wrong side. If f is convex (its differences f(x+1) − f(x) are non-decreasing), use `first_true` on `f(x+1) − f(x) >= 0` instead, which is immune to plateaus.

### Interface

| Function | Parameters | Returns | Evaluations |
|---|---|---|---|
| `ternary_search_int(lo, hi, f)` | integers, **inclusive** range `[lo, hi]`; `f(x)` returns any comparable value | `pair{argmin, f(argmin)}` | ≈ 2·log₁.₅(hi − lo) + 3 |
| `ternary_search_real(lo, hi, f, iterations = 200)` | doubles, range `[lo, hi]` | the argmin (precision far below 1e−9) | 2 · iterations |

### How to use it, step by step

1. Write the cost function `f(x)` (often a loop over the input).
2. Convince yourself it's unimodal — print f on a few points, or argue "sum of convex functions is convex".
3. Pick a range that surely contains the optimum (e.g. between min and max of the input).
4. Call the integer or real version; for a maximum, pass `[&](auto x) { return -f(x); }`.

### Worked example

*Problem:* n points on a line with weights. Choose an integer position x minimising Σ wᵢ·(aᵢ − x)². Print x and the cost.

```example
// paste: ternary_search
int main() {
    int n;
    cin >> n;
    vector<long long> a(n), w(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> w[i];
    auto cost = [&](long long x) {
        long long s = 0;
        for (int i = 0; i < n; i++) s += w[i] * (a[i] - x) * (a[i] - x);
        return s;
    };
    auto [x, best] = ternary_search_int(-1000LL, 1000LL, cost);
    cout << x << ' ' << best << '\n';
}
```

```input
3
0 1
10 1
4 3
```

```output
4 52
```

Cost(x) = x² + (10 − x)² + 3·(4 − x)². At x = 4 it is 16 + 36 + 0 = 52; at x = 3 it is 61 and at x = 5 it is 53, so 4 is the bottom of the valley.

### Gotchas

- The integer version stops at ≤ 3 candidates and tries them all, so off-by-one mistakes can't happen there.
- With several equal minima, any of them may be returned (the integer version returns the leftmost of its final candidates).
- Each evaluation costs O(n) here, so the total is O(n log range) — fine for n ≤ 10⁶.

## Part 2 — How it works inside

**Idea.** Pick two points that split `[lo, hi]` into thirds, `m1 < m2`. Compare `f(m1)` and `f(m2)`:

- If `f(m1) < f(m2)`, the valley's bottom can't be right of `m2` (from `m2` onwards the function is already going up, or else `f(m2)` would be smaller), so drop `(m2, hi]`.
- Otherwise drop `[lo, m1)`.

Each step throws away a third, so after k steps the range is (2/3)ᵏ of the original — logarithmic.

**Integer version.** We stop when only ≤ 3 candidates remain and simply try them all; this avoids off-by-one headaches with `m1 == m2`.

**Real version.** Fixed 200 iterations shrinks the range by (2/3)²⁰⁰ ≈ 10⁻³⁵ — far below double precision, and never loops forever.

## Practice problems

- [CF 1355E — Restorer Distance](https://codeforces.com/problemset/problem/1355/E) — cost as a function of the final height.
- [CF 578C — Weakness and Poorness](https://codeforces.com/problemset/problem/578/C) — ternary search on a real x.
- [CF 439D — Devu and his Brother](https://codeforces.com/problemset/problem/439/D) — convex cost in the threshold.
