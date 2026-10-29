---
title: Suffix automaton
level: Grandmaster
summary: A tiny automaton (≤ 2n states) recognising every substring — distinct substrings, occurrence counts, longest common substring, all online.
---
## Part 1 — Using it (black box)

**In one line:** a small automaton (≤ 2n states) that recognises exactly the substrings of s — answering "is t a substring?", "how many times does t occur?", "how many distinct substrings?" and "longest common substring" in time proportional to the query.

### When to use it

The suffix automaton is the most powerful single-string structure:

- **is t a substring of s?** / **how many times does t occur in s?** — O(|t|) per query, after O(n) building;
- **number of distinct substrings**, total length of all distinct substrings, k-th distinct substring (DP on the automaton);
- **longest common substring** of s and t in O(|s| + |t|);
- sums over all distinct substrings of f(occurrences) — e.g. Σ occ² — each state contributes `(len − len[link]) · f(occ)`;
- characters can be appended **online** (`extend`).

**Signals in the statement:** many queries "how many times does pattern t occur in s", "distinct substrings", "longest common substring", sums over all substrings, n up to 10⁵–10⁶.

**Use something else when:** you need sorted suffixes / lexicographic order of positions → suffix array; palindromes → Manacher / eertree.

### Interface

`SuffixAutomaton<26, 'a'>` for lowercase letters.

| Call / field | Meaning | Time |
|---|---|---|
| `SuffixAutomaton<26, 'a'> sam(s)` | build for s (also computes occurrence counts) | O(n · ALPHA) |
| `sam.contains(t)` | is t a substring of s? | O(|t|) |
| `sam.occurrences(t)` | number of occurrences of t in s (overlapping), 0 if absent | O(|t|) |
| `sam.distinct_substrings()` | number of distinct non-empty substrings | O(states) |
| `sam.longest_common_substring(t)` | `pair{length, end}`; the substring is `t.substr(end − length, length)` | O(|t|) |
| `sam.extend(c)` then `sam.compute_counts()` | append letter index c online; refresh `occ` | amortised O(1) / O(states) |
| `sam.st[v].len`, `.link`, `.next[c]`; `sam.occ[v]` | raw states: longest length, suffix link, transitions (−1 = none), occurrence count | |

### How to use it, step by step

1. Build once from s.
2. Answer substring queries by walking `next` from state 0 (that's what `contains`/`occurrences` do).
3. For sums over all distinct substrings, loop over states v ≥ 1: they represent `st[v].len − st[st[v].link].len` distinct substrings, each occurring `occ[v]` times.

### Worked example

*Problem:* for s, print the number of distinct substrings and Σ over distinct substrings of occ²; then for each query t print its number of occurrences; finally the longest common substring with another string.

```example
// paste: suffix_automaton
int main() {
    string s;
    int q;
    cin >> s >> q;
    SuffixAutomaton<26, 'a'> sam(s);
    long long sq = 0;
    for (size_t v = 1; v < sam.st.size(); v++)
        sq += (long long)(sam.st[v].len - sam.st[sam.st[v].link].len) * sam.occ[v] * sam.occ[v];
    cout << sam.distinct_substrings() << ' ' << sq << '\n';
    while (q--) {
        string t;
        cin >> t;
        cout << t << ':' << sam.occurrences(t) << ' ';
    }
    string other;
    cin >> other;
    auto [len, end] = sam.longest_common_substring(other);
    cout << '\n' << other.substr(end - len, len) << '\n';
}
```

```input
abcbc 3
bc c cb
xbcbz
```

```output
12 21
bc:2 c:2 cb:1
bcb
```

("abcbc" has 12 distinct substrings; b, c and bc occur twice (4 each → 12) and the other 9 once, so Σ occ² = 21. The longest common substring with "xbcbz" is "bcb".)

### Gotchas

- Memory: ≤ 2n states × ALPHA ints — 2·10⁶ × 26 × 4 bytes ≈ 200 MB for n = 10⁶; use `map` transitions for large alphabets/strings.
- After calling `extend` manually you must call `compute_counts()` before using `occ`/`occurrences`.

## Part 2 — How it works inside

**States = groups of substrings with the same endings.** For a substring t, let endpos(t) be the set of positions where its occurrences end. Substrings with the **same** endpos set behave identically when you append characters later, so they share one state. Each state holds a range of lengths: all suffixes of its longest string down to length `len[link] + 1`. The number of states is ≤ 2n − 1 — that is the surprising fact that makes it practical.

**Suffix link.** `link[v]` points to the state of the longest suffix of v's strings that has a *bigger* endpos set (it occurs in more places). The links form a tree.

**Adding a character c** (online, `extend`):

1. Create state `cur` for the whole new string (len = old len + 1).
2. Walk the suffix links from the old last state, adding the transition `c → cur` wherever it is missing — these suffixes didn't have an occurrence followed by c before.
3. At the first state p that already has a c-transition to q:
   - if `len[p] + 1 == len[q]`, q is exactly right: `link[cur] = q`;
   - otherwise q mixes strings of different endpos — **clone** q into a state for the shorter strings, redirect the relevant transitions to the clone, and link both q and cur to the clone.

Amortised analysis shows the total work is O(n).

**Counting occurrences.** Each non-clone state created by `extend` is one end position (count 1). A state's endpos is the union over its children in the link tree, so summing counts up the link tree (in decreasing `len` order, via a counting sort) gives occurrences per state.

**Distinct substrings.** Every distinct substring belongs to exactly one state, and state v contributes `len[v] − len[link[v]]` of them.

**Longest common substring.** Walk t through the automaton, keeping the current match length; on a missing transition, follow suffix links (shorten the match) until it fits.

## Practice problems

- [CF 123D — String](https://codeforces.com/problemset/problem/123/D) — Σ over states of (len − len[link]) · occ·(occ+1)/2.
- [CF 802I — Fake News (hard)](https://codeforces.com/problemset/problem/802/I) — Σ over states of (len − len[link]) · occ².
- [CF 316G3 — Good Substrings](https://codeforces.com/problemset/problem/316/G3) — occurrence counts across several strings in one automaton.
