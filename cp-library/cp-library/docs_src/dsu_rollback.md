---
title: DSU with rollback
level: Candidate Master
summary: A union-find that can undo its last unions — the engine of offline dynamic connectivity.
---
## Part 1 — Using it (black box)

**In one line:** a DSU that remembers its history, so you can undo the most recent unions in reverse order.

### When to use it

Plain DSU can only merge. Many harder problems need "add some edges, look at the result, then go back to how it was". If the undo always happens in **stack order** (last added = first removed), a rollback DSU does it cheaply. Typical settings:

- **Offline dynamic connectivity**: edges are added *and removed* over time, and queries ask about connectivity at certain moments. Each edge lives during a time interval; put the intervals on a segment tree over time and walk it, uniting on the way down and rolling back on the way up.
- **Divide and conquer** over the input (e.g. over colours, over queries): the recursion naturally adds things and must undo them when it returns.
- **Backtracking search** that tries adding a set of edges and undoes the attempt.

**Signals in the statement:** "edges are added and deleted", "answer for every removed element", "for each colour, consider the graph without edges of that colour", all queries known in advance.

**Use something else when:** you only ever add → plain DSU (faster); changes must be answered *online* on a forest → link-cut tree.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `RollbackDSU d(n)` | n single-element groups | O(n) |
| `d.unite(a, b)` | merge; returns `true` if they were different. **Every call is recorded**, even a useless one | O(log n) |
| `d.same(a, b)`, `d.find(a)`, `d.size(a)`, `d.components` | same meaning as in DSU | O(log n) |
| `int t = d.snapshot()` | a "save point" (the current history length) | O(1) |
| `d.rollback(t)` | undo every `unite` made after snapshot t | O(#undone) |
| `d.undo()` | undo exactly the last `unite` call | O(1) |

### How to use it, step by step

1. Create the structure once.
2. Before a group of tentative unions, take `int t = d.snapshot();`.
3. Do the unions and answer what you need.
4. Call `d.rollback(t)` to return to the saved state. Rollbacks must be **nested** like brackets: always roll back the most recent snapshot first.

### Worked example

*Problem:* a graph with n vertices and some permanent edges. Then q "what-if" questions, each listing k extra edges: how many components would there be with these extra edges? Each question is independent (the extra edges disappear afterwards).

```example
// paste: dsu_rollback
int main() {
    int n, m;
    cin >> n >> m;
    RollbackDSU d(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        d.unite(a - 1, b - 1);
    }
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        int t = d.snapshot();                 // save point
        for (int i = 0; i < k; i++) {
            int a, b;
            cin >> a >> b;
            d.unite(a - 1, b - 1);
        }
        cout << d.components << '\n';
        d.rollback(t);                        // forget this question's edges
    }
    cout << "after all questions: " << d.components << '\n';
}
```

```input
5 1
1 2
3
1 3 4
2 2 3 4 5
0
```

```output
3
2
4
after all questions: 4
```

### Gotchas

- No path compression is used (on purpose), so `find` is O(log n) instead of almost O(1); the whole structure is a bit slower than DSU.
- Undo only in stack order. If you need to remove an arbitrary old edge, reorganise the problem (segment tree over time) so removals become nested.

## Part 2 — How it works inside

**Why no path compression.** Union by size alone already keeps every tree's height ≤ log₂ n, so `find` is O(log n). And a `unite` now changes exactly two numbers: the parent of one root and the size of the other. Store those two old values on a history stack and you can restore them in O(1).

**History.** Each `unite` pushes `(attached root b, old size entry of a)`. A `unite` that did nothing pushes a dummy marker, so "number of unite calls" and "history length" always match — that makes `snapshot`/`rollback` trivial.

**Offline dynamic connectivity (the big application).** Each edge exists during some time interval [added, removed). Build a segment tree over time; put each edge into the O(log T) nodes that cover its interval. DFS the segment tree: on entering a node, `unite` its edges; at a leaf (a moment in time) answer that query; on leaving, `rollback`. Every edge is united O(log T) times, each O(log n) — total O(m log T log n).

## Practice problems

- [CF 1681F — Unique Occurrences](https://codeforces.com/problemset/problem/1681/F) — divide & conquer over colours with rollback.
- [CF 891C — Envy](https://codeforces.com/problemset/problem/891/C) — check MST edge sets with rollback.
- [CF 1140F — Extending Set of Points](https://codeforces.com/problemset/problem/1140/F) — offline dynamic connectivity on a segment tree over time.
