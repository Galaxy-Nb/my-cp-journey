---
title: Suffix array + LCP
level: Master
summary: All suffixes in sorted order and the common prefix of neighbours — distinct substrings, LCP of any two suffixes, substring search.
---
## Part 1 — Using it (black box)

**In one line:** lists all suffixes of a string in sorted order (plus the common-prefix length of neighbours), which answers "distinct substrings", "longest repeated substring", "LCP of any two suffixes" and substring search.

### When to use it

Sorting all suffixes puts similar substrings next to each other — every substring is a prefix of some suffix, and equal substrings are prefixes of *neighbouring* sorted suffixes. With the LCP array (common prefix of neighbours) you get:

- number of **distinct substrings** = n(n+1)/2 − Σ lcp;
- **longest repeated substring** = max lcp;
- **longest common substring** of A and B: build on `A + '#' + B`, take the max lcp between neighbours coming from different parts;
- LCP of **any two** suffixes in O(1) (`SuffixLCP`) → compare substrings lexicographically, count occurrences via LCP intervals;
- k-th smallest distinct substring, number of occurrences of a pattern (binary search over `sa`).

**Signals in the statement:** "distinct substrings", "lexicographically k-th substring", "longest substring that occurs at least twice / k times", n up to 2·10⁵–5·10⁵.

**Use something else when:** you need online extension or occurrence counts of arbitrary substrings → suffix automaton (often simpler); single pattern search → KMP.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `SuffixArray sa(s)` | build for a `std::string` or `vector<int>` | O(n log n) |
| `sa.sa[i]` | start index of the i-th smallest suffix | O(1) |
| `sa.rank[p]` | position of suffix p in the sorted order (inverse of `sa`) | O(1) |
| `sa.lcp[i]` | longest common prefix of suffixes `sa[i]` and `sa[i+1]` (size n − 1) | O(1) |
| `sa.distinct_substrings()` | number of distinct non-empty substrings | O(n) |
| `SuffixLCP q(sa)` | O(1) LCP queries (builds a sparse table) | O(n log n) |
| `q.query(p1, p2)` | LCP of the suffixes starting at p1 and p2 | O(1) |

**Requires:** `SparseTable` (`02_data_structures/sparse_table/sparse_table.cpp`) for `SuffixLCP`.

### How to use it, step by step

1. Build `SuffixArray sa(s)`.
2. Use `sa.sa` / `sa.lcp` directly for counting; build `SuffixLCP` only if you need LCPs of non-neighbouring suffixes.
3. For two strings, concatenate with a separator character that occurs in neither.

### Worked example

*Problem:* print the suffix array (1-indexed starts), the LCP array, the number of distinct substrings, the longest repeated substring, and the LCP of the suffixes starting at positions 2 and 4.

```example
// paste: sparse_table, suffix_array
int main() {
    string s;
    cin >> s;
    SuffixArray sa(s);
    for (int p : sa.sa) cout << p + 1 << ' ';
    cout << '\n';
    for (int x : sa.lcp) cout << x << ' ';
    cout << '\n' << sa.distinct_substrings() << '\n';
    int best = 0, where = 0;
    for (int i = 0; i + 1 < (int)s.size(); i++)
        if (sa.lcp[i] > best) best = sa.lcp[i], where = sa.sa[i];
    cout << s.substr(where, best) << '\n';
    SuffixLCP q(sa);
    cout << q.query(1, 3) << '\n';           // "anana" vs "ana"
}
```

```input
banana
```

```output
6 4 2 1 5 3
1 3 0 0 2
15
ana
3
```

(Sorted suffixes: a, ana, anana, banana, na, nana.)

### Gotchas

- `lcp` has n − 1 entries (between neighbours), not n.
- For multiple strings choose separators smaller than all letters if lexicographic order matters (e.g. `'#'` < `'a'`), and make each separator unique when concatenating 3+ strings.
- Memory for `SuffixLCP`: n log n ints.

## Part 2 — How it works inside

**Sorting suffixes by doubling.** Comparing suffixes directly is slow. Instead sort them by their first 1 character, then first 2, then 4, 8, … Each round uses the previous ranks: the first 2k characters of suffix i are described by the pair `(rank_k[i], rank_k[i + k])` — the ranks of its two halves. Sorting pairs of numbers is easy, and after ⌈log n⌉ rounds all ranks are different.

**Radix sort per round.** The second key order comes for free: suffixes whose second half is empty (i ≥ n − k) come first, then the rest in the previous sorted order shifted by k. One stable counting sort by the first key finishes the round in O(n). Total O(n log n), and the loop stops early once all ranks are distinct.

**Kasai's LCP in O(n).** Process suffixes in text order (i = 0, 1, 2, …). If suffix i has LCP h with its sorted neighbour, then suffix i+1 has LCP at least h − 1 with *its* neighbour (drop the first letter of both). So h decreases by at most 1 per step and increases at most n times overall.

**LCP of any two suffixes** = minimum of `lcp` between their positions in the sorted order — a range minimum query, answered by a sparse table.

## Practice problems

- [CF 123D — String](https://codeforces.com/problemset/problem/123/D) — sum over distinct substrings of occ·(occ+1)/2 with LCP intervals.
- [CF 873F — Forbidden Indices](https://codeforces.com/problemset/problem/873/F) — max length × occurrences, using LCP + stack (reversed string).
- [CF 802I — Fake News (hard)](https://codeforces.com/problemset/problem/802/I) — Σ occ² over all substrings.
