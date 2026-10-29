---
title: Minimum-cost flow
level: Master
summary: Among all maximum flows (or flows of size k), find the cheapest — assignment problems, transport problems.
---
## Part 1 — Using it (black box)

**When to use.** Like max flow, but each unit of flow on an edge costs money, and you want the cheapest way: assignment of workers to jobs (Hungarian-type problems), choosing k disjoint paths with minimum total length, transport with costs.

```cpp
MinCostFlow<long long, long long> mcf(n);       // <capacity type, cost type>
int id = mcf.add_edge(u, v, cap, cost);         // negative costs allowed (no negative cycles)
auto [flow, cost] = mcf.flow(s, t);             // max flow, min cost among max flows
auto [f2, c2] = mcf.flow(s, t, k);              // at most k units
mcf.flow_on(id);
```

**Maximising profit:** use cost = −profit. If you want the best flow of *any* size (not maximum), stop when the next path's cost becomes ≥ 0 — or add an edge s→t with capacity ∞ and cost 0.

| | Time |
|---|---|
| `flow` | O(F · E log V) where F = amount of flow (+ one Bellman-Ford) |

## Part 2 — How it works inside

**Successive shortest paths.** Repeatedly find the **cheapest** s→t path in the residual graph (reverse edges have cost −c, i.e. cancelling flow refunds its cost), push as much as fits along it, repeat. Each step adds the cheapest possible extra unit(s), and the result is optimal for every flow value along the way.

**Problem: negative costs** (the reverse edges!) prevent Dijkstra. **Johnson's potentials** fix it: keep a number `pot[v]` per vertex and use the *reduced cost* `cost + pot[u] − pot[v]`. If `pot` = true shortest distances, every reduced cost on a residual edge is ≥ 0, and any path's reduced length differs from its real length by the constant `pot[s] − pot[t]` — so shortest paths are unchanged. After each Dijkstra we add the new distances to `pot`, which keeps the property for the next round.

**Start.** One Bellman-Ford computes initial potentials, allowing negative input costs.

## Practice problems

- [CF 863F — Almost Permutation](https://codeforces.com/problemset/problem/863/F) — convex costs via parallel edges with costs 1, 3, 5, …
- [CF 277E — Binary Tree on Plane](https://codeforces.com/problemset/problem/277/E) — min-cost assignment of children to parents.
- [CF 237E — Build String](https://codeforces.com/problemset/problem/237/E) — letters from strings with per-string costs.
