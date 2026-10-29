---
title: Bellman-Ford (negative weights, negative cycles)
level: Specialist
summary: Shortest paths with negative edges; finds a negative cycle and marks vertices whose distance is −∞. O(V·E).
---
## Part 1 — Using it (black box)

```cpp
vector<tuple<int, int, long long>> edges;   // (from, to, weight), directed
auto res = bellman_ford(n, edges, s);
res.dist[v];      // shortest distance (LLONG_MAX if unreachable)
res.neg_inf[v];   // true -> can be made arbitrarily small (ignore dist[v] then)
res.cycle;        // vertices of one negative cycle reachable from s, in order; {} if none
```

| | Time |
|---|---|
| `bellman_ford` | O(V · E) |

**Finding any negative cycle in the whole graph** (not just reachable from s): add a new vertex n with 0-weight edges to every vertex and run from n.

## Part 2 — How it works inside

**Relax everything, many times.** One *round* relaxes every edge once: `dist[v] = min(dist[v], dist[u] + w)`. After round k, `dist[v]` is at most the shortest path using ≤ k edges. A shortest path without cycles has ≤ V − 1 edges, so V − 1 rounds suffice — if there is no negative cycle.

**Detecting a negative cycle.** If something still improves in round V, some shortest "path" has ≥ V edges, i.e. repeats a vertex — it goes around a cycle that lowers the cost: a negative cycle.

**Extracting it.** Take the last improved vertex and follow parent pointers V times; you are now certainly *inside* the cycle (the parent chain must loop). Walk parents again until you return to the same vertex — that loop is the cycle.

**−∞ vertices.** Anything reachable from a vertex that can still be relaxed can get arbitrarily cheap. Another V rounds of propagation mark them all.

## Practice problems

Codeforces has very few pure Bellman-Ford tasks (most negative-weight problems are disguised), so two of these are from CSES, the standard training set:

- [CSES 1673 — High Score](https://cses.fi/problemset/task/1673) — longest path = negate weights; report −1 if a reachable vertex is −∞ (`neg_inf`).
- [CSES 1197 — Cycle Finding](https://cses.fi/problemset/task/1197) — print a negative cycle (add the super-source trick).
- [CF 986F — Oppa Funcan Style Remastered](https://codeforces.com/problemset/problem/986/F) — shortest paths over residues; the same relaxation idea in a disguised graph.
