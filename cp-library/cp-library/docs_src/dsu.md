---
title: Disjoint Set Union (Union-Find)
level: Pupil
summary: Merge groups and ask "are x and y in the same group?" in almost O(1). Plus a weighted version for difference constraints.
---
## Part 1 — Using it (black box)

**In one line:** keeps elements in groups; joining two groups and asking "same group?" both take practically constant time.

### When to use it

Think of n people who start as strangers; over time pairs become friends, and friendship is transitive (friends of friends are in the same circle). DSU answers "are these two in the same circle?" and "how big is this circle?" while circles keep merging.

**Signals in the statement:**

- edges are **added** to a graph over time, and you ask about connectivity / component sizes / number of components;
- Kruskal's minimum spanning tree (take edges cheapest first, skip those inside one component);
- offline tricks: sort queries by a threshold and add edges with weight ≤ threshold one by one;
- "these two variables are equal", "these two cells are merged", grid flood-fill when cells appear one at a time;
- **with weights (PotentialDSU):** constraints like "x_b − x_a = w" or "a and b have the same/different parity", and you must check consistency.

**Use something else when:** edges are also **removed** → DSU with rollback (offline) or link-cut tree; you need the actual path between two vertices → BFS/DFS on the graph.

### Interface

Elements are `0 .. n−1`.

| Call | What it does / returns | Time |
|---|---|---|
| `DSU d(n)` | n single-element groups | O(n) |
| `d.unite(a, b)` | merges the groups of a and b; returns `true` if they were different, `false` if already together | ≈ O(1)* |
| `d.same(a, b)` | `true` if a and b are in one group | ≈ O(1)* |
| `d.find(a)` | the group's representative (same value for all members; changes after unions) | ≈ O(1)* |
| `d.size(a)` | number of elements in a's group | ≈ O(1)* |
| `d.components` | current number of groups (a variable, not a function) | O(1) |
| `d.groups()` | `vector<vector<int>>` with all groups | O(n) |
| `PotentialDSU<T> p(n)` | groups + a hidden value per element, all unknown | O(n) |
| `p.unite(a, b, w)` | records the fact "value[b] − value[a] = w"; returns `false` if it **contradicts** what is already known | ≈ O(1)* |
| `p.same(a, b)` | is the difference between a and b known? | |
| `p.difference(a, b)` | value[b] − value[a] (only valid if `same(a, b)`) | |

\* amortised O(α(n)); α(n) ≤ 4 for any realistic n.

### How to use it, step by step

1. Map your objects to indices 0..n−1 (grid cell (r, c) → `r * m + c`; 1-indexed vertices → subtract 1).
2. Create `DSU d(n)`.
3. For each "join" event call `d.unite(a, b)`; use its return value when you need to know whether something new happened (e.g. Kruskal takes an edge iff `unite` returns true; "redundant edge" iff it returns false).
4. Answer questions with `same`, `size`, `components`.

### Worked example

*Problem:* n computers, m cables added one by one. After each cable print the number of networks and the size of the biggest network; also report cables that were useless (both ends already connected).

```example
// paste: dsu
int main() {
    int n, m;
    cin >> n >> m;
    DSU d(n);
    int biggest = 1;
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;                                   // to 0-indexed
        if (!d.unite(a, b)) cout << "cable " << i << " useless\n";
        biggest = max(biggest, d.size(a));
        cout << d.components << ' ' << biggest << '\n';
    }
    cout << (d.same(0, 4) ? "0 and 4 connected" : "0 and 4 not connected") << '\n';
}
```

```input
5 4
1 2
3 4
2 1
1 3
```

```output
4 2
3 2
cable 3 useless
3 2
2 4
0 and 4 not connected
```

### Gotchas

- DSU can only merge. "Remove an edge" is impossible here — but many removal problems become addition problems if you **process the events backwards**.
- `find(a)` values are just labels; don't store them across later unions (they may change).
- For the weighted version, choose `T` so that differences fit (`long long`); for parity constraints use values mod 2 with a wrapper type, or `long long` and check `% 2`.

## Part 2 — How it works inside

**A forest of leaders.** Each group is a tree; every element points to a parent, and the root is the group's leader. Two elements are in the same group exactly when they reach the same root.

<div class="figure"><svg viewBox="0 0 520 150" width="520" role="img" aria-label="Union by size attaches the smaller tree under the larger root">
<g style="stroke:var(--muted);stroke-width:1.5">
<line x1="90" y1="40" x2="50" y2="110"/><line x1="90" y1="40" x2="130" y2="110"/>
<line x1="300" y1="40" x2="300" y2="110"/>
<line x1="420" y1="40" x2="380" y2="110"/><line x1="420" y1="40" x2="460" y2="110"/></g>
<g style="fill:var(--card);stroke:var(--accent);stroke-width:2">
<circle cx="90" cy="40" r="17"/><circle cx="50" cy="110" r="17"/><circle cx="130" cy="110" r="17"/>
<circle cx="300" cy="40" r="17"/><circle cx="300" cy="110" r="17"/>
<circle cx="420" cy="40" r="17"/><circle cx="380" cy="110" r="17"/><circle cx="460" cy="110" r="17"/></g>
<g style="fill:var(--fg);font-size:14px" text-anchor="middle">
<text x="90" y="45">1</text><text x="50" y="115">4</text><text x="130" y="115">7</text>
<text x="300" y="45">2</text><text x="300" y="115">5</text>
<text x="420" y="45">3</text><text x="380" y="115">6</text><text x="460" y="115">8</text>
<text x="90" y="145" style="fill:var(--muted);font-size:12px">group {1,4,7}</text>
<text x="300" y="145" style="fill:var(--muted);font-size:12px">group {2,5}</text>
<text x="420" y="145" style="fill:var(--muted);font-size:12px">group {3,6,8}</text></g></svg>
<figcaption>Three groups. Each element stores its parent; the root is the leader.</figcaption></div>

**unite(a, b)**: find both roots and point one root at the other. Done naïvely, trees can become long chains and `find` becomes O(n). Two small rules fix that:

1. **Union by size** — attach the *smaller* tree under the *bigger* root. An element only gets deeper when its group at least doubles, so depth ≤ log₂ n.
2. **Path compression** — after `find(x)` walks up to the root, re-point every node on that path directly to the root. Future finds from those nodes take one step.

Together these give the inverse-Ackermann bound α(n): grows so slowly it is ≤ 4 for n up to 2⁶⁵⁵³⁶.

**Storage trick.** One array `parent_or_size`: a non-negative entry is a parent index; a negative entry marks a root and stores `−size`. Saves memory and keeps everything in one cache-friendly array.

**Potential (weighted) DSU.** Each element also stores `diff[x] = value[x] − value[parent[x]]`. Summing diffs up the path gives `value[x] − value[root]`; path compression adds them up as it re-points nodes. To record `value[b] − value[a] = w`, compute what the two roots' difference must be (`w + pot(a) − pot(b)`) and store it on the attached root. If a and b are already together, just check consistency. Used for "is this set of equations / parity constraints consistent?".

## Practice problems

- [CF 1213G — Path Queries](https://codeforces.com/problemset/problem/1213/G) — add edges in sorted order, count pairs via sizes.
- [CF 25D — Roads not only in Berland](https://codeforces.com/problemset/problem/25/D) — find redundant edges and components.
- [CF 1850H — The Third Letter](https://codeforces.com/problemset/problem/1850/H) — weighted DSU for "a is d ahead of b" constraints.
