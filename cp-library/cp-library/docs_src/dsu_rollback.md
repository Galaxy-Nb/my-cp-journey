---
title: DSU with rollback
level: Candidate Master
summary: A union-find that can undo its last unions — the engine of offline dynamic connectivity.
---
## Part 1 — Using it (black box)

**When to use.** You need DSU, but you must also *remove* edges — and you know all operations in advance (offline). Classic setups: divide & conquer over time ("segment tree on queries"), recursive search that adds edges going down and undoes them coming back up, "answer for each removed edge".

```cpp
RollbackDSU d(n);
int t = d.snapshot();   // remember the current state
d.unite(a, b);  d.unite(c, e);
d.same(a, b);  d.size(a);  d.components;
d.rollback(t);          // undo everything since the snapshot
d.undo();               // undo just the most recent unite() call
```

| Operation | Time |
|---|---|
| `unite`, `find`, `same`, `size` | O(log n) |
| `undo` | O(1) |
| `rollback(t)` | O(number of undone unites) |

> **Gotchas.** Undo works in **stack order** only (last done, first undone). There is no path compression — that is intentional, compression changes many pointers and cannot be undone cheaply.

## Part 2 — How it works inside

**Why no path compression.** Union by size alone already keeps every tree's height ≤ log₂ n, so `find` is O(log n). And a `unite` now changes exactly two numbers: the parent of one root and the size of the other. Store those two old values on a history stack and you can restore them in O(1).

**History.** Each `unite` pushes `(attached root b, old size entry of a)`. A `unite` that did nothing pushes a dummy marker, so "number of unite calls" and "history length" always match — that makes `snapshot`/`rollback` trivial.

**Offline dynamic connectivity (the big application).** Each edge exists during some time interval [added, removed). Build a segment tree over time; put each edge into the O(log T) nodes that cover its interval. DFS the segment tree: on entering a node, `unite` its edges; at a leaf (a moment in time) answer that query; on leaving, `rollback`. Every edge is united O(log T) times, each O(log n) — total O(m log T log n).

## Practice problems

- [CF 1681F — Unique Occurrences](https://codeforces.com/problemset/problem/1681/F) — divide & conquer over colours with rollback.
- [CF 891C — Envy](https://codeforces.com/problemset/problem/891/C) — check MST edge sets with rollback.
- [CF 1140F — Extending Set of Points](https://codeforces.com/problemset/problem/1140/F) — offline dynamic connectivity on a segment tree over time.
