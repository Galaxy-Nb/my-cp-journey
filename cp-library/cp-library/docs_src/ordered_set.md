---
title: Ordered set (order statistics tree)
level: Specialist
summary: A std::set that can also answer "k-th smallest" and "how many are smaller than x" in O(log n).
---
## Part 1 — Using it (black box)

**In one line:** a `std::set` that can also tell you **the k-th smallest element** and **how many elements are smaller than x**, both in O(log n).

### When to use it

`std::set` keeps elements sorted, but can't answer "what is at position k?" or "what is the rank of x?" without walking through it (O(n)). The GNU order-statistics tree adds exactly those two operations.

**Signals in the statement:**

- a set changes (insert/delete) and you need the **median** or the **k-th** element;
- "for each element, how many elements before it are smaller/greater" — online, or with values up to 10⁹ (no compression needed);
- "remove the k-th person" (Josephus-style simulations);
- counting nested/overlapping intervals while sweeping.

**Use something else when:** values are small integers or can be compressed offline → Fenwick tree with `lower_bound` (faster, less memory); you need range sums too → segment tree/treap.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `ordered_set<T> s;` | empty set of distinct values (`ordered_set<T, greater<T>>` for descending) | |
| `s.insert(x)`, `s.erase(x)`, `s.count(x)`, `s.find(x)`, `s.lower_bound(x)`, `s.size()`, iteration | exactly like `std::set` | O(log n) |
| `*s.find_by_order(k)` | the k-th smallest element, **0-indexed**; returns `s.end()` if k ≥ size | O(log n) |
| `s.order_of_key(x)` | number of elements **strictly smaller** than x (x need not be present) | O(log n) |
| `ordered_map<K, V> m;` | the same for a map (`m[k]`, `find_by_order` gives pair iterators) | O(log n) |
| `OrderedMultiset<T> ms;` | allows duplicates | |
| `ms.insert(x)` / `ms.erase(x)` | add one copy / remove **one** copy (returns false if absent) | O(log n) |
| `ms.kth(k)` | k-th smallest, 0-indexed | O(log n) |
| `ms.count_less(x)`, `ms.count_less_equal(x)`, `ms.count(x)`, `ms.size()` | ranks and counts | O(log n) |

### How to use it, step by step

1. Paste `ordered_set.cpp` (it includes two GNU headers — that's intended; Codeforces' GCC has them).
2. If values can repeat, use `OrderedMultiset<T>`; otherwise `ordered_set<T>`.
3. For the median of a set of size s: `kth((s − 1) / 2)` (lower median).

### Worked example

*Problem:* process commands `+ x` (insert), `- x` (delete one copy), `? k` (print the k-th smallest, 1-indexed), `< x` (how many elements are smaller than x). Values may repeat.

```example
// paste: ordered_set
int main() {
    int q;
    cin >> q;
    OrderedMultiset<long long> ms;
    while (q--) {
        char op;
        long long x;
        cin >> op >> x;
        if (op == '+') ms.insert(x);
        else if (op == '-') ms.erase(x);
        else if (op == '?') cout << ms.kth(x - 1) << '\n';
        else cout << ms.count_less(x) << '\n';
    }
    cout << "size " << ms.size() << '\n';
}
```

```input
8
+ 5
+ 1
+ 5
+ 9
? 3
< 6
- 5
? 3
```

```output
5
3
9
size 3
```

### Gotchas

- `ordered_set<int>` **silently ignores** duplicates (like `std::set`). Use `OrderedMultiset` when counts matter.
- `find_by_order(k)` with k ≥ size returns `end()` — dereferencing it is undefined behaviour.
- About 2–3× slower than `std::set` and uses more memory; for 10⁶ operations it's still fine.

## Part 2 — How it works inside

**Augmented balanced BST.** It is a red-black tree (like `std::set`), but each node additionally stores the **size of its subtree**. The policy `tree_order_statistics_node_update` keeps these sizes correct after every rotation.

**k-th smallest.** At a node, let L = size of the left subtree. If k < L, the answer is in the left subtree; if k == L, it's this node; otherwise go right looking for the (k − L − 1)-th. One root-to-leaf walk: O(log n).

**order_of_key(x).** Walk down searching for x; every time you go *right*, everything in the left subtree plus the node itself is smaller than x — add `L + 1`.

**Multiset trick.** A set can't hold duplicates, so we store pairs `(value, id)` with a fresh id each insert. Pairs compare by value first, so ranks work as for a multiset; `(x, −1)` is smaller than every real copy of x and `(x, next_id)` is larger, which gives `count_less` and `count_less_equal`.

## Practice problems

- [CF 1354D — Multiset](https://codeforces.com/problemset/problem/1354/D) — insert, remove k-th (tight memory; a BIT also works).
- [CF 459D — Pashmak and Parmida's problem](https://codeforces.com/problemset/problem/459/D) — count pairs with an order-statistics structure.
- [CF 1915F — Greetings](https://codeforces.com/problemset/problem/1915/F) — count nested segments with order_of_key.
