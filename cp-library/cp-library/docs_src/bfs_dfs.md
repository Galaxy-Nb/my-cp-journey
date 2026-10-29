---
title: BFS, DFS and graph basics
level: Newbie
summary: Shortest paths in unweighted graphs, 0-1 BFS, components, bipartite check, cycle finding, grid BFS.
---
## Part 1 — Using it (black box)

**Graph format used everywhere in this library:** vertices `0..n−1`, `vector<vector<int>> adj` where `adj[u]` lists neighbours (add both directions for undirected edges). Weighted graphs: `vector<vector<pair<int, W>>>`.

```cpp
vector<int> d = bfs(adj, {s});                  // d[v] = fewest edges from s (-1 if unreachable)
vector<int> d2 = bfs(adj, {s1, s2});            // distance to the NEAREST source (multi-source)
auto [dist, par] = bfs_with_parent(adj, s);
vector<int> path = restore_path(par, s, t);     // s ... t, or {} if unreachable
auto d01 = zero_one_bfs(adj01, s);              // weights only 0 or 1
auto [comp, k] = connected_components(adj);     // comp[v] in 0..k-1
vector<int> color = bipartite_coloring(adj);    // 0/1 colours, {} if not bipartite
vector<int> cyc = find_cycle(adj, /*directed=*/true);  // vertices of a cycle, {} if none
auto g = grid_bfs(grid, sr, sc, '#');           // grid of strings, '#' = wall
```

| Function | Time |
|---|---|
| all of the above | O(V + E) (grid: O(R·C)) |

> **Gotchas.** BFS gives shortest paths only when every edge has the same weight. With 0/1 weights use `zero_one_bfs`; otherwise Dijkstra. Use iterative DFS (as here) to avoid stack overflow on 10⁶-vertex chains.

## Part 2 — How it works inside

**BFS = ripples in a pond.** Start from the source, visit all vertices at distance 1, then all at distance 2, and so on. A queue does this automatically: vertices are taken out in the order they were discovered, so all distance-d vertices come before distance-(d+1) ones. The first time we reach a vertex is through a shortest path, so we fix its distance right then. Multi-source BFS just starts with several vertices at distance 0.

**0-1 BFS.** Use a deque: an edge of weight 0 keeps the same distance, so push that neighbour to the **front**; weight 1 goes to the **back**. The deque stays sorted by distance, like a Dijkstra priority queue that only ever has two distinct keys — but in O(V + E).

**Components.** Flood-fill from every unvisited vertex with a stack; everything reached gets the same label.

**Bipartite.** Colour the source 0, neighbours 1, their neighbours 0… A graph is bipartite exactly when no edge connects two vertices of the same colour (equivalently: it has no odd cycle).

**Cycle detection (DFS colours).** 0 = unvisited, 1 = on the current DFS path, 2 = finished. In a directed graph, an edge to a vertex with colour 1 points back into the current path → a cycle; walk parent pointers to list it. In undirected graphs we ignore the edge going straight back to the parent.

## Practice problems

- [CF 1063B — Labyrinth](https://codeforces.com/problemset/problem/1063/B) — 0-1 BFS on a grid (left/right moves cost 1).
- [CF 520B — Two Buttons](https://codeforces.com/problemset/problem/520/B) — BFS over numbers.
- [CF 977E — Cyclic Components](https://codeforces.com/problemset/problem/977/E) — components + degree check.
