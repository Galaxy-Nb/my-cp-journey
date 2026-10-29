---
title: Eulerian path & circuit (Hierholzer)
level: Expert
summary: A walk using every edge exactly once — existence test and construction in O(V + E).
---
## Part 1 — Using it (black box)

**When to use.** "Use every edge (domino, word overlap, road) exactly once", reconstructing a string from all its k-length pieces (de Bruijn style), drawing a figure without lifting the pen.

```cpp
EulerPath ep(n, /*directed=*/true);
ep.add_edge(u, v);
auto [ok, verts, eids] = ep.find();        // or ep.find(start)
// ok: an Euler path exists; verts = vertex sequence (m + 1 items), eids = edge ids in order
bool circuit = ok && verts.front() == verts.back();
```

**Existence rules** (all edges must be in one connected piece):

| | Euler circuit | Euler path |
|---|---|---|
| undirected | every degree even | 0 or 2 odd-degree vertices (start at one) |
| directed | in = out everywhere | one vertex out = in + 1 (start), one in = out + 1 (end), rest equal |

| | Time |
|---|---|
| `find` | O(V + E), iterative |

## Part 2 — How it works inside

**Hierholzer's algorithm.** Walk from the start along unused edges, marking them, until you get stuck. In a graph satisfying the rules you can only get stuck at the end vertex. Some edges may be left unused — but they form loops attached to vertices you passed. Backtrack along your walk; at any vertex with unused edges, walk a loop from there and *splice* it into the path.

**Stack formulation (the code).** Keep a stack of vertices. Look at the top vertex: if it still has an unused edge, take it and push the other end. If not, pop it and append it to the answer. The answer comes out **reversed**, so reverse at the end. Each edge is used once and each vertex's adjacency pointer only moves forward → linear time.

**Connectivity check.** If the produced path has fewer than m edges, some edges were in another component → no Euler path.

## Practice problems

- [CF 508D — Tanya and Password](https://codeforces.com/problemset/problem/508/D) — edges = 3-letter pieces, vertices = 2-letter prefixes.
- [CF 723E — One-Way Reform](https://codeforces.com/problemset/problem/723/E) — pair odd vertices with a dummy, orient along an Euler circuit.
- [CF 1361C — Johnny and Megan's Necklace](https://codeforces.com/problemset/problem/1361/C) — binary search + Euler circuit.
