---
title: Binary trie (XOR trie)
level: Expert
summary: A multiset of integers that answers max XOR, min XOR, k-th smallest and "how many XORs are below L" in O(bits).
---
## Part 1 — Using it (black box)

**In one line:** a multiset of integers stored bit by bit, which answers "which stored number gives the biggest (or smallest) XOR with x?" in O(bits).

### When to use it

XOR doesn't behave like ordinary comparison — sorting doesn't help with "maximise a XOR b". A binary trie does, because XOR is decided bit by bit from the top.

- **maximum XOR of two elements** in an array (insert all, query each);
- **maximum XOR subarray**: XOR of a[l..r] = prefix[r+1] ⊕ prefix[l], so insert prefix XORs and query each new prefix;
- **count subarrays whose XOR is < k** (`count_xor_less` on prefix XORs);
- a dynamic multiset with "max XOR with x" queries and deletions;
- k-th smallest in a multiset of integers (`kth`).

**Signals in the statement:** "XOR" together with "maximum", "minimum", "count pairs", "less than k"; values < 2³⁰ or < 2⁶⁰.

**Use something else when:** you need XORs of **subsets**, not pairs → XOR basis.

### Interface

Template: `BinaryTrie<T, BITS>` — numbers must be in `[0, 2^BITS)`. Use `<int, 30>` for values ≤ 10⁹, `<long long, 60>` for ≤ 10¹⁸.

| Call | What it does / returns | Time |
|---|---|---|
| `BinaryTrie<int, 30> bt;` | empty | O(1) |
| `bt.insert(x)` / `bt.insert(x, times)` | add x (duplicates allowed) | O(BITS) |
| `bt.erase(x)` | remove one copy; `false` if absent | O(BITS) |
| `bt.count(x)`, `bt.size()` | copies of x / total elements | O(BITS) / O(1) |
| `bt.max_xor(x)` | max over stored y of `x ^ y` — **set must be non-empty** | O(BITS) |
| `bt.min_xor(x)` | min over stored y of `x ^ y` (non-empty) | O(BITS) |
| `bt.kth(k)` | k-th smallest stored value, 0-indexed (`k < size()`) | O(BITS) |
| `bt.count_xor_less(x, L)` | number of stored y with `(x ^ y) < L` | O(BITS) |

### How to use it, step by step

1. Choose BITS from the maximum value.
2. For pair problems, insert as you scan and query *before* inserting the current element (to avoid pairing an element with itself), or insert all first if pairs (i, i) are allowed.
3. For subarray problems, work with prefix XORs and insert prefix 0 first.

### Worked example

*Problem:* print the maximum XOR of any subarray, and the number of subarrays whose XOR is less than k.

```example
// paste: binary_trie
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    BinaryTrie<int, 30> bt;
    bt.insert(0);                         // prefix XOR of the empty prefix
    int prefix = 0, best = 0;
    long long below_k = 0;
    for (int x : a) {
        prefix ^= x;
        best = max(best, bt.max_xor(prefix));         // best subarray ending here
        below_k += bt.count_xor_less(prefix, k);      // subarrays ending here with xor < k
        bt.insert(prefix);
    }
    cout << best << ' ' << below_k << '\n';
}
```

```input
4 3
1 2 3 4
```

```output
7 4
```

(Subarray XORs: 1, 2, 3, 4, 1⊕2=3, 2⊕3=1, 3⊕4=7, 1⊕2⊕3=0, 2⊕3⊕4=5, 1⊕2⊕3⊕4=4 → max 7; the values below 3 are 1, 2, 1 and 0 → 4 subarrays.)

### Gotchas

- `max_xor` / `min_xor` on an empty trie assert — insert something (often 0) first.
- Negative numbers aren't supported; XOR problems use non-negative values anyway.
- Memory: up to (inserts × BITS) nodes × 12 bytes — 2·10⁵ × 30 ≈ 72 MB in the worst case; use the smallest BITS that fits.

## Part 2 — How it works inside

It is a trie whose alphabet is {0, 1}, reading each number from the **most significant bit** down. Every root-to-leaf path is one number; each node counts how many stored numbers pass through it.

**Max XOR — greedy from the top bit.** A higher bit is worth more than all lower bits together (2ᵇ > 2ᵇ⁻¹ + … + 1). So at each level, try to go to the child with the **opposite** bit of x (that makes this XOR bit 1). If that child is empty, take the same bit. The first choice locks in the most valuable bit, the next the second most, and so on. Min XOR is the same but preferring the **same** bit.

**count_xor_less(x, L).** Walk down following L's bits. At bit b:

- if L has a 1, every y whose bit equals x's bit makes the XOR bit 0 < 1, so that whole subtree counts → add its size, then continue into the other child (XOR bit 1, still tied with L);
- if L has a 0, the XOR bit must be 0 to stay tied → follow the child equal to x's bit.

**kth.** Like a Fenwick/order-statistics descent: if the 0-child holds more than k values go there, otherwise subtract and go to the 1-child.

**Erase** just decrements counters along the path (insert with −1); empty nodes are treated as missing.

## Practice problems

- [CF 706D — Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) — insert / erase / max xor.
- [CF 923C — Perfect Security](https://codeforces.com/problemset/problem/923/C) — greedy min xor with deletions.
- [CF 817E — Choosing The Commander](https://codeforces.com/problemset/problem/817/E) — count_xor_less.
