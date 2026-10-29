---
title: Implicit treap (rope)
level: Master
summary: A sequence you can cut and glue anywhere — insert, delete, reverse, add and sum on ranges in O(log n).
---
## Part 1 — Using it (black box)

**In one line:** a sequence (like a `vector`) where you can insert, delete, **reverse a range** and **cut/paste blocks** anywhere, while asking range sums/minimums — all in O(log n).

### When to use it

A segment tree assumes the positions never change. As soon as the problem changes the *order or length* of the array, you need a treap (an "implicit treap", also called a rope):

- insert an element at position p, delete the element at position p;
- reverse a[l..r];
- cyclic shift / rotate a[l..r], move a block to the front or the end ("cut and paste");
- all of that mixed with range sum, range min, range add.

**Signals in the statement:** "reverse the segment", "move the segment to the beginning", "insert x after position p", "the k-th element after some deletions", text-editor simulations.

**Use something else when:** the array's shape never changes → segment tree / lazy segment tree (3–5× faster); you only insert/erase by *value* and need order statistics → ordered set.

### Interface

Positions are 0-indexed; ranges are `[l, r)`. `T` needs `+`, `*` (by size), `min` and `numeric_limits` — use `long long` or `int`.

| Call | What it does / returns | Time (expected) |
|---|---|---|
| `ImplicitTreap<T> tr;` / `ImplicitTreap<T> tr(vec);` | empty / built from a vector | O(n log n) |
| `tr.size()` | number of elements | O(1) |
| `tr.insert(pos, x)` | x becomes the element at index pos (0 ≤ pos ≤ size) | O(log n) |
| `tr.erase(pos)` | delete the element at index pos | O(log n) |
| `tr.get(pos)` / `tr.set(pos, x)` | read / overwrite one element | O(log n) |
| `tr.reverse(l, r)` | reverse a[l..r) | O(log n) |
| `tr.add(l, r, v)` | a[i] += v for i in [l, r) | O(log n) |
| `tr.sum(l, r)` / `tr.min(l, r)` | range sum / minimum (non-empty range for min) | O(log n) |
| `tr.to_vector()` | the whole sequence | O(n) |
| `auto [A, B] = tr.split(tr.root, k)` | **low level**: cut the tree into the first k elements (A) and the rest (B) — node ids | O(log n) |
| `tr.root = tr.merge(A, B)` | glue A then B; you must assign the result back to `tr.root` | O(log n) |

### How to use it, step by step

1. Build from the initial array.
2. For standard operations call the methods directly.
3. For "move block [l, r) somewhere else", use `split` twice to get three pieces, then `merge` them in the new order and store the result in `tr.root` (see the example).
4. To add your own range statistic (e.g. max), add a field to `Node` and update `pull` and `apply_add`.

### Worked example

*Problem:* start with 1 2 3 4 5 6. Apply: reverse positions 2..5 (1-indexed), move the block 1..2 to the end, insert 100 at the front, add 10 to positions 1..3. Print the array and the sum of positions 2..4.

```example
// paste: treap
int main() {
    ImplicitTreap<long long> tr(vector<long long>{1, 2, 3, 4, 5, 6});
    tr.reverse(1, 5);                                   // 1-indexed 2..5 -> [1, 5)
    {   // move block [0, 2) to the end
        auto [A, rest] = tr.split(tr.root, 2);
        tr.root = tr.merge(rest, A);
    }
    tr.insert(0, 100);
    tr.add(0, 3, 10);
    for (long long x : tr.to_vector()) cout << x << ' ';
    cout << '\n' << tr.sum(1, 4) << ' ' << tr.min(0, tr.size()) << '\n';
}
```

```input
```

```output
110 14 13 2 6 1 5
29 1
```

(After reverse: 1 5 4 3 2 6 → move [1 5] to the end: 4 3 2 6 1 5 → insert 100: 100 4 3 2 6 1 5 → add 10 to the first three: 110 14 13 2 6 1 5.)

### Gotchas

- After a manual `split`/`merge` you **must** write `tr.root = ...`, otherwise the tree is lost.
- Expected O(log n) relies on random priorities; it's randomised by the clock, so worst cases are practically impossible.
- It's the slowest structure here (≈ 1 s for 4·10⁵ operations); avoid when a segment tree suffices.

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
