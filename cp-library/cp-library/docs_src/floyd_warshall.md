---
title: Floyd-Warshall (all-pairs shortest paths)
level: Pupil
summary: Shortest distances between every pair of vertices in O(V³) — three nested loops.
---
## Part 1 — Using it (black box)

**In one line:** the shortest distance between **every pair** of vertices, with three nested loops — O(V³).

### When to use it

When V is small (≤ ~500) and you need distances between many different pairs, Floyd-Warshall is the simplest correct tool: it handles negative edges, finds negative cycles, and its code can't really go wrong.

**Signals in the statement:** n ≤ 100–500 cities; queries "distance between u and v" for arbitrary pairs; "after each step, remove/add a vertex and report the sum of all pairwise distances"; transitive closure ("can u reach v?" for all pairs — use booleans).

**Use something else when:** V is large → Dijkstra from each needed source; you need only one source → Dijkstra / BFS.

### Interface

| Call | What it does / returns | Time / memory |
|---|---|---|
| `auto d = make_dist_matrix<W>(n)` | n×n matrix with 0 on the diagonal and "infinity" (`numeric_limits<W>::max() / 2`) elsewhere | O(n²) |
| `d[u][v] = min(d[u][v], w)` | add an edge yourself (use `min` for parallel edges) | |
| `floyd_warshall(d)` | turns `d` into all-pairs shortest distances in place | O(n³) / O(n²) |
| after the call: `d[u][v] >= max/2` | v unreachable from u | |
| after the call: `d[i][i] < 0` | i lies on a negative cycle | |

### How to use it, step by step

1. `auto d = make_dist_matrix<long long>(n);`
2. For each edge, `d[u][v] = min(d[u][v], w)` (and `d[v][u]` too if undirected).
3. `floyd_warshall(d);`
4. Read `d[u][v]`; compare with `numeric_limits<long long>::max() / 2` to detect "no path".

### Worked example

*Problem:* n cities, m roads (undirected, with lengths), q queries "u v": print the shortest distance or −1.

```example
// paste: floyd_warshall
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    auto d = make_dist_matrix<long long>(n);
    for (int i = 0; i < m; i++) {
        int a, b; long long w;
        cin >> a >> b >> w;
        a--, b--;
        d[a][b] = min(d[a][b], w);
        d[b][a] = min(d[b][a], w);
    }
    floyd_warshall(d);
    const long long INF = numeric_limits<long long>::max() / 2;
    while (q--) {
        int u, v;
        cin >> u >> v;
        long long x = d[u - 1][v - 1];
        cout << (x >= INF ? -1 : x) << '\n';
    }
}
```

```input
4 3 3
1 2 5
2 3 2
1 3 9
1 3
3 1
1 4
```

```output
7
7
-1
```

### Gotchas

- Loop order matters: the "intermediate vertex" k must be the **outer** loop (the code does this).
- 500³ = 1.25·10⁸ — fine; 1000³ = 10⁹ — usually too slow.
- Memory n² `long long`: 5000² would be 200 MB. Floyd is for small n anyway.

## Part 2 — How it works inside

**DP over allowed stopovers.** Let `d_k[i][j]` = shortest path from i to j that only uses vertices `0..k−1` as intermediate stops. Allowing one more vertex k, the best path either doesn't use k (`d_k[i][j]`) or goes i → k → j (`d_k[i][k] + d_k[k][j]`). So

`d[i][j] = min(d[i][j], d[i][k] + d[k][j])` for k = 0, 1, …, n−1.

It's safe to update the matrix in place because row k and column k don't change during iteration k. That's why k must be the outer loop — with k inside, you'd use paths that aren't computed yet.

**Reverse use.** Problems that *remove* vertices one by one: reverse time, *add* vertices in reverse order, and after adding vertex k answer using only the added ones — exactly the loop above (CF 295B).

## Practice problems

- [CF 295B — Greg and Graph](https://codeforces.com/problemset/problem/295/B) — add vertices in reverse order.
- [CF 1204C — Anna, Svyatoslav and Maps](https://codeforces.com/problemset/problem/1204/C) — shortest path lengths between all pairs.
- [CF 33B — String Problem](https://codeforces.com/problemset/problem/33/B) — 26-letter graph, all-pairs costs.
