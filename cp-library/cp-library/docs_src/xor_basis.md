---
title: XOR basis (linear basis over GF(2))
level: Candidate Master
summary: Keep ≤ 60 numbers that generate every subset-XOR of what you inserted: max XOR, k-th XOR, "can I make x?".
---
## Part 1 — Using it (black box)

**In one line:** compresses any set of numbers into at most 60 "independent" ones that generate exactly the same XORs of subsets — then answers max subset XOR, "can I make x?", k-th XOR, and counts.

### When to use it

Problems where you may XOR together **any subset** of the given numbers:

- maximum XOR of a subset (classic);
- can a target x be obtained as the XOR of some subset? how many subsets give x? (2^(n − rank) if possible, else 0);
- number of distinct values obtainable = 2^rank;
- the k-th smallest obtainable XOR;
- **path XOR in graphs**: XOR of a path from u to v = XOR of any fixed path ⊕ any combination of cycle XORs → put cycle XORs into a basis, then minimise/maximise;
- splitting into segments with "no non-empty subset of segments has XOR 0" (answer = rank).

**Signals in the statement:** "XOR of a subset/subsequence", "any number of elements", "maximum XOR you can obtain", values < 2⁶⁰.

**Use something else when:** XOR of a **pair** or of a **subarray** → binary trie.

### Interface

`XorBasis<T, BITS>` handles values in `[0, 2^BITS)` — `<long long, 60>` for ≤ 10¹⁸, `<int, 30>` for ≤ 10⁹.

| Call / field | Meaning | Time |
|---|---|---|
| `XorBasis<long long, 60> xb;` | empty basis | |
| `xb.insert(x)` | add x; returns `true` if x was independent (rank grew) | O(BITS) |
| `xb.can_make(x)` | is x the XOR of some subset of inserted numbers? (0 is always makeable) | O(BITS) |
| `xb.max_xor()` / `xb.max_xor(s)` | maximum subset XOR / maximum of s ⊕ (subset XOR) | O(BITS) |
| `xb.min_xor_nonzero()` | smallest positive subset XOR (0 if nothing inserted) | O(BITS) |
| `xb.kth(k)` | k-th smallest distinct subset XOR, k = 0 → 0; −1 if k ≥ 2^rank | O(BITS²) |
| `xb.rank` | number of independent values; 2^rank distinct XORs | O(1) |
| `xb.merge(other)` | insert all of another basis | O(BITS²) |

### How to use it, step by step

1. Insert every number.
2. Ask what you need. Counting subsets that produce x: if `can_make(x)`, the answer is 2^(n − rank) (n = numbers inserted, the empty subset included), else 0.

### Worked example

*Problem:* n numbers. Print the rank, the maximum subset XOR, whether 1 and 6 can be made, all distinct obtainable XORs in increasing order, and how many subsets XOR to 6.

```example
// paste: xor_basis
int main() {
    int n;
    cin >> n;
    XorBasis<long long, 60> xb;
    for (int i = 0; i < n; i++) { long long x; cin >> x; xb.insert(x); }
    cout << xb.rank << ' ' << xb.max_xor() << '\n';
    cout << xb.can_make(1) << ' ' << xb.can_make(6) << '\n';
    for (long long k = 0; k < (1LL << xb.rank); k++) cout << xb.kth(k) << ' ';
    cout << '\n' << (xb.can_make(6) ? (1LL << (n - xb.rank)) : 0) << '\n';
}
```

```input
4
3 5 6 9
```

```output
3 15
0 1
0 3 5 6 9 10 12 15
2
```

(6 = 3 ⊕ 5, so only three of the four numbers are independent. The subsets with XOR 6 are {6} and {3, 5}.)

### Gotchas

- The empty subset (XOR 0) is counted by `kth(0)` and by the 2^(n − rank) formula; subtract it if the problem wants non-empty subsets and x = 0.
- Values must be < 2^BITS; with `BITS = 60` and `long long` that covers 10¹⁸.
- Insertion order doesn't matter for the span, but the stored basis vectors may differ.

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
