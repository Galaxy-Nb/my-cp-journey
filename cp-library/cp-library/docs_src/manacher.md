---
title: Manacher's algorithm (all palindromes)
level: Expert
summary: The longest palindrome centred at every position, in O(n); O(1) "is s[l..r) a palindrome?".
---
## Part 1 — Using it (black box)

**In one line:** finds, for every centre of the string, the longest palindrome around it — all in O(n) — so palindrome questions become O(1).

### When to use it

- the **longest palindromic substring**;
- the **number of palindromic substrings** (counted by position);
- "is s[l..r] a palindrome?" for many queries (O(1) each after preprocessing);
- the longest palindromic **prefix/suffix** (check `is_palindrome(0, r)` for each r);
- counting palindromes starting/ending at each position (difference arrays over the radii).

**Signals in the statement:** "palindrome" with n up to 10⁶, or many palindrome queries; O(n²) expansion around centres is too slow.

**Use something else when:** you need *distinct* palindromes or palindromic factorisation → palindromic tree; simple one-off checks → just compare with the reverse.

### Interface

Works with `std::string` or `vector<T>`.

| Call / field | Meaning | Time |
|---|---|---|
| `Manacher m(s)` | preprocess | O(n) |
| `m.odd[i]` | number of odd-length palindromes centred at i; the longest has length `2·odd[i] − 1` and starts at `i − odd[i] + 1` | O(1) |
| `m.even[i]` | number of even-length palindromes centred between i−1 and i; the longest has length `2·even[i]` and starts at `i − even[i]` | O(1) |
| `m.is_palindrome(l, r)` | is s[l..r) a palindrome? | O(1) |
| `m.longest()` | `pair{start, length}` of a longest palindromic substring | O(n) |
| `m.count()` | number of palindromic substrings (each position pair counted once) | O(n) |

### How to use it, step by step

1. `Manacher m(s);`
2. For 1-indexed inclusive queries "l r" call `m.is_palindrome(l − 1, r)`.
3. Use `longest()` / `count()` or read `odd` / `even` for custom counting.

### Worked example

*Problem:* print the longest palindromic substring, the number of palindromic substrings, and answer queries "is s[l..r] a palindrome?".

```example
// paste: manacher
int main() {
    string s;
    int q;
    cin >> s >> q;
    Manacher m(s);
    auto [start, len] = m.longest();
    cout << s.substr(start, len) << ' ' << m.count() << '\n';
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << (m.is_palindrome(l - 1, r) ? "yes" : "no") << '\n';
    }
}
```

```input
abacabad 3
1 7
2 4
3 6
```

```output
abacaba 13
yes
no
no
```

(The 13 palindromes: 8 single letters, "aba" ×2, "aca", "bacab", "abacaba".)

### Gotchas

- `count()` counts *occurrences* (positions), not distinct palindromes — "aa" in "aaa" counts twice.
- `odd[i] ≥ 1` always (the single character), `even[i]` may be 0.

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
