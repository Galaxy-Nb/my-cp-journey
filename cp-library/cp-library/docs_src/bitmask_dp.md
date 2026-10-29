---
title: Bitmask DP
level: Expert
summary: DP over subsets of up to ~20 items: travelling salesman, Hamiltonian paths, partitioning into groups.
---
## Part 1 — Using it (black box)

**In one line:** dynamic programming where the state is "which items have been used so far" stored as a bitmask — the standard way to handle orders and groupings of up to ~20 items.

### When to use it

When n is tiny (≤ 15–20) and the answer depends on **which** items are used, not just how many — brute force over n! orders is too slow, but 2ⁿ subsets is fine:

- **travelling salesman**: shortest route visiting every city once (`tsp_path`, `tsp_cycle`);
- count Hamiltonian paths/cycles;
- assign n jobs to n workers with pair-dependent costs (dp[mask] where mask = jobs used);
- split items into the fewest groups that each satisfy a condition (`min_partition_into_groups`, O(3ⁿ));
- any "order matters but only the set of used items and the last one affect the future" situation.

**Signals in the statement:** n ≤ 20 (or ≤ 16, 18), "visit all", "each exactly once", "partition into groups", pair bonuses.

### Interface

`cost[i][j]` uses a big value for "no edge", e.g. `numeric_limits<long long>::max() / 2`.

| Call | Returns | Time | Memory |
|---|---|---|---|
| `tsp_path(cost)` | minimum cost of a path visiting every vertex exactly once (any start, any end) | O(2ⁿ n²) | O(2ⁿ n) |
| `tsp_cycle(cost)` | minimum cost of a cycle through all vertices, starting and ending at 0 | O(2ⁿ n²) | O(2ⁿ n) |
| `count_hamiltonian_paths<T>(adj_matrix)` | number of Hamiltonian paths (each direction counted separately) | O(2ⁿ n²) | O(2ⁿ n) |
| `min_partition_into_groups(n, fits)` | fewest groups covering all n items, where `fits(mask)` says whether a group is allowed | O(3ⁿ · cost of fits) | O(2ⁿ) |

The result is ≥ INF/2 when no valid route exists.

### How to use it, step by step

1. Index the items 0..n−1 and fill the cost matrix.
2. Call the matching function.
3. For custom DPs, copy the loop shape: `for mask … for last in mask … for next not in mask`.

### Worked example

*Problem:* 4 cities with a distance matrix. Print the shortest path visiting all cities, the shortest round trip from city 1, and the fewest trucks of capacity 10 needed to carry parcels of weights 7, 5, 4, 3, 2 (items: a group fits if its total ≤ 10).

```example
// paste: bitmask_dp
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> d(n, vector<long long>(n));
    for (auto& row : d) for (auto& x : row) cin >> x;
    cout << tsp_path(d) << ' ' << tsp_cycle(d) << '\n';
    vector<int> w = {7, 5, 4, 3, 2};
    int groups = min_partition_into_groups(5, [&](int mask) {
        int s = 0;
        for (int i = 0; i < 5; i++) if (mask >> i & 1) s += w[i];
        return s <= 10;
    });
    cout << groups << '\n';
}
```

```input
4
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0
```

```output
50 80
3
```

(Shortest path: 3 → 1 → 2 → 4 = 15 + 10 + 25 = 50. Shortest round trip: 1 → 2 → 4 → 3 → 1 = 10 + 25 + 30 + 15 = 80. Parcels: {7, 3}, {5, 4}, {2} — total weight 21 needs at least 3 trucks.)

### Gotchas

- 2²⁰ · 20 states × 8 bytes ≈ 170 MB — for n = 20 use `int` costs or a smaller state.
- Precompute `fits(mask)` into an array of size 2ⁿ if it's expensive; the 3ⁿ loop calls it many times.
- Off-by-one with masks: `1 << n` is the number of subsets; the full set is `(1 << n) − 1`.

## Part 2 — How it works inside

**State = set of visited items.** `dp[mask][v]` = best cost of a path that visited exactly the vertices in `mask` and now stands at v. Transition: go to an unvisited `to`, giving `dp[mask | 1<<to][to] = min(…, dp[mask][v] + cost[v][to])`. Processing masks in increasing numeric order works because adding a bit always makes the number larger.

Why this beats brute force: n! orders → only 2ⁿ·n states, because the future only depends on *which* vertices were used and where we are, not in what order they were visited.

**Cycle.** Fix vertex 0 as the start (only masks containing 0), and at the end add the edge back to 0.

**Partition into groups.** `dp[mask]` = minimum groups to cover exactly `mask`. Choose the group `sub` that will be formed (any submask that fits) and recurse on the rest: `dp[mask] = min(dp[mask ^ sub] + 1)`. Enumerating all submasks of all masks costs 3ⁿ (see bit manipulation).

## Practice problems

- [CF 580D — Kefa and Dishes](https://codeforces.com/problemset/problem/580/D) — dp[mask][last] with pair bonuses.
- [CF 11D — A Simple Task](https://codeforces.com/problemset/problem/11/D) — count simple cycles (start at the lowest vertex).
- [CF 8C — Looking for Order](https://codeforces.com/problemset/problem/8/C) — pick up objects in pairs; always take the lowest uncollected item.
