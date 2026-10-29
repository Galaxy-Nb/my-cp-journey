---
title: Merge sort & counting inversions
level: Pupil
summary: Sort in O(n log n) and count pairs i < j with a[i] > a[j] at the same time.
---
## Part 1 — Using it (black box)

**In one line:** sorts in O(n log n) and, at the same time, counts **inversions** — pairs (i < j) that are in the wrong order.

### When to use it

An inversion is a pair of positions i < j with a[i] > a[j]. The inversion count measures "how unsorted" an array is, and it shows up in disguise:

- the minimum number of **adjacent swaps** to sort an array = number of inversions (bubble sort does exactly one inversion per swap);
- the number of crossing pairs when connecting two orderings with lines;
- the parity of a permutation (even/odd number of inversions) decides puzzle solvability, e.g. the 15-puzzle.

**Signals in the statement:** "minimum number of adjacent swaps", "how many pairs i < j with a_i > a_j", "number of crossings", "is this permutation reachable by these swaps".

**Use something else when:** you need the count *for each element* or online updates → Fenwick tree over compressed values.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `count_inversions(a)` | number of pairs i < j with `a[j] < a[i]`; `a` is **not** changed (copied) | O(n log n) |
| `count_inversions(a, cmp)` | pairs i < j with `cmp(a[j], a[i])`; e.g. `greater<int>()` counts pairs with a[i] < a[j] | O(n log n) |
| `merge_sort_count(a)` / `(a, cmp)` | same count, **and sorts `a` in place** (stable) | O(n log n), O(n) extra memory |

Return type is `long long` (the count can be ~n²/2 ≈ 2·10¹⁰).

### How to use it, step by step

1. Paste `merge_sort.cpp`.
2. Identify what "out of order" means for your problem (strictly greater? greater or equal?) and choose the comparator: default counts `a[i] > a[j]`; for `a[i] >= a[j]` use `count_inversions(a, less_equal<int>())`.
3. Call and print — store the result in `long long`.

### Worked example

*Problem:* the minimum number of adjacent swaps needed to sort the array.

```example
// paste: merge_sort
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << count_inversions(a) << '\n';                    // adjacent swaps needed
    cout << count_inversions(a, less_equal<int>()) << '\n'; // pairs i<j with a[i] >= a[j]
    merge_sort_count(a);                                   // also sorts a
    for (int x : a) cout << x << ' ';
    cout << '\n';
}
```

```input
5
3 1 2 3 0
```

```output
6
7
0 1 2 3 3
```

(Inversions: (3,1) (3,2) (3,0) (1,0) (2,0) (3,0) = 6; with ≥ the equal pair (3,3) is added → 7.)

### Gotchas

- The answer overflows `int` for n ≳ 65 000 — always `long long`.
- A custom comparator must behave like `<` (strict) for the stable sort to be correct; `less_equal` is only meaningful for *counting*.

## Part 2 — How it works inside

**Merge sort.** Split the array in halves, sort each half, then *merge* two sorted lists by repeatedly taking the smaller front element — like merging two sorted stacks of exam papers. This implementation is *bottom-up*: first merge pieces of size 1 into size 2, then 2 into 4, and so on (no recursion).

**Counting during the merge.** While merging a left part `L` and right part `R` (both sorted), suppose we take `R[j]` because it is smaller than the current `L[i]`. Then `R[j]` is also smaller than everything still waiting in `L` (they're ≥ L[i]), and all those elements were originally *before* `R[j]`. So we just found `mid − i` inversions at once:

```
L = [2, 5, 9]    R = [3, 4]
take 2 | take 3: 3 < 5,9  -> +2 | take 4: 4 < 5,9 -> +2 | take 5, 9
total cross inversions = 4
```

Every inversion is a pair that sits in different halves at exactly one level of the recursion, so it is counted exactly once. Each level is O(n) and there are log n levels.

## Practice problems

- [CF 1430E — String Reversal](https://codeforces.com/problemset/problem/1430/E) — answer is an inversion count.
- [CF 1676H2 — Maximum Crossings (Hard Version)](https://codeforces.com/problemset/problem/1676/H2) — count pairs i < j with a[i] ≥ a[j].
- [CF 911D — Inversion Counting](https://codeforces.com/problemset/problem/911/D) — parity of inversions.
