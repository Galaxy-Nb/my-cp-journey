---
title: Z-function
level: Specialist
summary: For every position, how long the string starting there matches the beginning — O(n); pattern search.
---
## Part 1 — Using it (black box)

```cpp
vector<int> z = z_function(s);        // z[i] = longest common prefix of s and s[i..], z[0] = n
vector<int> pos = z_find(text, pattern);  // all occurrences
```

| | Time |
|---|---|
| both | O(n + m) |

Typical uses: occurrences (`z` of `pattern + text`), string periods (`i` is a period if `i + z[i] == n`), counting distinct substrings incrementally, comparing a string with its own suffixes.

## Part 2 — How it works inside

```
s = a a b x a a b
z = 7 1 0 0 3 1 0
```

**Reuse the rightmost match box.** Keep the segment `[l, r)` with the largest r found so far such that `s[l..r)` equals a prefix of s. For a new position i:

- If i < r, then `s[i..r)` is a copy of `s[i−l .. r−l)` (both are inside matched boxes), so we already know `z[i] ≥ min(r − i, z[i − l])`. Start from that instead of 0.
- Then extend character by character while it keeps matching.
- If the match goes past r, update the box.

Every successful extension moves r to the right, and r never moves left, so the total work is O(n).

**Search.** Concatenate pattern and text; a position in the text part with z ≥ |pattern| is an occurrence. (The code builds the concatenation generically for any sequence type.)

## Practice problems

- [CF 126B — Password](https://codeforces.com/problemset/problem/126/B) — z[i] == n − i tells borders; check the middle.
- [CF 535D — Tavas and Malekas](https://codeforces.com/problemset/problem/535/D) — check overlapping placements with z.
- [CF 432D — Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) — counts via a z histogram.
