---
title: Disjoint Set Union (Union-Find)
level: Pupil
summary: Merge groups and ask "are x and y in the same group?" in almost O(1). Plus a weighted version for difference constraints.
---
## Part 1 — Using it (black box)

**When to use.** Elements start alone; you repeatedly *join* two groups and ask whether two elements are in the same group, or a group's size. Connectivity while adding edges, Kruskal's MST, merging friend circles, offline problems processed in sorted order.

```cpp
DSU d(n);
d.unite(a, b);       // join groups; returns false if they were already together
d.same(a, b);        // same group?
d.find(a);           // group representative ("leader")
d.size(a);           // size of a's group
d.components;        // number of groups
d.groups();          // list of all groups

PotentialDSU<long long> p(n);   // also stores value[x] - value[leader]
p.unite(a, b, w);    // records value[b] - value[a] = w ; false if it contradicts earlier facts
p.difference(a, b);  // value[b] - value[a]  (only if same(a, b))
```

| Operation | Time |
|---|---|
| `unite`, `find`, `same`, `size` | O(α(n)) amortised — practically constant (α(n) ≤ 4 for any n you'll meet) |
| `groups` | O(n) |

> **Gotcha.** DSU can only **join**, never split. If edges are also deleted, look at DSU with rollback (offline) or link-cut trees.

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
