---
title: Ternary search
level: Specialist
summary: Minimum (or maximum) of a function that goes down and then up, without derivatives.
---
## Part 1 — Using it (black box)

**When to use.** `f(x)` is **unimodal**: strictly decreasing, then strictly increasing (a "valley"). You want the bottom. Typical: cost of placing a meeting point, a convex cost in one variable.

```cpp
auto [x, best] = ternary_search_int(0LL, (long long)1e9, [&](long long x) { return cost(x); });
double xr = ternary_search_real(-1e4, 1e4, [&](double x) { return dist(x); });
// maximum instead: minimise -f(x)
```

| Function | Returns | Evaluations |
|---|---|---|
| `ternary_search_int(lo, hi, f)` | `{argmin, f(argmin)}` on `[lo, hi]` | ≈ 2·log₁.₅(range) |
| `ternary_search_real(lo, hi, f, it=200)` | argmin (approx.) | 2·`it` |

> **Gotchas.** Flat regions (equal values) away from the minimum break ternary search — the comparison can't tell which side to drop. If `f` is convex but may have plateaus, binary search on the *slope* instead: `first_true(lo, hi, [&](x){ return f(x+1) - f(x) >= 0; })`.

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
