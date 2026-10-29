---
title: Mo's algorithm
level: Candidate Master
summary: Answer many offline range queries when you can only add/remove one element at a time — O((n + q)·√n) moves.
---
## Part 1 — Using it (black box)

**In one line:** answers many range questions offline by moving a window one element at a time, in a clever order that keeps the total movement around n·√q.

### When to use it

Some range questions are easy to maintain when the range grows or shrinks by **one** element, but impossible to merge from two halves (so no segment tree). For example:

- number of **distinct** values in a[l..r];
- number of pairs of equal elements in a[l..r];
- Σ cnt[v]² · v over the values in the range ("power" of a subarray);
- the most frequent value's count (with extra tricks);
- the same on trees, using the Euler tour order.

**Requirements:** all queries are known in advance (**offline**), the array does **not** change (a variant with updates exists but isn't included), and add/remove are O(1).

**Signals in the statement:** n, q ≤ 10⁵–2·10⁵, a time limit of 2–4 s, range queries with "distinct", "frequency", "pairs".

**Use something else when:** the answer is a sum/min/max → segment tree; you need answers online → persistent segment tree; distinct count only → also doable offline with a Fenwick tree in O(n log n).

### Interface

```cpp
mo_run_simple(n, queries, add, remove, answer);
mo_run(n, queries, add_left, add_right, remove_left, remove_right, answer);
```

| Parameter | Meaning |
|---|---|
| `n` | array length |
| `queries` | `vector<pair<int,int>>`, each `{l, r}` **half-open** `[l, r)`, 0-indexed |
| `add(i)` | element i enters the window — update your global state |
| `remove(i)` | element i leaves the window |
| `answer(qi)` | called when the window is exactly `queries[qi]`; store your current answer into `ans[qi]` |
| `mo_run` version | separate callbacks for the left and right ends, when the side matters (e.g. maintaining an ordered structure) |

Time: O((n + q)·√n) calls of add/remove, plus sorting the queries.

### How to use it, step by step

1. Read all queries and convert them to 0-indexed half-open `{l − 1, r}`.
2. Create your global state (count arrays, current answer) before calling.
3. Write `add` / `remove` so they update the current answer in O(1).
4. In `answer(qi)`, save the current answer into `ans[qi]`.
5. After `mo_run_simple` returns, print `ans` in the original order.

### Worked example

*Problem:* for each query "l r" print the number of distinct values in a[l..r] and the number of pairs of equal elements.

```example
// paste: mo_algorithm
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;            // values 0..100000
    vector<pair<int, int>> qs(q);
    for (auto& [l, r] : qs) { cin >> l >> r; l--; }   // [l-1, r)
    vector<int> cnt(100001, 0);
    int distinct = 0;
    long long pairs = 0;
    vector<pair<int, long long>> ans(q);
    mo_run_simple(n, qs,
        [&](int i) { pairs += cnt[a[i]]; if (cnt[a[i]]++ == 0) distinct++; },
        [&](int i) { if (--cnt[a[i]] == 0) distinct--; pairs -= cnt[a[i]]; },
        [&](int qi) { ans[qi] = {distinct, pairs}; });
    for (auto [d, p] : ans) cout << d << ' ' << p << '\n';
}
```

```input
6 3
1 2 1 3 1 2
1 3
2 6
1 6
```

```output
2 1
3 2
3 4
```

### Gotchas

- Use arrays, not `map`, inside add/remove — they run ~10⁸ times.
- Don't forget that queries are half-open: an inclusive 1-indexed "l r" becomes `{l − 1, r}`.
- The order of answers is scrambled internally; always write to `ans[qi]`, never `push_back`.

## Part 2 — How it works inside

**The window.** Keep the current window `[l, r)` and its answer. To move to another query, slide l and r one step at a time, calling add/remove. The total cost depends only on **how far** the pointers travel — so the order in which queries are answered matters a lot.

**Smart order.** Cut the array into blocks of size B ≈ n/√q. Sort queries by the block of their l, and within one block by r (alternately increasing and decreasing — the "odd-even" trick saves about half of the r-movement).

**Why it's fast.**

- Inside one block, l moves at most B per query → q·B total.
- For one block, r only moves in one direction → at most n per block, n·(n/B) total.
- With B = n/√q both parts are about n√q.

Think of a mail carrier: delivering letters in sorted street order instead of the order they arrived.

## Practice problems

- [CF 86D — Powerful array](https://codeforces.com/problemset/problem/86/D) — maintain Σ cnt[s]² · s.
- [CF 617E — XOR and Favorite Number](https://codeforces.com/problemset/problem/617/E) — Mo over prefix xors.
- [CF 375D — Tree and Queries](https://codeforces.com/problemset/problem/375/D) — Mo on the Euler tour of a tree.
