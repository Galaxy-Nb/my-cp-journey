---
title: Rerooting DP
level: Expert
summary: Compute a tree DP for every possible root at once, in O(n) instead of O(n²).
---
## Part 1 — Using it (black box)

**When to use.** You can write a tree DP for one fixed root, but the problem asks the answer "for every vertex as the root": sum of distances to all vertices, farthest vertex from every vertex, number of ways to orient edges with v as root…

You describe the DP with three things:

| Piece | Meaning |
|---|---|
| `identity` | value of "no children" |
| `merge(a, b)` | combine contributions of two children (associative, commutative) |
| `add_root(children, v)` | value of the subtree rooted at v, given the merged children |

```cpp
// sum of distances from every vertex: T = {size, sum of depths}
using P = pair<long long, long long>;
auto ans = rerooting(adj, P{0, 0},
    [](P a, P b) { return P{a.first + b.first, a.second + b.second}; },
    [](P c, int v) { return P{c.first + 1, c.second + c.first}; });
// ans[v].second = sum of distances from v
// height (max distance): T = int, merge = max, add_root(c, v) = c + 1, identity = -1  -> ans[v] = eccentricity
```

| | Time |
|---|---|
| total | O(n) merges (iterative, no recursion) |

## Part 2 — How it works inside

**Two passes.**

1. **Down pass** (root at 0, children before parents): `down[v] = add_root(merge of down[c] over children c, v)` — the usual DP.
2. **Up pass** (parents before children): for each child c of v, compute `up[c]` = value of "the tree on v's side when the edge v–c is cut", seen as a subtree rooted at v. It combines v's other children and `up[v]` (everything above v).

Then the answer for v as root combines all its neighbours: its children's `down` values and its parent side `up[v]`.

**The prefix/suffix trick.** For `up[c]` we need "merge of all children of v *except c*". Recomputing for each child would be O(deg²). Instead compute prefix merges `pre[i]` and suffix merges `suf[i]` of the children list; "all except child i" = `merge(pre[i], suf[i+1])`. Total O(deg) per vertex → O(n) overall, and no division/inverse is needed (so it works for max, too).

**Sum-of-distances example.** For a subtree of v: size = Σ sizes + 1, and every node in a child subtree is one step further from v than from the child, so sumdist = Σ (child sumdist + child size). That is exactly `add_root(c, v) = {c.size + 1, c.sum + c.size}`.

## Practice problems

- [CF 1187E — Tree Painting](https://codeforces.com/problemset/problem/1187/E) — answer = max over roots of Σ subtree sizes.
- [CF 1092F — Tree with Maximum Cost](https://codeforces.com/problemset/problem/1092/F) — Σ dist·a over all roots.
- [CF 219D — Choosing Capital for Treeland](https://codeforces.com/problemset/problem/219/D) — edges to reverse for each root.
