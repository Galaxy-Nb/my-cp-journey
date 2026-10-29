---
title: Z-function
level: Specialist
summary: For every position, how long the string starting there matches the beginning — O(n); pattern search.
---
## Part 1 — Using it (black box)

**In one line:** for every position i, how many characters starting at i match the beginning of the string — in O(n); a compact tool for pattern search and periodicity.

### When to use it

`z[i]` answers "how long does the string starting at i agree with the start of the string?" From that:

- **pattern search**: run Z on `pattern + text` (done by `z_find`); positions with z ≥ |pattern| are matches;
- **periods**: p is a period iff `p + z[p] == n` (or p == n);
- **borders** (prefix = suffix of length k): position n − k with `z[n − k] == k`;
- counting distinct substrings incrementally, "for each i, the longest prefix of t that starts at position i of s" (`z` of `t + '#' + s`).

**Signals in the statement:** "match with the prefix", "occurrences", "the string is a repetition", "check placements of a pattern don't conflict".

**Use something else when:** same family as the prefix function — pick whichever feels more natural; many patterns → Aho-Corasick.

### Interface

| Call | Returns | Time |
|---|---|---|
| `z_function(s)` | `vector<int> z`: `z[i]` = longest common prefix of s and s[i..]; `z[0] = n` by convention | O(n) |
| `z_find(text, pattern)` | 0-indexed starting positions of all occurrences | O(|text| + |pattern|) |

Both accept `std::string` or `vector<T>`.

### How to use it, step by step

1. `auto z = z_function(s);`
2. Read `z[i]` directly, or loop over i with the conditions above (period: `i + z[i] == n`).
3. For a pattern in a text, `z_find` builds the concatenation for you.

### Worked example

*Problem:* print the Z-array of s, all periods of s, and the occurrences (1-indexed) of p in s.

```example
// paste: z_function
int main() {
    string s, p;
    cin >> s >> p;
    auto z = z_function(s);
    int n = s.size();
    for (int x : z) cout << x << ' ';
    cout << '\n';
    for (int i = 1; i <= n; i++)
        if (i == n || i + z[i] == n) cout << i << ' ';   // i is a period
    cout << '\n';
    for (int pos : z_find(s, p)) cout << pos + 1 << ' ';
    cout << '\n';
}
```

```input
abaabaab ab
```

```output
8 0 1 5 0 1 2 0
3 6 8
1 4 7
```

### Gotchas

- `z[0]` is defined as n here (some books use 0) — skip index 0 when looking for periods.
- For `t + '#' + s` style tricks, the separator must not occur in either string; `z_find` avoids this by limiting matches to the pattern length.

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
