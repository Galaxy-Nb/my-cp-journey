---
title: Suffix automaton
level: Grandmaster
summary: A tiny automaton (≤ 2n states) recognising every substring — distinct substrings, occurrence counts, longest common substring, all online.
---
## Part 1 — Using it (black box)

```cpp
SuffixAutomaton<26, 'a'> sam(s);       // build in O(n)
sam.contains(t);                        // is t a substring?            O(|t|)
sam.occurrences(t);                     // how many times t occurs      O(|t|)
sam.distinct_substrings();              // number of distinct substrings
auto [len, end] = sam.longest_common_substring(t);   // LCS is t.substr(end - len, len)
sam.extend(c);  sam.compute_counts();   // add characters online, refresh occurrence counts
sam.st[v].len, sam.st[v].link, sam.st[v].next[c], sam.occ[v]   // raw states for custom DP
```

| | Time | Memory |
|---|---|---|
| build | O(n · ALPHA) | ≤ 2n states × ALPHA ints |
| queries above | O(|t|) | |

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
