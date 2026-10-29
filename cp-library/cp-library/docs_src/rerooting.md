---
title: Rerooting DP
level: Expert
summary: Compute a tree DP for every possible root at once, in O(n) instead of O(n²).
---
## Part 1 — Using it (black box)

**In one line:** computes a tree DP's answer **for every vertex as the root** in O(n), instead of running the DP n times.

### When to use it

You know how to compute something with a DFS from one fixed root — but the problem asks for it with *each* vertex as the root:

- sum of distances from every vertex to all others;
- for every vertex, the farthest vertex (eccentricity, tree height when rooted there);
- the best root to choose ("choose the capital so that the fewest roads must be reversed");
- counting something (orderings, colourings) when the tree is rooted at each vertex.

**Signals in the statement:** "for each vertex v, if the tree were rooted at v…", "choose the root to maximise/minimise…", n ≤ 2·10⁵ (so n separate DFS runs, O(n²), are too slow).

**Use something else when:** you need the value for one root only → plain DFS; the "for each vertex" quantity is about its subtree in a fixed rooting → plain DFS.

### Interface

```cpp
vector<T> ans = rerooting(adj, identity, merge, add_root);
```

You describe the DP by how a vertex combines its children:

| Piece | Meaning |
|---|---|
| `T` | the information about a rooted subtree (number, pair, struct) |
| `identity` | value for "no children" (`merge(identity, x) == x`) |
| `merge(a, b) -> T` | combine the contributions of two children (must be associative and commutative) |
| `add_root(c, v) -> T` | the value of the subtree rooted at v, given `c` = all its children merged |
| **returns** | `ans[v]` = `add_root(merge of all neighbours, v)` when v is the root |

Time: O(n) merges, iterative (no recursion limits). Edge weights: fold them into `add_root` if they're per vertex, or extend T.

### How to use it, step by step

1. Write the normal single-root DP as: `dp[v] = add_root(merge over children c of dp[c], v)`.
2. Check that `merge` doesn't care about order and has an identity.
3. Pass those pieces to `rerooting`; read `ans[v]`.

Recipes:

| Want for every root | `T` | `identity` | `merge` | `add_root(c, v)` |
|---|---|---|---|---|
| sum of distances | `{size, sum}` | `{0, 0}` | add both | `{c.size + 1, c.sum + c.size}` |
| height (max depth) | `int` | `−1` | `max` | `c + 1` |
| subtree size (sanity) | `int` | `0` | `+` | `c + 1` |

### Worked example

*Problem:* for every vertex print the sum of distances to all other vertices and the farthest distance from it.

```example
// paste: rerooting
int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    using P = pair<long long, long long>;   // {size, sum of depths}
    auto sums = rerooting(adj, P{0, 0},
        [](P a, P b) { return P{a.first + b.first, a.second + b.second}; },
        [](P c, int) { return P{c.first + 1, c.second + c.first}; });
    auto height = rerooting(adj, -1,
        [](int a, int b) { return max(a, b); },
        [](int c, int) { return c + 1; });
    for (int v = 0; v < n; v++) cout << sums[v].second << ' ' << height[v] << '\n';
}
```

```input
5
1 2
2 3
3 4
3 5
```

```output
9 3
6 2
5 2
8 3
8 3
```

### Gotchas

- `merge` must be commutative because neighbours are combined in an arbitrary order.
- The vertex itself is added in `add_root`, not in `merge` — otherwise it gets counted once per child.
- If `T` is large (vectors), the prefix/suffix arrays copy it a lot; keep `T` small.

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
