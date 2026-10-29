---
title: Prefix function & KMP
level: Specialist
summary: For every prefix, its longest border; find all occurrences of a pattern in O(n + m); count prefix occurrences; string period.
---
## Part 1 — Using it (black box)

**In one line:** for every prefix of a string, the length of its longest "border" (a proper prefix that is also a suffix) — which gives exact pattern search (KMP), periods and prefix counts in O(n).

### When to use it

- **Find all occurrences** of a pattern in a text, deterministically, in O(|text| + |pattern|) (`kmp_find`).
- **Periods**: the smallest p with s[i] = s[i + p] — "is the string a repetition of a smaller block?" (it is iff n % p == 0).
- **Borders**: all lengths k where the prefix of length k equals the suffix of length k (follow `pi[n−1], pi[pi[n−1]−1], …`).
- **How often each prefix occurs** in the string (`prefix_occurrences`).
- Online matching: process the text one character at a time with a small state (the current matched length) — also the basis of DP "strings that don't contain the pattern".

**Signals in the statement:** "find all occurrences", "the shortest string that repeated gives s", "prefix that is also a suffix", "how many times does each prefix occur".

**Use something else when:** many patterns at once → Aho-Corasick; comparing arbitrary substrings → hashing; Z-function solves most of the same problems (choose the one you find clearer).

### Interface

All functions accept `std::string` or `vector<T>`.

| Call | Returns | Time |
|---|---|---|
| `prefix_function(s)` | `vector<int> pi`: `pi[i]` = length of the longest proper prefix of s[0..i] that is also a suffix of s[0..i] | O(n) |
| `kmp_find(text, pattern)` | starting positions (0-indexed) of all occurrences, overlapping ones included | O(|text| + |pattern|) |
| `prefix_occurrences(s)` | `cnt` of size n + 1: `cnt[k]` = how many times the prefix of length k occurs in s (`cnt[0] = 0`) | O(n) |
| `smallest_period(s)` | smallest p ≥ 1 with s[i] = s[i + p] for all valid i | O(n) |

### How to use it, step by step

1. For search: `auto pos = kmp_find(text, pattern);` — convert to 1-indexed when printing.
2. For periods: `p = smallest_period(s)`; s is a repetition of `s.substr(0, p)` iff `n % p == 0`.
3. For borders: start with `k = pi[n − 1]` and repeat `k = pi[k − 1]` while k > 0 — every k visited is a border length.

### Worked example

*Problem:* print the prefix function of s, every position (1-indexed) where p occurs in s, the smallest period of s, all border lengths of s, and how many times each prefix of s occurs.

```example
// paste: prefix_function
int main() {
    string s, p;
    cin >> s >> p;
    for (int x : prefix_function(s)) cout << x << ' ';
    cout << '\n';
    for (int pos : kmp_find(s, p)) cout << pos + 1 << ' ';
    cout << '\n' << smallest_period(s) << '\n';
    auto pi = prefix_function(s);
    for (int k = pi.back(); k > 0; k = pi[k - 1]) cout << k << ' ';
    cout << '\n';
    auto cnt = prefix_occurrences(s);
    for (size_t k = 1; k < cnt.size(); k++) cout << cnt[k] << ' ';
    cout << '\n';
}
```

```input
abacaba aba
```

```output
0 0 1 0 1 2 3
1 5
4
3 1
4 2 2 1 1 1 1
```

(Borders of "abacaba": "aba" and "a". The prefix "a" occurs 4 times, "ab" and "aba" twice, longer prefixes once.)

### Gotchas

- `pi` uses 0-indexed positions and *lengths*; `pi[i] − 1` is an index, `pi[i]` a length — easy to mix up.
- `kmp_find` reports overlapping occurrences ("aa" in "aaaa" → 0, 1, 2).
- The period found is the smallest one even if it doesn't divide n ("abcab" has period 3).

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
