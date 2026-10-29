---
title: Palindromic tree (eertree)
level: Grandmaster
summary: One node per distinct palindromic substring, built online in O(n) — counts, occurrences, palindromes ending at each position.
---
## Part 1 — Using it (black box)

```cpp
PalindromicTree<26, 'a'> pt(s);      // or pt.add(c) one character at a time
pt.distinct();                       // number of distinct palindromic substrings
pt.ends_here[i];                     // how many palindromes end at position i
auto occ = pt.occurrences();         // occ[v] = occurrences of palindrome v in s
pt.node[v].len;  pt.node[v].link;  pt.node[v].next[c];   // raw tree for DP (palindromic factorisation...)
// node 0: imaginary root of length -1, node 1: empty string; real palindromes are nodes 2, 3, ...
```

| | Time | Memory |
|---|---|---|
| build | O(n) amortised | ≤ n + 2 nodes × ALPHA ints |

## Part 2 — How it works inside

**Fact.** A string of length n has at most n distinct palindromic substrings: appending one character creates at most one *new* palindrome (the longest palindromic suffix; any shorter palindromic suffix is mirrored inside it, so it already appeared).

**Nodes and edges.** Each node is a palindrome. An edge labelled c from u goes to the palindrome `c + u + c`. Two roots make this uniform: length 0 (empty) and length −1 (so that "c + root₋₁ + c" is the single letter c).

**Suffix link.** `link[v]` = longest proper palindromic suffix of v.

**Adding a character c at position i.** Start from `last` (the longest palindromic suffix so far) and follow suffix links until we find a palindrome X such that the character before it is c (`s[i − len(X) − 1] == c`); then `cXc` is the new longest palindromic suffix. If that node doesn't exist yet, create it and find its own suffix link the same way, starting from `link[X]`. The amortised number of link steps is O(1) per character (like KMP).

**Counts.** `count[v]` = times v was the longest palindromic suffix. Every occurrence of a palindrome as a suffix comes from its link chain, so pushing counts along links (from newest node to oldest) gives total occurrences. `depth` (length of the link chain) is the number of palindromes ending at the current position.

## Practice problems

- [CF 932G — Palindrome Partition](https://codeforces.com/problemset/problem/932/G) — series links on an eertree for palindromic factorisation DP.
- [CF 17E — Palisection](https://codeforces.com/problemset/problem/17/E) — palindromes ending/starting at each position (`ends_here` forward and on the reverse).
- [CF 835D — Palindromic characteristics](https://codeforces.com/problemset/problem/835/D) — k-palindromes; eertree or O(n²) DP.
