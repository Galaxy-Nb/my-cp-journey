---
title: Bridges, articulation points, 2-edge-connected components
level: Expert
summary: Find edges and vertices whose removal disconnects an undirected graph, using one DFS with low-links.
---
## Part 1 — Using it (black box)

**In one line:** finds the edges (bridges) and vertices (articulation points) whose removal would disconnect an undirected graph, and groups vertices into 2-edge-connected components.

### When to use it

- **Bridge**: an edge that is the *only* connection between two parts — a critical road. Removing it splits a component.
- **Articulation point (cut vertex)**: a vertex whose removal splits a component — a critical router.
- **2-edge-connected component**: a maximal group where every two vertices stay connected even if any single edge fails. Contracting each group to a node turns the graph into a **bridge tree** — a tree, where tree techniques (diameter, LCA…) apply.

Typical tasks: "can we orient every road one-way so that the city stays strongly connected?" (yes ⇔ no bridges), "add one edge to minimise the number of bridges" (diameter of the bridge tree), "which junctions are critical?".

**Signals in the statement:** "if this road is destroyed, can we still…", "critical edges/vertices", "orient the edges so that everyone can reach everyone", undirected graph, n, m ≤ 2·10⁵–10⁶.

**Use something else when:** the graph is directed → SCC.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `LowLink g(n)` | empty undirected graph on n vertices | O(n) |
| `int id = g.add_edge(u, v)` | add an undirected edge; ids are 0, 1, 2, … in insertion order. Multi-edges are allowed | O(1) |
| `g.build()` | run the algorithm (call once, after all edges) | O(V + E) |
| `g.bridges` | `vector<int>`: ids of bridge edges | |
| `g.articulation` | `vector<int>`: articulation vertices | |
| `g.two_edge_comp[v]` | 2-edge-connected component id of v (0..`two_edge_count`−1) | |
| `g.edges[id]` | `{u, v}` of edge id | |

### How to use it, step by step

1. Add all edges (remember the ids if you need to report specific edges).
2. Call `build()`.
3. Read `bridges` / `articulation`, or build the bridge tree: for each bridge `(a, b)` connect `two_edge_comp[a]` and `two_edge_comp[b]`.

### Worked example

*Problem:* print the bridges (as vertex pairs), the articulation points, and the number of 2-edge-connected components.

```example
// paste: bridges_articulation
int main() {
    int n, m;
    cin >> n >> m;
    LowLink g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g.add_edge(a - 1, b - 1);
    }
    g.build();
    for (int id : g.bridges) cout << g.edges[id].first + 1 << '-' << g.edges[id].second + 1 << ' ';
    cout << '\n';
    for (int v : g.articulation) cout << v + 1 << ' ';
    cout << '\n' << g.two_edge_count << '\n';
}
```

```input
6 6
1 2
2 3
3 1
3 4
4 5
5 6
```

```output
3-4 4-5 5-6
3 4 5
4
```

(The triangle 1–2–3 survives any single edge failure; everything after it hangs on a chain of bridges.)

### Gotchas

- Two parallel edges between the same pair are **not** bridges — the code handles that by tracking edge ids.
- Self-loops are harmless but useless; skip them if you like.
- The graph may be disconnected; each component is processed.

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
