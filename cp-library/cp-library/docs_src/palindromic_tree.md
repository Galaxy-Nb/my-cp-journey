---
title: Palindromic tree (eertree)
level: Grandmaster
summary: One node per distinct palindromic substring, built online in O(n) — counts, occurrences, palindromes ending at each position.
---
## Part 1 — Using it (black box)

**In one line:** stores every **distinct** palindromic substring as one node, built online in O(n) — giving distinct counts, occurrence counts and "palindromes ending here" for every position.

### When to use it

Manacher tells you palindrome *radii*; the palindromic tree (eertree) organises the palindromes themselves:

- number of **distinct** palindromic substrings (at most n);
- how many times each palindrome occurs; sums over distinct palindromes of f(length, occurrences);
- number of palindromes **ending at each position** (and, on the reversed string, starting at each position) → count pairs of crossing/non-overlapping palindromes;
- palindromic factorisation DP (minimum number of palindromes to split a string), using the nodes' suffix links.

**Signals in the statement:** "distinct palindromic substrings", "for each prefix, the number of new palindromes", "split into palindromes", "pairs of palindromes", n up to 10⁵–10⁶.

**Use something else when:** you only need the longest palindrome or O(1) palindrome checks → Manacher (simpler).

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `PalindromicTree<26, 'a'> pt(s)` | build for s (or start empty and `add`) | O(n) amortised |
| `pt.add(c)` | append character c; returns the node of the longest palindromic suffix | amortised O(1) |
| `pt.distinct()` | number of distinct non-empty palindromic substrings | O(1) |
| `pt.ends_here[i]` | number of palindromes (with multiplicity of position) ending at index i | O(1) |
| `pt.occurrences()` | `vector<long long> occ`: occ[v] = number of occurrences of palindrome v in s | O(n) |
| `pt.node[v].len`, `.link`, `.next[c]` | length, longest proper palindromic suffix, child "c + palindrome + c" (0 = none) | O(1) |

Nodes 0 and 1 are the two roots (lengths −1 and 0); real palindromes are nodes 2, 3, …

### How to use it, step by step

1. Build `PalindromicTree<26, 'a'> pt(s);`
2. Read `distinct()` / `ends_here` directly.
3. For per-palindrome statistics, take `occ = pt.occurrences()` and loop over nodes v ≥ 2 using `node[v].len`.

### Worked example

*Problem:* print the number of distinct palindromic substrings, the number of palindromes ending at each position, and every distinct palindrome's length with its number of occurrences.

```example
// paste: palindromic_tree
int main() {
    string s;
    cin >> s;
    PalindromicTree<26, 'a'> pt(s);
    cout << pt.distinct() << '\n';
    for (int c : pt.ends_here) cout << c << ' ';
    cout << '\n';
    auto occ = pt.occurrences();
    for (size_t v = 2; v < pt.node.size(); v++) cout << pt.node[v].len << 'x' << occ[v] << ' ';
    cout << '\n';
}
```

```input
abaaba
```

```output
6
1 1 2 2 2 3
1x4 1x2 3x2 2x1 4x1 6x1
```

(The palindromes are a (×4), b (×2), aba (×2), aa, baab and abaaba, in the order they first appear.)

### Gotchas

- `ends_here[i]` counts palindromes *ending at i*, i.e. it equals the depth of the longest palindromic suffix in the suffix-link tree.
- Memory: (n + 2) × ALPHA ints.
- Characters must be in `[BASE, BASE + ALPHA)`.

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
