---
title: String hashing (rolling hash)
level: Specialist
summary: Compare any two substrings in O(1) after O(n) preprocessing; mod 2⁶¹−1 with a random base (hack-proof).
---
## Part 1 — Using it (black box)

**When to use.** Fast substring equality: find repeats, compare a substring to its reverse (palindromes), count distinct substrings of a fixed length, longest common prefix by binary search, concatenations.

```cpp
StringHash h(s);                    // s: string or vector<int>
h.get(l, r);                        // hash of s[l..r)
h.get(a, a + len) == h.get(b, b + len);     // substring equality
StringHash::combine(h1, h2, len2);  // hash of (string with hash h1) + (string with hash h2, length len2)
lcp(h, i, h2, j);                   // longest common prefix of s[i..] and t[j..], O(log n)
// palindrome check of s[l..r): build StringHash rh(reversed s) and compare
//   h.get(l, r) == rh.get(n - r, n - l)
```

| Operation | Time |
|---|---|
| build | O(n) |
| `get`, `combine` (with cached powers) | O(1) |
| `lcp` | O(log n) |

> **Gotchas.** Hashes can collide in theory; with modulus 2⁶¹−1 and a random base the chance is ≈ n²/2⁶¹ — negligible. Different `StringHash` objects share the same base, so you can compare hashes across strings.

## Part 2 — How it works inside

**A string as a number.** Read the string as digits of a number in base B: "abc" → a·B² + b·B + c, computed modulo a big prime M. Equal strings give equal numbers; different strings almost never do (if B is random).

**Prefix hashes.** `pre[i]` = hash of the first i characters, built by `pre[i+1] = pre[i]·B + s[i]`. The hash of s[l..r) is `pre[r] − pre[l]·B^(r−l)`: shift the prefix up by the length so it lines up, then subtract — exactly like extracting digits 3–5 of a decimal number: 12345678 − 12·10⁶ = 345678 → take the top part.

**Why 2⁶¹ − 1.** It's a prime, large enough that collisions are hopeless, and multiplying mod it is fast: split the 122-bit product into high and low 61-bit parts and add them (because 2⁶¹ ≡ 1). The random base (chosen at runtime) means nobody can prepare an anti-hash test in advance — fixed bases like 31 mod 10⁹+7 are regularly hacked on Codeforces.

**+1 per character.** Characters are mapped to value + 1 so that the zero character doesn't make "a" and "aa" hash alike in some encodings.

**LCP by binary search.** Two suffixes agree on a prefix of length L iff their hashes of length L are equal; that's monotone in L, so binary search.

## Practice problems

- [CF 1200E — Compress Words](https://codeforces.com/problemset/problem/1200/E) — longest suffix-prefix overlap while merging.
- [CF 514C — Watto and Mechanism](https://codeforces.com/problemset/problem/514/C) — hash every one-letter change.
- [CF 271D — Good Substrings](https://codeforces.com/problemset/problem/271/D) — distinct substrings with a constraint, via hashes.
