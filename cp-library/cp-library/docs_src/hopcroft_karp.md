---
title: Bipartite matching (Hopcroft-Karp)
level: Expert
summary: Maximum matching between a left and a right set in O(E√V); plus minimum vertex cover via König's theorem.
---
## Part 1 — Using it (black box)

**When to use.** Pair items from two groups (students–projects, rows–columns, numbers–values) where each item is used at most once, maximise the number of pairs. Also: minimum vertex cover = maximum matching (König), maximum independent set = V − matching, minimum path cover in a DAG = V − matching.

```cpp
HopcroftKarp hk(L, R);          // left 0..L-1, right 0..R-1
hk.add_edge(l, r);
int m = hk.max_matching();
hk.match_left[l];  hk.match_right[r];   // partner or -1
auto [coverL, coverR] = hk.min_vertex_cover();   // |coverL| + |coverR| == m
```

| | Time |
|---|---|
| `max_matching` | O(E √V) |
| `min_vertex_cover` | O(V + E) |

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
