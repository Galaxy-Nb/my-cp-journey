---
title: String hashing (rolling hash)
level: Specialist
summary: Compare any two substrings in O(1) after O(n) preprocessing; mod 2⁶¹−1 with a random base (hack-proof).
---
## Part 1 — Using it (black box)

**In one line:** turns every substring into a number (its hash) so that "are these two substrings equal?" is answered in O(1) after O(n) preparation.

### When to use it

Comparing two substrings character by character costs O(length). With prefix hashes, each comparison is a single number comparison. That makes many string problems simple and fast:

- does a pattern occur at position i? (compare hashes — an alternative to KMP);
- count **distinct substrings of a fixed length** (put hashes in a set);
- is s[l..r) a palindrome? (compare with the hash of the reversed string);
- longest common prefix of two suffixes by binary search (`lcp`) → compare substrings lexicographically, suffix-array-like tricks;
- longest repeated / common substring with binary search on the length;
- hashing concatenations (`combine`), e.g. when merging words.

**Signals in the statement:** many substring comparisons, n up to 10⁶, "distinct substrings of length k", palindromic substrings with queries, "is the string periodic".

**Use something else when:** you need guaranteed-exact matching (prefix function / Z-function are deterministic); very many patterns at once → Aho-Corasick.

### Interface

Positions are 0-indexed, ranges half-open `[l, r)`. Works for `std::string` and `vector<int/long long>` (e.g. arrays of numbers).

| Call | Meaning | Time |
|---|---|---|
| `StringHash h(s)` | prefix hashes of s (mod 2⁶¹ − 1, random base chosen once per run) | O(n) |
| `h.get(l, r)` | hash of s[l..r) (an `unsigned long long`) | O(1) |
| `h.get(l1, r1) == h.get(l2, r2)` | substring equality (for equal lengths) — also across different `StringHash` objects | O(1) |
| `h.size()` | length of s | O(1) |
| `StringHash::combine(ha, hb, len_b)` | hash of the concatenation of strings with hashes ha and hb (hb's string has length len_b) | O(log len_b) |
| `lcp(h1, i, h2, j)` | length of the longest common prefix of s1[i..] and s2[j..] | O(log n) |

### How to use it, step by step

1. Build `StringHash h(s);` (and `StringHash rh(reversed s)` for palindrome checks).
2. Convert 1-indexed inclusive ranges to `[l − 1, r)`.
3. Compare hashes of equal-length pieces. For palindromes, s[l..r) is a palindrome iff `h.get(l, r) == rh.get(n − r, n − l)`.

### Worked example

*Problem:* string s and q queries "l1 r1 l2 r2" (1-indexed, inclusive): are the two substrings equal? Then print the number of distinct substrings of length 3, whether s is a palindrome, and the LCP of s and its suffix starting at position 5.

```example
// paste: string_hashing
int main() {
    string s;
    int q;
    cin >> s >> q;
    int n = s.size();
    StringHash h(s);
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        bool eq = (r1 - l1 == r2 - l2) && h.get(l1 - 1, r1) == h.get(l2 - 1, r2);
        cout << (eq ? "equal" : "different") << '\n';
    }
    set<unsigned long long> seen;
    for (int i = 0; i + 3 <= n; i++) seen.insert(h.get(i, i + 3));
    string rev(s.rbegin(), s.rend());
    StringHash rh(rev);
    cout << seen.size() << ' ' << (h.get(0, n) == rh.get(0, n) ? "palindrome" : "not palindrome") << ' '
         << lcp(h, 0, h, 4) << '\n';
}
```

```input
abacaba 3
1 3 5 7
2 3 4 5
1 1 7 7
```

```output
equal
different
equal
4 palindrome 3
```

### Gotchas

- Hash equality can in theory be a collision; with a 61-bit modulus and a random base the probability is about n²/2⁶¹ — negligible even for 10⁶-length strings.
- Compare only substrings of the **same length** (different lengths can share a hash value).
- Don't use fixed small bases/moduli (like 31 mod 10⁹+7) on Codeforces — those get hacked; this implementation is safe.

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
