---
title: Binary trie (XOR trie)
level: Expert
summary: A multiset of integers that answers max XOR, min XOR, k-th smallest and "how many XORs are below L" in O(bits).
---
## Part 1 — Using it (black box)

**When to use.** Anything with "maximise / count `x XOR y`" over a set: maximum XOR of a pair, maximum XOR subarray (insert prefix XORs), count subarrays with XOR < k.

```cpp
BinaryTrie<int, 30> bt;        // values in [0, 2^30); use <long long, 60> for 64-bit
bt.insert(x);  bt.erase(x);  bt.count(x);  bt.size();
bt.max_xor(x);                 // max over stored y of x ^ y (set must be non-empty)
bt.min_xor(x);                 // min over stored y of x ^ y
bt.kth(k);                     // k-th smallest stored value, 0-indexed
bt.count_xor_less(x, L);       // how many stored y have (x ^ y) < L
```

| Operation | Time |
|---|---|
| all operations | O(BITS) |
| memory | ≤ (inserts × BITS + 1) nodes |

> **Gotcha.** Max XOR of a subarray: insert prefix XOR 0 first, then for each prefix p query `max_xor(p)` before inserting p.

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
