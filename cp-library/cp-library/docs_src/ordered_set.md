---
title: Ordered set (order statistics tree)
level: Specialist
summary: A std::set that can also answer "k-th smallest" and "how many are smaller than x" in O(log n).
---
## Part 1 — Using it (black box)

**When to use.** You need a dynamic sorted set with rank queries: median of a changing set, "position of x if sorted", counting smaller elements to the left online.

```cpp
ordered_set<int> s;              // like set<int>
s.insert(x);  s.erase(x);  s.find(x);  s.lower_bound(x);
*s.find_by_order(k);             // k-th smallest (0-indexed); s.end() if k >= size
s.order_of_key(x);               // number of elements < x

OrderedMultiset<int> ms;         // duplicates allowed
ms.insert(x);  ms.erase(x);      // erase ONE copy
ms.kth(k);  ms.count_less(x);  ms.count_less_equal(x);  ms.count(x);  ms.size();

ordered_map<int, string> om;     // map with ranks too
```

| Operation | Time |
|---|---|
| insert, erase, find, lower_bound | O(log n) |
| `find_by_order`, `order_of_key` | O(log n) |

> **Gotchas.** GCC only (fine on Codeforces). It is about 2–3× slower than `std::set`. `ordered_set<int>` ignores duplicates — use `OrderedMultiset` (which stores `(value, unique id)` pairs) when they matter. Its two `#include` lines are part of the snippet because they're not in the template.

## Part 2 — How it works inside

**Augmented balanced BST.** It is a red-black tree (like `std::set`), but each node additionally stores the **size of its subtree**. The policy `tree_order_statistics_node_update` keeps these sizes correct after every rotation.

**k-th smallest.** At a node, let L = size of the left subtree. If k < L, the answer is in the left subtree; if k == L, it's this node; otherwise go right looking for the (k − L − 1)-th. One root-to-leaf walk: O(log n).

**order_of_key(x).** Walk down searching for x; every time you go *right*, everything in the left subtree plus the node itself is smaller than x — add `L + 1`.

**Multiset trick.** A set can't hold duplicates, so we store pairs `(value, id)` with a fresh id each insert. Pairs compare by value first, so ranks work as for a multiset; `(x, −1)` is smaller than every real copy of x and `(x, next_id)` is larger, which gives `count_less` and `count_less_equal`.

## Practice problems

- [CF 1354D — Multiset](https://codeforces.com/problemset/problem/1354/D) — insert, remove k-th (tight memory; a BIT also works).
- [CF 459D — Pashmak and Parmida's problem](https://codeforces.com/problemset/problem/459/D) — count pairs with an order-statistics structure.
- [CF 1915F — Greetings](https://codeforces.com/problemset/problem/1915/F) — count nested segments with order_of_key.
