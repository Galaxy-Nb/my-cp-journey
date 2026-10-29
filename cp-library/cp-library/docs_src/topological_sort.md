---
title: Topological sort
level: Pupil
summary: Order tasks so that every dependency comes first; detects cycles; lexicographically smallest order on demand.
---
## Part 1 — Using it (black box)

**When to use.** A directed graph where edge u → v means "u must happen before v" (course prerequisites, build order). Also the order in which to run DP on a DAG.

```cpp
vector<int> order = topological_sort(adj);          // {} if the graph has a cycle
vector<int> lex = topological_sort(adj, true);      // lexicographically smallest valid order
vector<int> lp = longest_path_dag(adj, order);      // lp[v] = most edges on a path ending at v
```

| | Time |
|---|---|
| `topological_sort` | O(V + E) |
| lexicographic version | O((V + E) log V) |

## Part 2 — How it works inside

**Kahn's algorithm.** A vertex with **indegree 0** has no unfinished prerequisites — it can go first. Put all of them in a queue. Each time you take one out, "delete" its outgoing edges by decreasing the neighbours' indegrees; any neighbour that reaches 0 becomes ready. Like crossing finished courses off and seeing which new courses unlock.

**Cycle detection.** In a cycle, no vertex ever reaches indegree 0 (each waits for the previous one). So if fewer than V vertices get output, there is a cycle.

**Lexicographically smallest.** Same, but take the smallest ready vertex each time — use a min-heap instead of a queue.

**DP on a DAG.** Once vertices are in topological order, every edge goes forward, so processing them in that order guarantees all predecessors are done: `best[to] = max(best[to], best[v] + 1)` gives longest paths.

## Practice problems

- [CF 510C — Fox And Names](https://codeforces.com/problemset/problem/510/C) — build letter-order constraints, topo sort.
- [CF 1385E — Directing Edges](https://codeforces.com/problemset/problem/1385/E) — orient undirected edges along a topological order.
- [CF 919D — Substring](https://codeforces.com/problemset/problem/919/D) — DP over a DAG with cycle detection.
