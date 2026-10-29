---
title: Longest increasing subsequence
level: Pupil
summary: Length and one optimal subsequence in O(n log n); strict or non-decreasing; best length ending at each index.
---
## Part 1 — Using it (black box)

```cpp
int len = lis_length(a);              // strictly increasing
int len2 = lis_length(a, false);      // non-decreasing
vector<int> idx = lis_indices(a);     // indices of one longest subsequence
vector<int> best = lis_ending_at(a);  // best[i] = LIS length ending exactly at i
```

| | Time |
|---|---|
| all | O(n log n) |

**Tricks.** Longest *decreasing*: negate the values. 2D (envelopes): sort by width ascending and, for equal widths, height **descending**, then LIS on heights. "Minimum number of non-increasing sequences covering the array" = LIS length (Dilworth).

## Part 2 — How it works inside

**tails array.** `tails[k]` = the smallest possible last value of an increasing subsequence of length k+1 seen so far. Smaller tails are better: they leave more room to extend.

For each x:
- if x is bigger than every tail, it extends the longest subsequence → push x;
- otherwise find the first tail ≥ x (`lower_bound`) and replace it with x — we found a subsequence of the same length ending lower.

`tails` is always sorted, so this is binary search: O(log n) per element. Its final size is the LIS length. (Note: `tails` itself is generally *not* a valid subsequence.)

```
a = 3 1 4 1 5 9 2 6
tails: [3] -> [1] -> [1 4] -> [1 4] -> [1 4 5] -> [1 4 5 9] -> [1 2 5 9] -> [1 2 5 6]   length 4
```

**Non-decreasing.** Use `upper_bound` (first tail > x) so equal values can extend.

**Reconstruction.** Store, for every tail slot, *which index* is there, and for each element the index in the slot before it (its parent). Following parents from the last slot gives one optimal subsequence.

## Practice problems

- [CF 340D — Bubble Sort Graph](https://codeforces.com/problemset/problem/340/D) — the answer is exactly the LIS.
- [CF 486E — LIS of Sequence](https://codeforces.com/problemset/problem/486/E) — classify elements using `lis_ending_at` from both sides.
- [CF 269B — Greenhouse Effect](https://codeforces.com/problemset/problem/269/B) — n − longest non-decreasing subsequence.
