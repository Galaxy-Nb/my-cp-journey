---
title: Maximum flow (Dinic) and minimum cut
level: Master
summary: Push as much "water" as possible from s to t through capacitated edges; the bottleneck is the minimum cut.
---
## Part 1 — Using it (black box)

**In one line:** computes the maximum amount of "flow" that can be pushed from a source s to a sink t through edges with capacities — and the cheapest set of edges that cuts s from t.

### When to use it

Imagine water pipes: each pipe (edge) carries at most `cap` litres per second, water can't pile up at junctions, and you want the most water from s to t. Surprisingly many problems are this in disguise once you build the right graph:

| Problem shape | Flow model |
|---|---|
| assign people to jobs, each person ≤ a jobs, each job ≤ b people | s → person (cap a), person → job (cap 1), job → t (cap b) |
| maximum number of edge-disjoint paths s → t | every edge cap 1 |
| vertex-disjoint paths / vertex capacities | split v into `v_in → v_out` with the capacity |
| **minimum cut**: cheapest way to separate s from t (delete edges with costs) | capacities = costs; answer = max flow |
| **project selection**: take projects (profit) that require tools (cost) | s → project (profit), project → tool (∞), tool → t (cost); answer = Σprofits − max flow |

**Signals in the statement:** "maximum number of pairs/assignments with limits", "minimum cost to disconnect", "each item used at most k times", small-ish graphs (V ≤ a few thousand, E ≤ ~10⁵).

**Use something else when:** plain bipartite matching with unit capacities → Hopcroft-Karp (simpler, same speed); costs per unit of flow → min-cost flow.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `Dinic<Cap> mf(n)` | empty network with vertices 0..n−1; `Cap` = `int` / `long long` | O(n) |
| `int id = mf.add_edge(u, v, cap)` | directed edge u → v with capacity `cap`; returns the edge's id (0, 1, 2, …). For an undirected edge, add both directions | O(1) |
| `mf.max_flow(s, t)` | pushes the maximum flow and returns its value. Optional 3rd argument: stop once this much flow is reached | O(V²E), much faster in practice; O(E√V) on unit graphs |
| `mf.flow_on(id)` | flow currently on edge `id` (after `max_flow`) | O(1) |
| `mf.min_cut_side()` | `vector<bool>`: `true` for vertices on s's side of a minimum cut (call after `max_flow`) | O(V + E) |

### How to use it, step by step

1. Number every vertex, including extra ones you invent (source, sink, "person" nodes, "job" nodes). Keep a little table of which index means what.
2. Add edges with capacities; use a big number (e.g. `1e18` or `INT_MAX`) for "infinite".
3. `max_flow(s, t)`.
4. To recover the assignment, check `flow_on(id)` for the edges you care about. To list the cut edges: edges u → v with `side[u] && !side[v]`.

### Worked example

*Problem:* n students and m projects. Student i may join some projects; each student joins at most one project and project j takes at most `c_j` students. Maximise the number of placed students and print who goes where.

```example
// paste: dinic
int main() {
    int n, m;
    cin >> n >> m;
    // vertices: 0..n-1 students, n..n+m-1 projects, S = n+m, T = n+m+1
    int S = n + m, T = n + m + 1;
    Dinic<int> mf(n + m + 2);
    for (int j = 0; j < m; j++) { int c; cin >> c; mf.add_edge(n + j, T, c); }
    vector<pair<int, int>> wish;          // (edge id, project) for each student-project edge
    vector<int> owner;
    for (int i = 0; i < n; i++) {
        mf.add_edge(S, i, 1);
        int k;
        cin >> k;
        while (k--) {
            int j;
            cin >> j;
            wish.push_back({mf.add_edge(i, n + j - 1, 1), j});
            owner.push_back(i);
        }
    }
    cout << mf.max_flow(S, T) << '\n';
    for (size_t e = 0; e < wish.size(); e++)
        if (mf.flow_on(wish[e].first) == 1) cout << "student " << owner[e] + 1 << " -> project " << wish[e].second << '\n';
}
```

```input
3 2
1 2
2 1 2
1 1
1 2
```

```output
3
student 1 -> project 2
student 2 -> project 1
student 3 -> project 2
```

(Student 2 can only take project 1, whose capacity is 1, so student 1 must go to project 2 together with student 3.)

### Gotchas

- Edge ids from `add_edge` count only your edges (reverse edges are hidden), so `flow_on(id)` uses the same ids.
- "Infinite" capacity must not overflow when added: with `long long`, `1e18` is safe; with `int`, use `1e9`.
- Max flow gives the *value* of the min cut; to *list* the cut use `min_cut_side()`.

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
