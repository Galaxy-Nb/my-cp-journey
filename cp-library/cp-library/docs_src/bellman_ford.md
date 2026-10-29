---
title: Bellman-Ford (negative weights, negative cycles)
level: Specialist
summary: Shortest paths with negative edges; finds a negative cycle and marks vertices whose distance is −∞. O(V·E).
---
## Part 1 — Using it (black box)

**In one line:** shortest paths that work even with **negative** edge weights, and that detect (and print) a **negative cycle** — at O(V·E) cost.

### When to use it

Negative weights appear when edges represent gains: earning money on some roads, a score you want to *maximise* (negate it to minimise), exchange rates (log of rates), or "time travel" wormholes. Dijkstra fails there. Bellman-Ford handles them, and it also answers:

- is there a **negative cycle** (an endless money loop, arbitrage)? which vertices does it make "−∞"?
- systems of **difference constraints** `x_v − x_u ≤ w`: add edge u → v with weight w; a negative cycle means no solution, otherwise `dist` is a valid assignment (start from a super-source connected to everyone with weight 0).

**Signals in the statement:** negative weights, "maximise the score along a path" (negate), "is there an infinitely profitable loop", "can the value become arbitrarily large/small", V ≤ 2500 and E ≤ 5000 (O(V·E) must fit).

**Use something else when:** all weights ≥ 0 → Dijkstra (much faster); all-pairs with V ≤ 500 → Floyd-Warshall (also handles negatives).

### Interface

Edges are a list of `tuple<int, int, W>` = `(from, to, weight)`, directed.

| Call | Returns | Time |
|---|---|---|
| `auto res = bellman_ford(n, edges, s)` | a struct with three fields | O(V · E) |
| `res.dist[v]` | shortest distance from s (`numeric_limits<W>::max()` if unreachable) — **meaningless if `neg_inf[v]`** | |
| `res.neg_inf[v]` | `true` if paths to v can be made arbitrarily cheap (a negative cycle is reachable from s and reaches v) | |
| `res.cycle` | vertices of one negative cycle reachable from s, in order (`{}` if none) | |

### How to use it, step by step

1. Collect edges as `(u, v, w)` (0-indexed). For undirected edges add both directions — but note an undirected negative edge is itself a negative cycle.
2. To *maximise* a path score, negate every weight and minimise.
3. Call `bellman_ford`, check `neg_inf[t]` first, then use `dist[t]`.
4. To detect a negative cycle anywhere (not only reachable from s), add a vertex n with 0-weight edges to all others and run from n.

### Worked example

*Problem (score maximisation):* rooms 1..n, tunnels with scores (may be negative). Starting at 1, reach n with the maximum total score; print −1 if the score can be made arbitrarily large.

```example
// paste: bellman_ford
int main() {
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, long long>> edges;
    for (int i = 0; i < m; i++) {
        int a, b; long long score;
        cin >> a >> b >> score;
        edges.push_back({a - 1, b - 1, -score});      // maximise score = minimise -score
    }
    auto res = bellman_ford(n, edges, 0);
    if (res.neg_inf[n - 1]) cout << -1 << '\n';
    else cout << -res.dist[n - 1] << '\n';
    cout << "negative cycle size: " << res.cycle.size() << '\n';
}
```

```input
4 5
1 2 3
2 4 -1
1 3 1
3 4 5
2 3 4
```

```output
12
negative cycle size: 0
```

(Routes to room 4: 1 → 2 → 4 scores 2, 1 → 3 → 4 scores 6, and 1 → 2 → 3 → 4 scores 3 + 4 + 5 = 12. If you add a tunnel `3 3 2` — a loop that earns 2 every time — room 4 becomes reachable with an unbounded score, and the program prints −1.)

### Gotchas

- `dist` of a `neg_inf` vertex is not a real distance — always check `neg_inf` first.
- With V = 10⁵ and E = 2·10⁵, O(V·E) = 2·10¹⁰: far too slow. Bellman-Ford is for small graphs (or SPFA heuristics, which can be hacked).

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
