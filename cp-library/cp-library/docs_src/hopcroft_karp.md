---
title: Bipartite matching (Hopcroft-Karp)
level: Expert
summary: Maximum matching between a left and a right set in O(E√V); plus minimum vertex cover via König's theorem.
---
## Part 1 — Using it (black box)

**In one line:** pairs up as many items as possible between a left group and a right group, using only allowed pairs — in O(E√V).

### When to use it

A **bipartite graph** has two sides (left, right) and edges only between sides. A **matching** chooses edges so that no vertex is used twice. Maximum matching appears as:

- assign students to seats / workers to machines / boys to girls when each can only go with some partners;
- cover a grid with dominoes (cells coloured like a chessboard are the two sides);
- **minimum vertex cover** (fewest vertices touching every edge) = maximum matching (König's theorem) — e.g. "fewest rows/columns to cover all marked cells";
- **maximum independent set** in a bipartite graph = V − matching;
- **minimum path cover** of a DAG = V − matching (split each vertex into out-copy and in-copy).

**Signals in the statement:** two kinds of objects, "each used at most once", "maximum number of pairs", grid colouring, "cover all … with fewest lines".

**Use something else when:** an item can be used several times or edges have capacities → max flow (Dinic); pairs have costs → min-cost flow; the graph is not bipartite → general matching (blossom, not included).

### Interface

Left vertices `0..L−1` and right vertices `0..R−1` are numbered **separately**.

| Call / field | Meaning | Time |
|---|---|---|
| `HopcroftKarp hk(L, R)` | empty bipartite graph | O(L + R) |
| `hk.add_edge(l, r)` | allow left l to pair with right r | O(1) |
| `hk.max_matching()` | computes and returns the size of a maximum matching | O(E √V) |
| `hk.match_left[l]` | right partner of l, or −1 | O(1) |
| `hk.match_right[r]` | left partner of r, or −1 | O(1) |
| `hk.min_vertex_cover()` | `pair{left vertices, right vertices}` forming a minimum vertex cover (call after `max_matching`) | O(V + E) |

### How to use it, step by step

1. Decide what is "left" and what is "right", number each side from 0.
2. Add an edge for every allowed pair.
3. `int m = hk.max_matching();`
4. Read the pairs from `match_left`, or call `min_vertex_cover()`.

### Worked example

*Problem:* some cells of a grid are marked. One "shot" clears a whole row or column. Find the minimum number of shots to clear all marked cells (König: rows = left, columns = right, marked cell = edge), and print which rows/columns to shoot.

```example
// paste: hopcroft_karp
int main() {
    int R, C;
    cin >> R >> C;
    vector<string> g(R);
    for (auto& row : g) cin >> row;
    HopcroftKarp hk(R, C);
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (g[r][c] == '#') hk.add_edge(r, c);
    cout << hk.max_matching() << '\n';
    auto [rows, cols] = hk.min_vertex_cover();
    for (int r : rows) cout << "row " << r + 1 << ' ';
    for (int c : cols) cout << "col " << c + 1 << ' ';
    cout << '\n';
}
```

```input
3 4
#..#
....
.#.#
```

```output
2
row 1 row 3
```

(Rows 1 and 3 hold all marked cells, so two shots suffice; a matching of size 2 — (row 1, col 1) and (row 3, col 2) — proves that one shot is not enough.)

### Gotchas

- Left and right ids are independent: left 0 and right 0 are different vertices.
- Duplicate edges are harmless.
- `min_vertex_cover` is valid only after `max_matching()`.

## Part 2 — How it works inside

**Augmenting path.** A path that starts at a free left vertex, alternates non-matching / matching edges, and ends at a free right vertex. Flipping every edge on it (matched ↔ unmatched) increases the matching by 1. A matching is maximum exactly when no augmenting path exists (Berge's theorem).

**Simple Kuhn's algorithm** finds one augmenting path at a time: O(V·E).

**Hopcroft-Karp** finds many at once:

1. **BFS** from all free left vertices simultaneously, computing layers (`dist`) along alternating paths. Stop at the layer where a free right vertex appears — this is the length of the *shortest* augmenting paths.
2. **DFS** from each free left vertex, only stepping to the next layer, to find a maximal set of vertex-disjoint shortest augmenting paths; flip them all. Dead ends get `dist = −1` so they're never retried in this phase.

The shortest augmenting length grows every phase, and a counting argument shows only O(√V) phases are needed — hence O(E√V).

**König's theorem (vertex cover).** From every free left vertex, explore alternating paths. Let Z be everything reached. The cover is (left vertices **not** in Z) ∪ (right vertices **in** Z); its size equals the matching.

## Practice problems

- [CF 1139E — Maximize Mex](https://codeforces.com/problemset/problem/1139/E) — offline, augmenting one value at a time.
- [CF 387D — George and Interesting Graph](https://codeforces.com/problemset/problem/387/D) — try every centre, matching on the rest.
- [CF 1404E — Bricks](https://codeforces.com/problemset/problem/1404/E) — minimum vertex cover = matching (König).
