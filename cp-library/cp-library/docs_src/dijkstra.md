---
title: Dijkstra's shortest paths
level: Pupil
summary: Shortest paths from a source when edge weights are non-negative — O((V + E) log V).
---
## Part 1 — Using it (black box)

**In one line:** shortest distances from one (or several) starting vertices to all others, when every edge has a **non-negative** length.

### When to use it

Roads with lengths, flights with prices, moves with different costs — whenever "fewest steps" (BFS) isn't the question but "smallest total cost" is, and no cost is negative.

**Signals in the statement:** "minimum time / cost / distance from city 1 to city n", weighted edges with w ≥ 0, V and E up to 2·10⁵–10⁶.

Common extensions (all still Dijkstra):

- **multi-source**: distance to the nearest of several special vertices → `dijkstra_multi`;
- **states**: "you may use one free ticket" → vertex = (city, used?) — build a graph of 2n vertices;
- **shortest-path DAG**: edge (u, v, w) is on some shortest path iff `dist[u] + w == dist[v]`;
- **from every vertex to t**: run on the **reversed** graph from t.

**Use something else when:** all weights equal → BFS (faster, simpler); weights 0/1 → 0-1 BFS; negative weights → Bellman-Ford; all pairs with V ≤ 500 → Floyd-Warshall.

### Interface

`adj[u]` = list of `(v, w)`; `W` is the weight type (deduced, usually `long long`).

| Call | Returns | Time |
|---|---|---|
| `dijkstra(adj, s)` | `pair{dist, parent}`: `dist[v]` = shortest distance (`numeric_limits<W>::max()` if unreachable), `parent[v]` = previous vertex on a shortest path (−1 for s / unreachable) | O((V + E) log V) |
| `dijkstra_multi(adj, {s1, s2, …})` | same, distance to the nearest source | O((V + E) log V) |
| `dijkstra_dense(mat, s)` | `vector<W>` for an adjacency **matrix** (`mat[u][v] = max()` if no edge) | O(V²) |
| `restore_path(parent, s, t)` (from `bfs_dfs.cpp`) | the path s … t | O(path) |

### How to use it, step by step

1. Build `vector<vector<pair<int, long long>>> adj(n)`; for undirected edges add both directions.
2. `auto [dist, parent] = dijkstra(adj, s);`
3. Check `dist[t] == numeric_limits<long long>::max()` for "unreachable" — never add to it.
4. To print the route, follow `parent` from t back to s (or paste `bfs_dfs.cpp` for `restore_path`).

### Worked example

*Problem:* directed weighted graph. Print the shortest distance from 1 to every vertex (−1 if unreachable) and the path to n.

```example
// paste: dijkstra
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b; long long w;
        cin >> a >> b >> w;
        adj[a - 1].push_back({b - 1, w});
    }
    auto [dist, parent] = dijkstra(adj, 0);
    const long long INF = numeric_limits<long long>::max();
    for (int v = 0; v < n; v++) cout << (dist[v] == INF ? -1 : dist[v]) << ' ';
    cout << '\n';
    vector<int> path;
    for (int v = n - 1; v != -1; v = parent[v]) path.push_back(v + 1);
    reverse(path.begin(), path.end());
    for (int v : path) cout << v << ' ';
    cout << '\n';
}
```

```input
5 6
1 2 4
1 3 1
3 2 2
2 4 5
3 4 8
4 5 3
```

```output
0 3 1 8 11
1 3 2 4 5
```

### Gotchas

- Use `long long` distances: 2·10⁵ edges of weight 10⁹ overflow `int`.
- One negative edge makes the answer wrong without any warning.
- The `priority_queue` holds `(distance, vertex)` pairs; stale entries are skipped — that's normal.

## Part 2 — How it works inside

**Greedy idea.** Keep a set of vertices whose distance is *final*. Repeatedly take the not-yet-final vertex with the smallest tentative distance — it can't be improved later, because any other route would go through a vertex that is already at least as far, and weights are ≥ 0. Then *relax* its edges: `dist[to] = min(dist[to], dist[v] + w)`.

Think of water flowing out from the source through pipes of different lengths: the vertex the water reaches next is the closest remaining one.

**Priority queue with lazy deletion.** Instead of decreasing keys inside the heap, push a new `(distance, vertex)` pair whenever a distance improves. When popping, skip pairs whose distance is no longer current (`d != dist[v]`). Every edge pushes at most once → O(E log E) = O(E log V).

**Why negative edges break it.** A vertex finalised early might later be reachable more cheaply through a negative edge, but Dijkstra never revisits it.

## Practice problems

- [CF 20C — Dijkstra?](https://codeforces.com/problemset/problem/20/C) — plain Dijkstra + path restoration.
- [CF 1076D — Edge Deletion](https://codeforces.com/problemset/problem/1076/D) — keep k edges of the shortest-path tree.
- [CF 1433G — Reducing Delivery Cost](https://codeforces.com/problemset/problem/1433/G) — Dijkstra from every vertex.
