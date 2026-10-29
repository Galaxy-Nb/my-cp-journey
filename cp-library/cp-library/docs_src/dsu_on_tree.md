---
title: DSU on tree (small-to-large, "sack")
level: Candidate Master
summary: Answer a question about every subtree's multiset of values in O(n log n) add/remove steps.
---
## Part 1 — Using it (black box)

**In one line:** answers a question about **every** subtree's collection of values (most frequent colour, number of distinct values…) in O(n log n) total, by reusing the biggest child's work.

### When to use it

You need an answer for each vertex v, computed from the multiset of values in v's subtree, and that answer is easy to maintain when you **add** or **remove** one vertex — but you can't combine two children's answers cheaply. Examples:

- number of distinct colours in each subtree;
- the colour that appears most often in each subtree (and the sum of all such colours);
- for queries "(v, d)": how many vertices at depth d are in v's subtree (attach queries to v, answer in the callback);
- whether the letters at depth d in v's subtree can form a palindrome.

**Signals in the statement:** "for every vertex, consider its subtree…", "query (v, k) about the subtree of v", colours/frequencies, n ≤ 10⁵–10⁶, offline.

**Use something else when:** the answer is a sum/min/max of subtree values → simple DFS; subtree queries with updates → Euler tour + Fenwick/segment tree.

### Interface

```cpp
dsu_on_tree(adj, root, add, remove, query);
```

| Parameter | Meaning |
|---|---|
| `adj` | the tree, `vector<vector<int>>`, 0-indexed |
| `root` | the root vertex |
| `add(x)` | put vertex x's data into your **global** structure |
| `remove(x)` | take vertex x's data out again |
| `query(v)` | called exactly once per vertex, at the moment the structure contains **exactly v's subtree** — read your answer for v here |

Time: O(n log n) calls of `add` / `remove`. Recursion depth = height of the tree.

### How to use it, step by step

1. Decide the global state (e.g. `cnt[colour]`, `distinct`, `best_count`) and declare it before the call.
2. Write `add` and `remove` to keep it up to date in O(1) (or O(log n)).
3. In `query(v)`, copy the current answer into `ans[v]` — and answer any offline queries attached to v.
4. Print `ans` afterwards.

### Worked example

*Problem:* for every vertex, print the number of distinct colours in its subtree and the largest number of times any single colour appears there (tree rooted at 1).

```example
// paste: dsu_on_tree
int main() {
    int n;
    cin >> n;
    vector<int> col(n);
    for (auto& c : col) cin >> c;           // colours 1..n
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    vector<int> cnt(n + 1, 0), freq_of(n + 2, 0);   // freq_of[k] = #colours appearing k times
    int distinct = 0, top = 0;
    vector<pair<int, int>> ans(n);
    dsu_on_tree(adj, 0,
        [&](int x) {
            int c = col[x];
            freq_of[cnt[c]]--;
            if (cnt[c]++ == 0) distinct++;
            freq_of[cnt[c]]++;
            top = max(top, cnt[c]);
        },
        [&](int x) {
            int c = col[x];
            freq_of[cnt[c]]--;
            if (cnt[c] == top && freq_of[cnt[c]] == 0) top--;
            if (--cnt[c] == 0) distinct--;
            freq_of[cnt[c]]++;
        },
        [&](int v) { ans[v] = {distinct, top}; });
    for (auto [d, t] : ans) cout << d << ' ' << t << '\n';
}
```

```input
5
1 2 1 2 2
1 2
1 3
2 4
2 5
```

```output
2 3
1 3
1 1
1 1
1 1
```

### Gotchas

- The structure must be global and shared; `remove` is used to clear light subtrees, so it must exactly undo `add`.
- Tracking a maximum under removals needs care (the `freq_of` trick above).
- Very deep trees (chains of 10⁶) may overflow the default local stack; Codeforces has a large stack, or run with `ulimit -s unlimited` locally.

## Part 2 — How it works inside

**Naïve.** For each v, add its whole subtree, answer, clear: O(n²) on a chain.

**Keep the biggest child.** Process v like this:

1. Solve all **light** children (not the biggest subtree) and *throw away* their data afterwards.
2. Solve the **heavy** child and **keep** its data in the structure.
3. Add the light children's subtrees again (and v itself) on top of it. Now the structure holds exactly v's subtree → answer.
4. If v itself is a light child of its parent, remove everything.

**Why O(n log n).** A vertex x is re-added only when it is in a light subtree of some ancestor. Going up from x, each time we pass a light edge the subtree size at least doubles, so this happens ≤ log₂ n times. Each vertex is therefore added (and removed) O(log n) times.

**Euler order helper.** "Add all of c's subtree" is a loop over `ver[tin[c] .. tout[c])` — no extra recursion.

It's called "DSU on tree" because of the same idea as union by size in DSU: always pour the smaller collection into the bigger one.

## Practice problems

- [CF 600E — Lomsat gelral](https://codeforces.com/problemset/problem/600/E) — sum of dominating colours in each subtree.
- [CF 570D — Tree Requests](https://codeforces.com/problemset/problem/570/D) — palindrome check of letters at a depth inside a subtree.
- [CF 208E — Blood Cousins](https://codeforces.com/problemset/problem/208/E) — count vertices at a given depth in a subtree.
