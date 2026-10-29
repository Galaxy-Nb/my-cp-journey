---
title: Prefix function & KMP
level: Specialist
summary: For every prefix, its longest border; find all occurrences of a pattern in O(n + m); count prefix occurrences; string period.
---
## Part 1 — Using it (black box)

```cpp
vector<int> pi = prefix_function(s);   // pi[i] = longest proper prefix of s[0..i] that is also its suffix
vector<int> pos = kmp_find(text, pattern);   // all start positions
vector<int> cnt = prefix_occurrences(s);     // cnt[k] = occurrences of the length-k prefix in s
int p = smallest_period(s);            // s[i] == s[i+p] for all i; s is a repetition iff n % p == 0
```

Works with `string` or `vector<T>`.

| Function | Time |
|---|---|
| all | O(n + m) |

## Part 2 — How it works inside

**Border.** A border of a string is a proper prefix that is also a suffix: "abcab" has border "ab". `pi[i]` is the length of the longest border of `s[0..i]`.

```
s  = a b a b a c a
pi = 0 0 1 2 3 0 1
```

**Computing pi in O(n).** Suppose we know `k = pi[i−1]`: the prefix of length k matches the end of `s[0..i−1]`. Try to extend it with s[i]:
- if `s[i] == s[k]`, then `pi[i] = k + 1`;
- else fall back to the next shorter border of that prefix, which is `pi[k−1]` (a border of a border is a border), and try again.

`k` grows by at most 1 per step and every fallback decreases it, so the total number of fallbacks is ≤ n — linear time overall.

**KMP search.** Walk through the text keeping `k` = how much of the pattern currently matches. On a mismatch, don't restart from scratch: fall back via `pi`, because the matched part's border tells us which shorter match is still alive. When k reaches m, we found an occurrence. (Equivalently: prefix function of `pattern + '#' + text`.)

**Counting prefix occurrences.** Each position i ends an occurrence of its longest border `pi[i]`, and of all shorter borders in its chain. Count the longest ones, then push counts down the chain `k → pi[k−1]` from long to short, and add 1 for the prefix itself.

**Period.** If the longest border has length b, then shifting the string by n − b maps it onto itself, so `n − b` is the smallest period.

## Practice problems

- [CF 126B — Password](https://codeforces.com/problemset/problem/126/B) — longest border that also appears in the middle.
- [CF 432D — Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) — all borders and their occurrence counts.
- [CF 1200E — Compress Words](https://codeforces.com/problemset/problem/1200/E) — prefix function on `word + '#' + suffix`.
