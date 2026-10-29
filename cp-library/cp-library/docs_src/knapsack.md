---
title: Knapsack family
level: Pupil
summary: 0/1, unbounded and bounded knapsack in O(n·W); bitset subset sum (÷64); counting subsets per sum.
---
## Part 1 — Using it (black box)

**In one line:** choose items with weights and values to maximise total value under a weight limit W — in O(n·W) — plus the related "which sums are reachable?" and "how many subsets have sum s?".

### When to use it

| Situation | Function |
|---|---|
| each item can be taken **at most once** | `knapsack_01` |
| each item can be taken **any number of times** (coins, ribbon pieces) | `knapsack_unbounded` |
| item i can be taken **at most cnt[i] times** | `knapsack_bounded` |
| only "is sum s reachable?" for many s, weights large-ish | `subset_sum<MAXW>` (bitset, 64× faster) |
| "how many subsets have sum s?" (mod p) | `count_subsets<T>` |

**Signals in the statement:** a capacity/budget up to ~10⁵–10⁶ and items to choose; "split into two groups with sums as close as possible" (subset sum up to total/2); "can we pay exactly s"; "number of ways to make change".

**Use something else when:** W is huge (10⁹) but values are small → swap roles: dp[value] = minimum weight; n ≤ 40 → meet in the middle; items have a structure (e.g. all weights equal) → greedy.

### Interface

`items` is a `vector<pair<int, V>>` of (weight, value); `V` is the value type (`long long` usually).

| Call | Returns | Time | Memory |
|---|---|---|---|
| `knapsack_01(items, W)` | best total value with total weight ≤ W | O(n·W) | O(W) |
| `knapsack_unbounded(items, W)` | same, unlimited copies | O(n·W) | O(W) |
| `knapsack_bounded(items, cnt, W)` | same, at most `cnt[i]` copies of item i | O(W · Σ log cnt[i]) | O(W) |
| `subset_sum<MAXW>(weights)` | `bitset<MAXW>`: bit s set iff some subset sums to s (s < MAXW, a compile-time constant) | O(n·MAXW/64) | O(MAXW/8) bytes |
| `count_subsets<T>(weights, W)` | `vector<T>`: `ways[s]` for s = 0..W (use `T = ModInt` for big counts) | O(n·W) | O(W) |

### How to use it, step by step

1. Collect items as (weight, value).
2. Pick the variant by how many times an item may be used.
3. Call with the capacity W. For "exactly W" instead of "at most W", use `count_subsets` / `subset_sum` or initialise a custom DP with −∞.

### Worked example

*Problem:* items (weight, value) and a capacity W. Print the best value for 0/1, unbounded and bounded (each item at most twice) knapsack; which sums ≤ 13 can be formed from the weights; and how many subsets of the weights sum to 8.

```example
// paste: knapsack
int main() {
    int n, W;
    cin >> n >> W;
    vector<pair<int, long long>> items(n);
    for (auto& [w, v] : items) cin >> w >> v;
    cout << knapsack_01(items, W) << ' ' << knapsack_unbounded(items, W) << ' '
         << knapsack_bounded(items, vector<int>(n, 2), W) << '\n';
    vector<int> weights;
    for (auto [w, v] : items) weights.push_back(w);
    auto can = subset_sum<14>(weights);
    for (int s = 0; s <= 13; s++) if (can[s]) cout << s << ' ';
    cout << '\n' << count_subsets<long long>(weights, 13)[8] << '\n';
}
```

```input
4 7
1 1
3 4
4 5
5 7
```

```output
9 9 9
0 1 3 4 5 6 7 8 9 10 12 13
2
```

(Best with capacity 7: items of weight 3 and 4 → value 9. Sums 2 and 11 can't be formed from {1, 3, 4, 5}; sum 8 = 3 + 5 = 1 + 3 + 4.)

### Gotchas

- Loop direction is the whole difference between 0/1 (backwards) and unbounded (forwards) — handled inside.
- `subset_sum`'s size is a template constant: write `subset_sum<100001>(w)` for sums up to 100000.
- Values can be large: use `long long`.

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
