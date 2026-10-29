---
title: Manacher's algorithm (all palindromes)
level: Expert
summary: The longest palindrome centred at every position, in O(n); O(1) "is s[l..r) a palindrome?".
---
## Part 1 — Using it (black box)

```cpp
Manacher m(s);              // string or vector
m.odd[i];                   // # odd palindromes centred at i  (longest = 2*odd[i]-1, centred at i)
m.even[i];                  // # even palindromes centred between i-1 and i (longest = 2*even[i])
m.is_palindrome(l, r);      // s[l..r) palindrome?  O(1)
auto [start, len] = m.longest();
m.count();                  // total number of palindromic substrings (with positions)
```

| | Time |
|---|---|
| build | O(n) |
| queries | O(1) / O(n) for `longest`, `count` |

## Part 2 — How it works inside

**Naïve.** For every centre, expand outwards while characters match: O(n²) on "aaaa…".

**Mirror trick.** Keep the palindrome `[l, r]` that reaches farthest to the right. For a new centre i inside it, its mirror image is `j = l + r − i`. Inside the big palindrome, the neighbourhood of i is a mirror copy of the neighbourhood of j, so i's palindrome is at least as long as j's — **as long as it stays inside [l, r]**. So start with `k = min(odd[j], r − i + 1)` and only then try to expand. If i's palindrome passes r, it becomes the new rightmost one.

Every expansion step moves r to the right, and r only increases — total O(n), the same argument as the Z-function.

**Even palindromes.** Same algorithm with centres between characters (`even[i]` centred between i−1 and i).

**Palindrome query.** s[l..r) is a palindrome iff the maximum palindrome at its centre is at least as long as the range — one lookup.

## Practice problems

- [CF 1326D2 — Prefix-Suffix Palindrome (Hard version)](https://codeforces.com/problemset/problem/1326/D2) — longest palindromic prefix of the middle part.
- [CF 17E — Palisection](https://codeforces.com/problemset/problem/17/E) — count crossing palindrome pairs with difference arrays over Manacher radii.
- [CF 7D — Palindrome Degree](https://codeforces.com/problemset/problem/7/D) — palindromic prefixes (Manacher or hashing).
