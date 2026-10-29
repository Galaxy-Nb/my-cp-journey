---
title: Implicit treap (rope)
level: Master
summary: A sequence you can cut and glue anywhere — insert, delete, reverse, add and sum on ranges in O(log n).
---
## Part 1 — Using it (black box)

**When to use.** The array itself changes shape: insert/delete in the middle, **reverse a range**, move a block to another place (cut & paste), rotate a range — while also asking range sums/minimums. A segment tree can't do insertions or reversals; a treap can.

```cpp
ImplicitTreap<long long> tr(a);    // or empty: ImplicitTreap<long long> tr;
tr.insert(pos, x);                 // x becomes element number pos
tr.erase(pos);
tr.get(pos);  tr.set(pos, x);
tr.reverse(l, r);                  // reverse a[l..r)
tr.add(l, r, v);                   // a[i] += v on [l, r)
tr.sum(l, r);  tr.min(l, r);
tr.size();  tr.to_vector();

// cut & paste block [l, r) to the front:
auto [A, BC] = tr.split(tr.root, l);
auto [B, C] = tr.split(BC, r - l);
tr.root = tr.merge(B, tr.merge(A, C));
```

| Operation | Time (expected) |
|---|---|
| every operation above | O(log n) |
| `to_vector` | O(n) |

> **Gotchas.** Constant factor is ~5× a segment tree; for n = 2·10⁵ and 2·10⁵ operations expect ≈ 0.3–1 s. The recursion depth is O(log n) on average, so no stack problems. Add your own fields (max, hash…) in `Node`, `pull`, `push`.

## Part 2 — How it works inside

**Treap = tree + heap.** Each node gets a random *priority*. The tree is ordered like a binary search tree by **position** (in-order traversal gives the array), and like a heap by priority (parent's priority > children's). Random priorities make the tree look like a random BST, whose height is O(log n) with high probability.

**Implicit keys.** We never store positions — they would all shift after an insertion. Instead each node stores the **size** of its subtree; the position of a node = size of everything to its left. That's why it's called *implicit*.

**Two primitives do everything:**

- `split(v, k)` → (first k elements, the rest). At node v with left size L: if k ≤ L, the cut is inside the left subtree, so split it and v keeps the right piece as its new left child; otherwise split the right subtree with k − L − 1.
- `merge(a, b)` (all of a before all of b) → whichever root has the higher priority stays on top, and we merge the other tree into its inner side.

Every operation is "split into pieces, work on the middle piece's root, merge back". Reverse [l, r): split out the middle and toggle its `rev` flag.

**Lazy flags.** Like the lazy segment tree, work is postponed. `add` is applied to a node's own value/sum/min at once and remembered for its children; `rev` means "this subtree still has to be mirrored". Both are handed down only when `push(v)` runs — right before we look inside v (push swaps v's two children and passes the flags on). `pull` recomputes size, sum and min from the children.

## Practice problems

- [CF 702F — T-Shirts](https://codeforces.com/problemset/problem/702/F) — treap with lazy subtract and split/merge by value.
- [CF 863D — Yet Another Array Queries Problem](https://codeforces.com/problemset/problem/863/D) — cyclic shifts and reversals of ranges.
- [CF 899F — Letters Removing](https://codeforces.com/problemset/problem/899/F) — delete by position, find by value.
