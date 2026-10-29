---
title: Topological sort
level: Pupil
summary: Order tasks so that every dependency comes first; detects cycles; lexicographically smallest order on demand.
---
## Part 1 — Using it (black box)

**In one line:** orders the vertices of a directed graph so that every edge goes forwards ("do u before v") — or reports that a cycle makes it impossible.

### When to use it

Edges represent "must come before": prerequisite courses, build steps, task dependencies, "letter a comes before letter b in the alien alphabet". A **topological order** is any order that respects all of them; it exists exactly when the graph has **no directed cycle** (a DAG).

It is also the backbone of **DP on DAGs**: processing vertices in topological order guarantees every predecessor is finished first — longest path, number of paths, earliest finish times.

**Signals in the statement:** "prerequisites", "dependencies", "is it possible to order…", "lexicographically smallest valid order", "longest path in a DAG", "detect a cycle in a directed graph".

**Use something else when:** the graph has cycles but you still need an order of groups → condense SCCs first; undirected graphs have no topological order.

### Interface

`adj` is a directed adjacency list (`adj[u]` = vertices that must come **after** u).

| Call | Returns | Time |
|---|---|---|
| `topological_sort(adj)` | a valid order (all n vertices), or **`{}`** if there is a cycle | O(V + E) |
| `topological_sort(adj, true)` | the **lexicographically smallest** valid order, or `{}` | O((V + E) log V) |
| `longest_path_dag(adj, order)` | `best[v]` = the most edges on any path ending at v (pass the order from above) | O(V + E) |

### How to use it, step by step

1. Build edges u → v for every "u before v".
2. Call `topological_sort`. An empty result (with n > 0) means "impossible / cycle".
3. For DP, loop over the returned order and push values along edges.

### Worked example

*Problem:* n tasks and m rules "a must be done before b". Print the smallest-numbered valid order, or `IMPOSSIBLE`; then the length (number of tasks) of the longest chain of dependent tasks.

```example
// paste: topological_sort
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    vector<int> order = topological_sort(adj, true);
    if (order.empty()) { cout << "IMPOSSIBLE\n"; return 0; }
    for (int v : order) cout << v + 1 << ' ';
    cout << '\n';
    vector<int> best = longest_path_dag(adj, order);
    cout << *max_element(best.begin(), best.end()) + 1 << '\n';   // edges + 1 = tasks
}
```

```input
5 4
3 1
1 2
3 4
4 2
```

```output
3 1 4 2 5
3
```

### Gotchas

- The lexicographic version uses a min-heap; the normal version (any order) is faster.
- Multi-edges are fine (indegrees count them consistently).
- If the problem says "print any order", don't pay for the lexicographic version.

## Part 2 — How it works inside

**Kahn's algorithm.** A vertex with **indegree 0** has no unfinished prerequisites — it can go first. Put all of them in a queue. Each time you take one out, "delete" its outgoing edges by decreasing the neighbours' indegrees; any neighbour that reaches 0 becomes ready. Like crossing finished courses off and seeing which new courses unlock.

**Cycle detection.** In a cycle, no vertex ever reaches indegree 0 (each waits for the previous one). So if fewer than V vertices get output, there is a cycle.

**Lexicographically smallest.** Same, but take the smallest ready vertex each time — use a min-heap instead of a queue.

**DP on a DAG.** Once vertices are in topological order, every edge goes forward, so processing them in that order guarantees all predecessors are done: `best[to] = max(best[to], best[v] + 1)` gives longest paths.

## Practice problems

- [CF 510C — Fox And Names](https://codeforces.com/problemset/problem/510/C) — build letter-order constraints, topo sort.
- [CF 1385E — Directing Edges](https://codeforces.com/problemset/problem/1385/E) — orient undirected edges along a topological order.
- [CF 919D — Substring](https://codeforces.com/problemset/problem/919/D) — DP over a DAG with cycle detection.
