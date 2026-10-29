---
title: Bridges, articulation points, 2-edge-connected components
level: Expert
summary: Find edges and vertices whose removal disconnects an undirected graph, using one DFS with low-links.
---
## Part 1 — Using it (black box)

**When to use.** Critical roads/routers, "orient edges so the graph stays strongly connected", compressing a graph into its *bridge tree* (a tree of 2-edge-connected components) and then working on that tree.

```cpp
LowLink g(n);
int id = g.add_edge(u, v);      // undirected; ids 0, 1, 2, ...  (multi-edges OK)
g.build();
g.bridges;                       // ids of bridge edges
g.articulation;                  // articulation vertices
g.two_edge_comp[v];  g.two_edge_count;   // 2-edge-connected components
// bridge tree: for each bridge (a, b): connect two_edge_comp[a] and two_edge_comp[b]
```

| | Time |
|---|---|
| `build` | O(V + E), iterative |

## Part 2 — How it works inside

**DFS tree + back edges.** A DFS on an undirected graph produces tree edges and *back edges* (to an ancestor). There are no "cross" edges in undirected DFS.

**low[v]** = the smallest discovery time `tin` reachable from v's subtree using tree edges downward and **one** back edge. It answers: "can v's subtree escape above v without using the edge to v's parent?"

- Edge parent p → child v is a **bridge** iff `low[v] > tin[p]`: the subtree of v has no way back to p or above, so cutting the edge isolates it.
- Non-root p is an **articulation point** iff some child v has `low[v] ≥ tin[p]`: v's subtree can't get above p without passing through p.
- The DFS root is an articulation point iff it has ≥ 2 DFS children.

**Multi-edges.** We skip only the *same edge id* we came through, not every edge to the parent — so two parallel edges correctly make neither a bridge.

**2-edge-connected components.** Remove all bridges; the remaining connected pieces are the components. They're joined by bridges into a tree (the bridge tree).

## Practice problems

- [CF 118E — Bertown roads](https://codeforces.com/problemset/problem/118/E) — orientation exists iff no bridges.
- [CF 1000E — We Need More Bosses](https://codeforces.com/problemset/problem/1000/E) — diameter of the bridge tree.
- [CF 732F — Tourist Reform](https://codeforces.com/problemset/problem/732/F) — biggest 2-edge-connected component + orientation.
