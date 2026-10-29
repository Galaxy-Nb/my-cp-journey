---
title: Merge sort & counting inversions
level: Pupil
summary: Sort in O(n log n) and count pairs i < j with a[i] > a[j] at the same time.
---
## Part 1 — Using it (black box)

**When to use.** You need the number of *inversions* (pairs out of order). It measures "how unsorted" an array is and equals the minimum number of adjacent swaps to sort it.

```cpp
long long inv = count_inversions(a);          // a is not modified
long long inv2 = merge_sort_count(a);         // sorts a in place and returns the count
count_inversions(a, greater<int>());          // pairs i < j with a[i] < a[j]
```

Time O(n log n), extra memory O(n). Works for any type with a comparator.

> **Gotcha.** The answer can reach n(n−1)/2 ≈ 2·10¹⁰ for n = 2·10⁵, so it is a `long long`.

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
