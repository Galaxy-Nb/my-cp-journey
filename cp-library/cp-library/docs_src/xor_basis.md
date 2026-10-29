---
title: XOR basis (linear basis over GF(2))
level: Candidate Master
summary: Keep ≤ 60 numbers that generate every subset-XOR of what you inserted: max XOR, k-th XOR, "can I make x?".
---
## Part 1 — Using it (black box)

**When to use.** Questions about XORs of **subsets** (not just pairs): maximum subset XOR, whether a value is a subset XOR, how many distinct subset XORs, XOR of cycles in a graph (path XOR problems).

```cpp
XorBasis<long long, 60> xb;     // numbers < 2^60
xb.insert(x);                   // true if x added something new
xb.can_make(x);                 // is x the XOR of some subset?
xb.max_xor();  xb.max_xor(s);   // max subset XOR (or of s ^ subset)
xb.min_xor_nonzero();
xb.kth(k);                      // k-th smallest distinct subset XOR (k = 0 -> 0), -1 if too big
xb.rank;                        // 2^rank distinct subset XORs
xb.merge(other);
```

| Operation | Time |
|---|---|
| `insert`, `can_make`, `max_xor` | O(BITS) |
| `kth` | O(BITS²) |

## Part 2 — How it works inside

**XOR is addition of bit-vectors mod 2.** The subset XORs of a set of numbers form a *vector space* over GF(2) (the field {0, 1}). Every vector space has a *basis*: a few independent vectors whose combinations give everything. With 60 bits, a basis has at most 60 vectors.

**Row-echelon form.** We keep `b[i]` = a basis vector whose highest set bit is i (or 0). To insert x, scan from the top bit: if bit i is set and `b[i]` exists, XOR it away; if `b[i]` doesn't exist, store x there. If x becomes 0, it was already representable. This is Gaussian elimination, one row at a time.

**Max XOR (greedy).** From the top bit down: if XORing `b[i]` makes the running value larger, do it. Higher bits dominate lower ones, and each `b[i]` only affects bits ≤ i, so the decision for bit i is never undone.

**k-th smallest.** First *reduce* the basis so each pivot bit appears in only one vector. Then the 2^rank combinations are ordered exactly like binary numbers: the j-th basis vector (by pivot) plays the role of bit j of k.

**Graph trick.** For "minimum/maximum XOR path from 1 to n": take any path's XOR, then you can add any cycle's XOR freely. Insert all fundamental-cycle XORs (from a DFS tree) into a basis and optimise the path value with it.

## Practice problems

- [CF 1101G — (Zero XOR Subset)-less](https://codeforces.com/problemset/problem/1101/G) — answer = rank of prefix XORs.
- [CF 845G — Shortest Path Problem?](https://codeforces.com/problemset/problem/845/G) — path XOR + cycle basis.
- [CF 959F — Mahmoud and Ehab and yet another xor task](https://codeforces.com/problemset/problem/959/F) — count subsets with given XOR via rank.
