---
title: Bitmask DP
level: Expert
summary: DP over subsets of up to ~20 items: travelling salesman, Hamiltonian paths, partitioning into groups.
---
## Part 1 — Using it (black box)

**When to use.** n ≤ 20 and the answer depends on *which* items have been used (not just how many): visiting all cities, assigning n tasks to n people, covering with groups, ordering items.

```cpp
const long long INF = numeric_limits<long long>::max() / 2;   // "no edge"
tsp_path(cost);                  // min cost path visiting every vertex once (any start/end)
tsp_cycle(cost);                 // min cost Hamiltonian cycle through vertex 0
count_hamiltonian_paths<mint>(adj_matrix);
min_partition_into_groups(n, [&](int mask) { return weight_of(mask) <= CAP; });
```

| Function | Time | Memory |
|---|---|---|
| `tsp_path`, `tsp_cycle`, `count_hamiltonian_paths` | O(2ⁿ · n²) | O(2ⁿ · n) |
| `min_partition_into_groups` | O(3ⁿ) | O(2ⁿ) |

> **Gotchas.** n = 20 → 2²⁰·20 ≈ 2·10⁷ states × 20 transitions = 4·10⁸: OK in C++ only with tight loops. For n ≤ 16 everything is comfortable. Precompute `fits(mask)` into an array if it is expensive.

## Part 2 — How it works inside

**State = set of visited items.** `dp[mask][v]` = best cost of a path that visited exactly the vertices in `mask` and now stands at v. Transition: go to an unvisited `to`, giving `dp[mask | 1<<to][to] = min(…, dp[mask][v] + cost[v][to])`. Processing masks in increasing numeric order works because adding a bit always makes the number larger.

Why this beats brute force: n! orders → only 2ⁿ·n states, because the future only depends on *which* vertices were used and where we are, not in what order they were visited.

**Cycle.** Fix vertex 0 as the start (only masks containing 0), and at the end add the edge back to 0.

**Partition into groups.** `dp[mask]` = minimum groups to cover exactly `mask`. Choose the group `sub` that will be formed (any submask that fits) and recurse on the rest: `dp[mask] = min(dp[mask ^ sub] + 1)`. Enumerating all submasks of all masks costs 3ⁿ (see bit manipulation).

## Practice problems

- [CF 580D — Kefa and Dishes](https://codeforces.com/problemset/problem/580/D) — dp[mask][last] with pair bonuses.
- [CF 11D — A Simple Task](https://codeforces.com/problemset/problem/11/D) — count simple cycles (start at the lowest vertex).
- [CF 8C — Looking for Order](https://codeforces.com/problemset/problem/8/C) — pick up objects in pairs; always take the lowest uncollected item.
