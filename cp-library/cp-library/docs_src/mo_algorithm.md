---
title: Mo's algorithm
level: Candidate Master
summary: Answer many offline range queries when you can only add/remove one element at a time — O((n + q)·√n) moves.
---
## Part 1 — Using it (black box)

**When to use.** All queries are known in advance (offline), there are no updates, and the answer for a window is easy to maintain when one element enters or leaves — but hard to merge (so no segment tree). Examples: number of distinct values in a range, sum of cnt² · value, pairs of equal elements in a range.

```cpp
vector<pair<int,int>> qs = {{l0, r0}, {l1, r1}, ...};   // half-open [l, r)
vector<int> cnt(MAXV), ans(qs.size());
int distinct = 0;
mo_run_simple(n, qs,
    [&](int i) { if (cnt[a[i]]++ == 0) distinct++; },   // add element i
    [&](int i) { if (--cnt[a[i]] == 0) distinct--; },   // remove element i
    [&](int qi) { ans[qi] = distinct; });               // window == qs[qi]
// side-dependent updates: mo_run(n, qs, add_left, add_right, remove_left, remove_right, answer)
```

| | Time |
|---|---|
| total pointer moves | O(n·√q + q·log q) — about n√n |

> **Gotchas.** Make add/remove O(1): use arrays, not `map`. With n = q = 2·10⁵ you get ≈ 10⁸ moves — fine, but only if each move is a few instructions.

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
