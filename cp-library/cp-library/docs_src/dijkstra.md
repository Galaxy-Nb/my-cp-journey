---
title: Dijkstra's shortest paths
level: Pupil
summary: Shortest paths from a source when edge weights are non-negative — O((V + E) log V).
---
## Part 1 — Using it (black box)

```cpp
vector<vector<pair<int, long long>>> adj(n);   // adj[u] = {(v, w), ...}
auto [dist, parent] = dijkstra(adj, s);        // dist[v] == LLONG_MAX if unreachable
auto [d2, p2] = dijkstra_multi(adj, {a, b});   // distance to the nearest source
auto path = restore_path(parent, s, t);        // from bfs_dfs.cpp
vector<long long> d3 = dijkstra_dense(mat, s); // O(V^2) for dense graphs given as a matrix
```

| Version | Time | Use when |
|---|---|---|
| `dijkstra` (heap) | O((V + E) log V) | usual sparse graphs |
| `dijkstra_dense` | O(V²) | E ≈ V² (complete graphs, V ≤ 5000) |

> **Gotchas.** Negative edge weights break Dijkstra (use Bellman-Ford / SPFA). Use `long long` distances. Compare `dist[v] == numeric_limits<long long>::max()` for "unreachable", don't add to it.

## Part 2 — How it works inside

**Greedy idea.** Keep a set of vertices whose distance is *final*. Repeatedly take the not-yet-final vertex with the smallest tentative distance — it can't be improved later, because any other route would go through a vertex that is already at least as far, and weights are ≥ 0. Then *relax* its edges: `dist[to] = min(dist[to], dist[v] + w)`.

Think of water flowing out from the source through pipes of different lengths: the vertex the water reaches next is the closest remaining one.

**Priority queue with lazy deletion.** Instead of decreasing keys inside the heap, push a new `(distance, vertex)` pair whenever a distance improves. When popping, skip pairs whose distance is no longer current (`d != dist[v]`). Every edge pushes at most once → O(E log E) = O(E log V).

**Why negative edges break it.** A vertex finalised early might later be reachable more cheaply through a negative edge, but Dijkstra never revisits it.

## Practice problems

- [CF 20C — Dijkstra?](https://codeforces.com/problemset/problem/20/C) — plain Dijkstra + path restoration.
- [CF 1076D — Edge Deletion](https://codeforces.com/problemset/problem/1076/D) — keep k edges of the shortest-path tree.
- [CF 1433G — Reducing Delivery Cost](https://codeforces.com/problemset/problem/1433/G) — Dijkstra from every vertex.
