---
title: Longest increasing subsequence
level: Pupil
summary: Length and one optimal subsequence in O(n log n); strict or non-decreasing; best length ending at each index.
---
## Part 1 — Using it (black box)

**In one line:** the longest subsequence whose values keep increasing (elements in order, gaps allowed), found in O(n log n) — length, one actual subsequence, and the best length ending at each position.

### When to use it

A *subsequence* keeps the original order but may skip elements. LIS and its variants hide in many problems:

- "remove the fewest elements so the rest is sorted" → n − LIS (non-decreasing if equal values are allowed);
- "nest envelopes/boxes": sort by width ascending (height descending for ties), then LIS on heights;
- "minimum number of decreasing sequences that cover the array" = LIS (Dilworth's theorem);
- "the longest chain" in 2D after sorting by one coordinate;
- for each element: is it in **every** / **some** / **no** LIS? (`lis_ending_at` from the left, and from the right on the reversed negated array).

**Signals in the statement:** "subsequence", "increasing", "remove minimum elements to make sorted", n up to 2·10⁵ (O(n²) DP is too slow).

### Interface

| Call | Returns | Time |
|---|---|---|
| `lis_length(a)` | length of the longest **strictly** increasing subsequence | O(n log n) |
| `lis_length(a, false)` | length of the longest **non-decreasing** subsequence | O(n log n) |
| `lis_indices(a, strict = true)` | `vector<int>` of indices (increasing) of one optimal subsequence | O(n log n) |
| `lis_ending_at(a, strict = true)` | `best[i]` = length of the longest such subsequence that ends exactly at i | O(n log n) |

`a` is a `vector<T>` of any comparable type (`int`, `long long`, `pair`…). For **decreasing**, negate the values (or use `pair`s cleverly).

### How to use it, step by step

1. Decide strict (`<`) vs non-strict (`≤`).
2. If the problem is 2D, sort first so that only one coordinate needs the LIS.
3. Call the function you need.

### Worked example

*Problem:* print the LIS length (strict and non-strict), one longest strictly increasing subsequence, the minimum number of elements to delete to make the array non-decreasing, and the best length ending at each index.

```example
// paste: lis
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << lis_length(a) << ' ' << lis_length(a, false) << '\n';
    for (int i : lis_indices(a)) cout << a[i] << ' ';
    cout << '\n' << n - lis_length(a, false) << '\n';
    for (int x : lis_ending_at(a)) cout << x << ' ';
    cout << '\n';
}
```

```input
8
3 1 4 1 5 9 2 6
```

```output
4 4
1 4 5 6
4
1 1 2 1 3 4 2 4
```

(1 4 5 9 would also be a valid longest subsequence. Deleting 4 elements leaves a non-decreasing sequence such as 1 1 5 6.)

### Gotchas

- Strict vs non-strict changes the answer as soon as values repeat — read the statement carefully.
- The `tails` array inside is *not* a valid subsequence; always use `lis_indices` to reconstruct.
- For 2D nesting with equal widths, sort heights **descending** within equal widths so two boxes of the same width can't be chained.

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
