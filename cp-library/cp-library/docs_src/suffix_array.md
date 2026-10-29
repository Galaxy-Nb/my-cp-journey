---
title: Suffix array + LCP
level: Master
summary: All suffixes in sorted order and the common prefix of neighbours — distinct substrings, LCP of any two suffixes, substring search.
---
## Part 1 — Using it (black box)

```cpp
SuffixArray sa(s);           // string or vector<int>
sa.sa[i];                    // starting index of the i-th smallest suffix
sa.rank[p];                  // where suffix p is in the sorted order
sa.lcp[i];                   // longest common prefix of suffixes sa[i] and sa[i+1]
sa.distinct_substrings();

// Requires SparseTable for O(1) LCP of ANY two suffixes:
SuffixLCP q(sa);
q.query(p1, p2);             // LCP of s[p1..] and s[p2..]
```

| Operation | Time |
|---|---|
| build (SA + LCP) | O(n log n) |
| `SuffixLCP` build / query | O(n log n) / O(1) |

**Typical uses.** Number of distinct substrings = n(n+1)/2 − Σ lcp. Longest repeated substring = max lcp. Longest common substring of A and B: build on `A + '#' + B`, take max lcp between neighbours from different sides. Find a pattern: binary search over `sa`.

## Part 2 — How it works inside

**Sorting suffixes by doubling.** Comparing suffixes directly is slow. Instead sort them by their first 1 character, then first 2, then 4, 8, … Each round uses the previous ranks: the first 2k characters of suffix i are described by the pair `(rank_k[i], rank_k[i + k])` — the ranks of its two halves. Sorting pairs of numbers is easy, and after ⌈log n⌉ rounds all ranks are different.

**Radix sort per round.** The second key order comes for free: suffixes whose second half is empty (i ≥ n − k) come first, then the rest in the previous sorted order shifted by k. One stable counting sort by the first key finishes the round in O(n). Total O(n log n), and the loop stops early once all ranks are distinct.

**Kasai's LCP in O(n).** Process suffixes in text order (i = 0, 1, 2, …). If suffix i has LCP h with its sorted neighbour, then suffix i+1 has LCP at least h − 1 with *its* neighbour (drop the first letter of both). So h decreases by at most 1 per step and increases at most n times overall.

**LCP of any two suffixes** = minimum of `lcp` between their positions in the sorted order — a range minimum query, answered by a sparse table.

## Practice problems

- [CF 123D — String](https://codeforces.com/problemset/problem/123/D) — sum over distinct substrings of occ·(occ+1)/2 with LCP intervals.
- [CF 873F — Forbidden Indices](https://codeforces.com/problemset/problem/873/F) — max length × occurrences, using LCP + stack (reversed string).
- [CF 802I — Fake News (hard)](https://codeforces.com/problemset/problem/802/I) — Σ occ² over all substrings.
