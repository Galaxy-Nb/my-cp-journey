---
title: Knapsack family
level: Pupil
summary: 0/1, unbounded and bounded knapsack in O(n·W); bitset subset sum (÷64); counting subsets per sum.
---
## Part 1 — Using it (black box)

```cpp
vector<pair<int, long long>> items;        // (weight, value)
knapsack_01(items, W);                     // each item at most once
knapsack_unbounded(items, W);              // unlimited copies
knapsack_bounded(items, cnt, W);           // item i at most cnt[i] times
bitset<100001> can = subset_sum<100001>(weights);    // can[s]: some subset sums to s
vector<mint> ways = count_subsets<mint>(weights, W); // ways[s] = number of subsets with sum s
```

| Function | Time |
|---|---|
| `knapsack_01`, `knapsack_unbounded`, `count_subsets` | O(n · W) |
| `knapsack_bounded` | O(W · Σ log cnt) |
| `subset_sum` | O(n · MAXW / 64) |

> **Gotchas.** W up to ~10⁵–10⁶ only. If W is huge but values are small, swap roles: `dp[value] = minimum weight`. Sum of weights ≤ N with many equal items → group equal weights (at most √(2N) distinct) and use bounded knapsack.

## Part 2 — How it works inside

**0/1 knapsack.** `dp[c]` = best value with total weight ≤ c using the items seen so far. Adding item (w, v): either skip it, or take it — then the rest must fit in c − w: `dp[c] = max(dp[c], dp[c − w] + v)`.

**Why the loop direction matters.**
- Going **downward** in c (W → w), `dp[c − w]` still holds the value *before* this item, so the item is used at most once.
- Going **upward**, `dp[c − w]` may already include this item, so it can be used again and again — that is the unbounded version.

**Bounded (binary splitting).** k copies of an item = bundles of 1, 2, 4, …, and the remainder. Any count 0..k is a sum of some bundles (binary representation), so a 0/1 knapsack over the bundles is equivalent, with only O(log k) bundles.

**Bitset subset sum.** Reachable sums as bits; adding weight w: `can |= can << w` (shift every reachable sum up by w). One shift-or processes 64 sums per machine word.

**Counting.** Same as 0/1 but adding instead of taking max.

## Practice problems

- [CF 189A — Cut Ribbon](https://codeforces.com/problemset/problem/189/A) — unbounded knapsack, maximise the number of pieces.
- [CF 577B — Modulo Sum](https://codeforces.com/problemset/problem/577/B) — subset sums modulo m (with the pigeonhole shortcut).
- [CF 755F — PolandBall and Gifts](https://codeforces.com/problemset/problem/755/F) — cycle lengths, bounded subset sum with a bitset.
