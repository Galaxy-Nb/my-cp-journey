---
title: Minimum-cost flow
level: Master
summary: Among all maximum flows (or flows of size k), find the cheapest — assignment problems, transport problems.
---
## Part 1 — Using it (black box)

**In one line:** like max flow, but every unit of flow on an edge has a price; finds the maximum (or a chosen amount of) flow with the **minimum total price**.

### When to use it

Whenever a matching/flow problem also asks for the *cheapest* (or most profitable) solution:

- **assignment problem**: n workers, n jobs, cost[i][j]; give every worker one job minimising total cost;
- choose k disjoint paths from s to t with minimum total length (send k units);
- transport goods from warehouses (supply) to shops (demand) with per-unit shipping costs;
- **convex costs**: if putting the x-th item into a bucket costs more and more (1, 3, 5, …), add parallel edges of capacity 1 with increasing costs;
- maximum profit: use negative costs (cost = −profit).

**Signals in the statement:** "minimum total cost" together with matching/assignment/capacity constraints; n ≤ a few hundred, total flow ≤ ~10⁴–10⁵.

**Use something else when:** no costs → Dinic (faster); n ≤ 20 assignment → bitmask DP may be simpler.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `MinCostFlow<Cap, Cost> mcf(n)` | empty network, vertices 0..n−1 (e.g. `<int, long long>`) | O(n) |
| `int id = mcf.add_edge(u, v, cap, cost)` | directed edge; cost per unit may be negative (but no negative cycles) | O(1) |
| `auto [flow, cost] = mcf.flow(s, t)` | sends as much flow as possible; returns the flow and its minimum total cost | O(F · E log V) |
| `mcf.flow(s, t, k)` | sends at most k units (cheapest k) | |
| `mcf.flow_on(id)` | units on edge id | O(1) |

### How to use it, step by step

1. Build the network like for max flow, adding a cost to each edge (0 for source/sink edges usually).
2. Call `flow(s, t)` — or `flow(s, t, k)` if exactly k units are required (then check that the returned flow equals k).
3. Read the assignment from `flow_on`.
4. For maximum profit: cost = −profit, answer = −cost. If you only want profitable units, stop early: the successive paths have increasing cost, so use `flow(s, t, k)` for increasing k or add an s → t bypass edge with cost 0.

### Worked example

*Problem:* n workers and n jobs with cost[i][j]. Assign each worker exactly one job (a perfect matching) with minimum total cost, and print the assignment.

```example
// paste: min_cost_flow
int main() {
    int n;
    cin >> n;
    int S = 2 * n, T = 2 * n + 1;
    MinCostFlow<int, long long> mcf(2 * n + 2);
    vector<vector<int>> id(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        mcf.add_edge(S, i, 1, 0);          // worker i
        mcf.add_edge(n + i, T, 1, 0);      // job i
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long c;
            cin >> c;
            id[i][j] = mcf.add_edge(i, n + j, 1, c);
        }
    auto [flow, cost] = mcf.flow(S, T);
    cout << flow << ' ' << cost << '\n';
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (mcf.flow_on(id[i][j])) cout << i + 1 << "->" << j + 1 << ' ';
    cout << '\n';
}
```

```input
3
4 1 3
2 0 5
3 2 2
```

```output
3 5
1->2 2->1 3->3
```

(1 + 2 + 2 = 5; e.g. worker 2 taking job 2 for 0 would force a total of at least 6.)

### Gotchas

- The running time grows with the total flow F; with F = 10⁶ it is too slow.
- Negative cycles in the input graph are not allowed (negative edges are fine).
- Costs can overflow: (flow × max cost) must fit in `Cost`.

## Part 2 — How it works inside

**Successive shortest paths.** Repeatedly find the **cheapest** s→t path in the residual graph (reverse edges have cost −c, i.e. cancelling flow refunds its cost), push as much as fits along it, repeat. Each step adds the cheapest possible extra unit(s), and the result is optimal for every flow value along the way.

**Problem: negative costs** (the reverse edges!) prevent Dijkstra. **Johnson's potentials** fix it: keep a number `pot[v]` per vertex and use the *reduced cost* `cost + pot[u] − pot[v]`. If `pot` = true shortest distances, every reduced cost on a residual edge is ≥ 0, and any path's reduced length differs from its real length by the constant `pot[s] − pot[t]` — so shortest paths are unchanged. After each Dijkstra we add the new distances to `pot`, which keeps the property for the next round.

**Start.** One Bellman-Ford computes initial potentials, allowing negative input costs.

## Practice problems

- [CF 863F — Almost Permutation](https://codeforces.com/problemset/problem/863/F) — convex costs via parallel edges with costs 1, 3, 5, …
- [CF 277E — Binary Tree on Plane](https://codeforces.com/problemset/problem/277/E) — min-cost assignment of children to parents.
- [CF 237E — Build String](https://codeforces.com/problemset/problem/237/E) — letters from strings with per-string costs.
