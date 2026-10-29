---
title: BFS, DFS and graph basics
level: Newbie
summary: Shortest paths in unweighted graphs, 0-1 BFS, components, bipartite check, cycle finding, grid BFS.
---
## Part 1 — Using it (black box)

**In one line:** the basic graph walks — shortest paths when every step costs the same, components, two-colouring, cycle detection, grid mazes.

### When to use it

A graph is "things" (vertices) and "connections" (edges): cities and roads, cells of a grid and moves, states of a puzzle and transitions. Before any clever algorithm, most graph problems need one of these:

| Question | Function |
|---|---|
| fewest steps from s to every vertex (all edges cost 1) | `bfs` |
| fewest steps from the **nearest** of several sources (fire spreading, nearest shop) | `bfs` with many sources |
| the actual shortest route, not just its length | `bfs_with_parent` + `restore_path` |
| shortest paths when edges cost 0 or 1 | `zero_one_bfs` |
| which vertices are connected; how many groups | `connected_components` |
| can we split vertices into two teams with every edge between teams? | `bipartite_coloring` |
| is there a cycle (dependency loop)? print one | `find_cycle` |
| shortest path in a maze of `.` and `#` | `grid_bfs` |

**Signals in the statement:** "minimum number of moves/steps/operations", "grid", "can reach", "connected", "two groups / two colours", "dependency loop".

**Use something else when:** edges have different weights → Dijkstra; negative weights → Bellman-Ford; you need connectivity while edges are being added → DSU.

### Interface

Graphs are adjacency lists with vertices `0..n−1`: `vector<vector<int>> adj` (for an undirected edge add both directions). Weighted (0/1) graphs: `vector<vector<pair<int,int>>>` of `(to, weight)`.

| Call | Returns | Time |
|---|---|---|
| `bfs(adj, {s})` / `bfs(adj, {s1, s2, …})` | `vector<int> dist`, −1 for unreachable | O(V + E) |
| `bfs_with_parent(adj, s)` | `{dist, parent}` (parent −1 for s / unreachable) | O(V + E) |
| `restore_path(parent, s, t)` | vertices s … t, or `{}` if t is unreachable | O(path) |
| `zero_one_bfs(adj01, s)` | `vector<W> dist` (`numeric_limits<W>::max()` if unreachable) | O(V + E) |
| `connected_components(adj)` | `{comp, k}`: `comp[v]` in 0..k−1 | O(V + E) |
| `bipartite_coloring(adj)` | colours 0/1 for every vertex, or `{}` if impossible | O(V + E) |
| `find_cycle(adj, directed)` | vertices of one cycle in order, or `{}` | O(V + E) |
| `grid_bfs(grid, sr, sc, wall)` | `vector<vector<int>>` distances (−1 = unreachable); 4-directional moves | O(R · C) |

### How to use it, step by step

1. Read n, m; build `adj` (subtract 1 from 1-indexed input; push both directions if undirected).
2. Call the function for your question.
3. Convert back to 1-indexed when printing vertices.
4. For grids, read rows as strings; cells with the `wall` character are blocked.

### Worked example

*Problem:* an undirected graph. Print the shortest distance from 1 to n and one shortest path, the number of components, and whether the graph is bipartite.

```example
// paste: bfs_dfs
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    auto [dist, parent] = bfs_with_parent(adj, 0);
    cout << dist[n - 1] << '\n';
    for (int v : restore_path(parent, 0, n - 1)) cout << v + 1 << ' ';
    cout << '\n';
    auto [comp, k] = connected_components(adj);
    cout << k << ' ' << (bipartite_coloring(adj).empty() ? "not bipartite" : "bipartite") << '\n';
    vector<string> grid = {"..#", ".#.", "..."};
    cout << grid_bfs(grid, 0, 0)[0][2] << ' ' << grid_bfs(grid, 0, 0)[1][2] << '\n';
}
```

```input
6 5
1 2
2 3
3 5
1 4
4 5
```

```output
-1

2 not bipartite
-1 5
```

(Vertex 6 is isolated, so it's unreachable from 1 — distance −1 and an empty path line — and forms its own component. The cycle 1 – 2 – 3 – 5 – 4 – 1 has odd length 5, so two colours are impossible. In the 3×3 grid the top-right cell is a wall, and cell (1, 2) is reached in 5 steps around the walls.)

### Gotchas

- Distances are in **edges**, not vertices.
- `bfs` marks a vertex when it is *pushed*, so each vertex enters the queue once — don't "fix" this into marking on pop (that can blow up the queue).
- For huge grids (2000×2000 = 4·10⁶ cells) the `vector<vector<int>>` result is fine (16 MB), but avoid calling `grid_bfs` twice like the example does with large inputs.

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
