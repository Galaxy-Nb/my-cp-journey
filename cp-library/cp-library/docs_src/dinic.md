---
title: Maximum flow (Dinic) and minimum cut
level: Master
summary: Push as much "water" as possible from s to t through capacitated edges; the bottleneck is the minimum cut.
---
## Part 1 — Using it (black box)

**When to use.** Max flow models a surprising number of problems: matchings, assigning people to jobs with limits, edge/vertex-disjoint paths, min cut ("cheapest way to separate s from t"), project selection (take projects with profits, pay for required tools).

```cpp
Dinic<long long> mf(n);
int id = mf.add_edge(u, v, cap);     // directed. Undirected edge: also add (v, u, cap)
long long f = mf.max_flow(s, t);     // optionally max_flow(s, t, limit)
mf.flow_on(id);                      // flow on that edge
vector<bool> S = mf.min_cut_side();  // S side of a minimum cut (after max_flow)
```

| Graph | Time |
|---|---|
| general | O(V² E), much faster in practice |
| unit capacities | O(E √V) (bipartite matching) |

**Modelling tricks.** Vertex capacity → split v into v_in → v_out with that capacity. Many sources/sinks → a super-source/super-sink. Lower bounds and costs → see min-cost flow.

## Part 2 — How it works inside

**Flow.** Each edge carries flow ≤ capacity; at every vertex except s and t, inflow = outflow.

**Residual graph.** If an edge u→v with capacity c carries flow f, we can still push c − f more forward, *and* we can push up to f **backwards** (cancel some of it). Every edge is stored with a reverse twin (`id` and `id ^ 1`) holding that backward capacity. Augmenting paths in the residual graph can therefore "reroute" earlier decisions — that's what makes greedy augmentation optimal.

**Dinic's phases.**
1. **BFS** from s on edges with remaining capacity, recording `level` (distance from s). If t is unreachable, stop: the flow is maximum.
2. **Blocking flow**: DFS only along edges going from level L to L+1, pushing flow along shortest paths until none remain. The `iter[v]` pointer remembers which edges of v are already exhausted, so each edge is skipped at most once per phase.

After each phase the s–t distance in the residual graph strictly increases, so there are at most V phases.

**Max-flow = min-cut.** When the algorithm stops, let S = vertices reachable from s in the residual graph. Every edge from S to outside is saturated and every edge back carries no flow, so the flow equals the total capacity of edges leaving S — a cut. No flow can exceed any cut, so both are optimal. `min_cut_side()` returns this S.

## Practice problems

- [CF 653D — Delivery Bears](https://codeforces.com/problemset/problem/653/D) — binary search the weight, check flow ≥ x.
- [CF 546E — Soldier and Traveling](https://codeforces.com/problemset/problem/546/E) — flow with reconstruction of the plan.
- [CF 498C — Array and Operations](https://codeforces.com/problemset/problem/498/C) — one bipartite max flow per prime.
