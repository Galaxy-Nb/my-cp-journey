---
title: Minimum spanning tree (Kruskal & Prim)
level: Pupil
summary: Connect all vertices with the cheapest set of edges. Kruskal (sort + DSU) or Prim (heap).
---
## Part 1 — Using it (black box)

**In one line:** connects all vertices using a subset of edges with the **smallest possible total weight** (no cycles needed).

### When to use it

A spanning tree uses n − 1 edges to connect all n vertices; the minimum spanning tree (MST) is the cheapest one. It shows up as:

- "connect all houses/computers with minimum total cable";
- "minimum cost to make the graph connected", sometimes with extra choices (build a well at a house = an edge to a virtual vertex 0);
- **bottleneck paths**: the MST path between u and v minimises the maximum edge on the path ("the heaviest truck that can travel between u and v" uses the maximum spanning tree);
- "for each edge, the MST weight if this edge must be included" (MST + max edge on a path via LCA).

**Signals in the statement:** "connect all", "minimum total cost of roads", "each pair must be connected directly or indirectly", "minimise the maximum edge".

**Use something else when:** you need shortest paths (MST ≠ shortest paths!) → Dijkstra; directed graphs need an arborescence (different algorithm).

### Interface

| Call | Returns | Time |
|---|---|---|
| `kruskal(n, edges)` | `pair{total weight, ids}` where `edges` = `vector<tuple<W, int, int>>` of `(weight, u, v)` and `ids` are indices into `edges` of the chosen ones. On a disconnected graph: a minimum spanning **forest** (`ids.size() < n − 1`) | O(E log E) |
| `prim(adj, start = 0)` | total weight; `adj[u]` = `(v, w)` pairs; the graph must be connected | O(E log V) |

**Requires:** `kruskal` uses DSU — paste `02_data_structures/dsu/dsu.cpp` first.

### How to use it, step by step

1. Store edges as `(w, u, v)` (0-indexed).
2. `auto [total, ids] = kruskal(n, edges);`
3. Check connectivity: `ids.size() == n − 1`.
4. For a **maximum** spanning tree, negate the weights (or sort descending).

### Worked example

*Problem:* n villages; m possible roads with costs. Print the minimum total cost to connect all villages (or `IMPOSSIBLE`) and the chosen roads.

```example
// paste: dsu, mst
int main() {
    int n, m;
    cin >> n >> m;
    vector<tuple<long long, int, int>> edges;
    for (int i = 0; i < m; i++) {
        int a, b; long long w;
        cin >> a >> b >> w;
        edges.push_back({w, a - 1, b - 1});
    }
    auto [total, ids] = kruskal(n, edges);
    if ((int)ids.size() != n - 1) { cout << "IMPOSSIBLE\n"; return 0; }
    cout << total << '\n';
    for (int id : ids) {
        auto [w, u, v] = edges[id];
        cout << u + 1 << '-' << v + 1 << ' ';
    }
    cout << '\n';
}
```

```input
4 5
1 2 4
2 3 1
3 4 3
1 4 2
1 3 5
```

```output
6
2-3 1-4 3-4
```

### Gotchas

- Equal weights: any MST is valid; the chosen edge set may differ from the expected output unless the problem asks for a specific one.
- Total weight can exceed `int` — use `long long`.
- `prim` assumes connectivity; on a disconnected graph it only spans the start vertex's component.

## Part 2 — How it works inside

**Kruskal.** Sort edges from cheapest. Go through them and take an edge if it connects two *different* components (checked with DSU); otherwise it would close a cycle, skip it.

**Why greedy is right — the cut property.** Split the vertices into any two groups. The cheapest edge crossing between them is always safe to include in some MST (if an MST didn't use it, swap it in for the crossing edge the MST does use — the total can only drop). Kruskal's chosen edge is the cheapest crossing edge for the cut "its component vs the rest".

**Prim.** Grow one tree from a start vertex: repeatedly add the cheapest edge leaving the tree (using a priority queue, skipping edges whose endpoint is already inside). Same cut property, with the cut "tree vs the rest". Like Dijkstra, but the key is the edge weight instead of the total distance.

**Useful facts.** The MST minimises the *maximum* edge on paths too (minimax paths). The maximum edge on the MST path between u and v = the smallest possible "bottleneck" between them — combine with LCA for queries.

## Practice problems

- [CF 1095F — Make It Connected](https://codeforces.com/problemset/problem/1095/F) — add a star of virtual edges, then Kruskal.
- [CF 609E — Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) — MST + path max via LCA.
- [CF 1513D — GCD and MST](https://codeforces.com/problemset/problem/1513/D) — Kruskal idea with special edges.
