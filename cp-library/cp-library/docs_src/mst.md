---
title: Minimum spanning tree (Kruskal & Prim)
level: Pupil
summary: Connect all vertices with the cheapest set of edges. Kruskal (sort + DSU) or Prim (heap).
---
## Part 1 — Using it (black box)

```cpp
// Requires DSU (02_data_structures/dsu/dsu.cpp) pasted before this snippet
vector<tuple<long long, int, int>> edges;        // (weight, u, v)
auto [total, used] = kruskal(n, edges);          // used = indices into edges
long long t2 = prim(adj);                        // adj[u] = {(v, w)}; graph must be connected
```

| | Time |
|---|---|
| `kruskal` | O(E log E) |
| `prim` | O(E log V) |

If the graph is disconnected, `kruskal` returns a minimum spanning **forest** (`used.size() < n − 1`).

## Part 2 — How it works inside

**Kruskal.** Sort edges from cheapest. Go through them and take an edge if it connects two *different* components (checked with DSU); otherwise it would close a cycle, skip it.

**Why greedy is right — the cut property.** Split the vertices into any two groups. The cheapest edge crossing between them is always safe to include in some MST (if an MST didn't use it, swap it in for the crossing edge the MST does use — the total can only drop). Kruskal's chosen edge is the cheapest crossing edge for the cut "its component vs the rest".

**Prim.** Grow one tree from a start vertex: repeatedly add the cheapest edge leaving the tree (using a priority queue, skipping edges whose endpoint is already inside). Same cut property, with the cut "tree vs the rest". Like Dijkstra, but the key is the edge weight instead of the total distance.

**Useful facts.** The MST minimises the *maximum* edge on paths too (minimax paths). The maximum edge on the MST path between u and v = the smallest possible "bottleneck" between them — combine with LCA for queries.

## Practice problems

- [CF 1095F — Make It Connected](https://codeforces.com/problemset/problem/1095/F) — add a star of virtual edges, then Kruskal.
- [CF 609E — Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) — MST + path max via LCA.
- [CF 1513D — GCD and MST](https://codeforces.com/problemset/problem/1513/D) — Kruskal idea with special edges.
