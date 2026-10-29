---
title: Two pointers (sliding window)
level: Pupil
summary: For every left end, find the farthest right end of a "good" window — in O(n) total.
---
## Part 1 — Using it (black box)

**In one line:** for every starting point l, finds how far a "good" window [l, r) can stretch — in O(n) total instead of O(n²).

### When to use it

You look at **contiguous** subarrays (windows) and there is a rule saying whether a window is "good", with one crucial property:

> **Shrinking a good window keeps it good.** (If [l, r) is good, every window inside it is good.)

Examples that have this property: "sum ≤ S" (all numbers non-negative), "at most k distinct values", "no value repeats", "max − min ≤ d", "at most k zeros".

**Signals in the statement:** "longest subarray such that…", "number of subarrays such that…", "shortest subarray containing…", with n up to 2·10⁵ (so O(n²) is too slow).

**Use something else when:** the rule breaks when shrinking — e.g. "sum ≥ S" is closed under *growing*, not shrinking (then reverse the logic: the *bad* windows shrink-closed), or sums with negative numbers (no monotonicity at all → prefix sums + sorted structure).

### Interface

```cpp
vector<int> R = two_pointers(n, can_add, add, remove);
```

| Parameter | Meaning |
|---|---|
| `n` | number of elements (indices 0..n−1) |
| `can_add(r) -> bool` | "if I append element r to the current window, is it still good?" — must **not** change anything |
| `add(r)` | append element r to your window state |
| `remove(l)` | remove element l (the leftmost) from your window state |
| **returns** `R` | `R[l]` = the largest r such that window `[l, r)` is good (`R[l] ≥ l`; `R[l] == l` means even the single element l is bad) |

Time: O(n) calls to each callback in total (every element is added once and removed once).

Derived answers: longest good window = max(R[l] − l); number of good subarrays = Σ (R[l] − l); shortest window with some property = use the complement or check each R[l].

### How to use it, step by step

1. Decide what "window state" you need (a running sum, a count array, a `multiset`…), declare it before the call.
2. Write `can_add(r)` using that state *without modifying it*.
3. Write `add(r)` and `remove(l)` to update the state.
4. Call `two_pointers` and combine `R` into the answer.

### Worked example

*Problem:* count the subarrays that contain **at most k distinct** values, and print the longest such subarray's length.

```example
// paste: two_pointers
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    map<int, int> cnt;        // window state: how many times each value appears
    auto can_add = [&](int r) {
        int distinct = cnt.size() + (cnt.count(a[r]) ? 0 : 1);
        return distinct <= k;
    };
    auto add = [&](int r) { cnt[a[r]]++; };
    auto remove = [&](int l) { if (--cnt[a[l]] == 0) cnt.erase(a[l]); };
    vector<int> R = two_pointers(n, can_add, add, remove);
    long long count = 0;
    int longest = 0;
    for (int l = 0; l < n; l++) count += R[l] - l, longest = max(longest, R[l] - l);
    cout << count << ' ' << longest << '\n';
}
```

```input
5 2
1 2 1 3 3
```

```output
11 3
```

(For l = 0, 1, 2, 3, 4 the window reaches r = 3, 3, 5, 5, 5, giving 3 + 2 + 3 + 2 + 1 = 11 subarrays; the longest are `1 2 1` and `1 3 3`.)

### Gotchas

- `can_add` must be a pure check — modifying state there breaks everything.
- If the rule is "at least …" (closed under growing), count the complement: total subarrays − (subarrays that are bad, which *is* shrink-closed).
- Using `map` makes each step O(log n); with small values a plain counting array is faster.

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
