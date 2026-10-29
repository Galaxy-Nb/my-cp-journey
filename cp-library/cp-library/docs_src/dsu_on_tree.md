---
title: DSU on tree (small-to-large, "sack")
level: Candidate Master
summary: Answer a question about every subtree's multiset of values in O(n log n) add/remove steps.
---
## Part 1 — Using it (black box)

**When to use.** For **every** vertex v you need something about the values in v's subtree — the most frequent colour, the number of distinct colours, how many vertices at depth d — and the information is easy to maintain with `add(vertex)` / `remove(vertex)` but hard to merge.

```cpp
vector<int> cnt(MAXC, 0), ans(n);
int distinct = 0;
dsu_on_tree(adj, root,
    [&](int x) { if (cnt[col[x]]++ == 0) distinct++; },   // add x
    [&](int x) { if (--cnt[col[x]] == 0) distinct--; },   // remove x
    [&](int v) { ans[v] = distinct; });                   // structure == subtree of v
```

| | Time |
|---|---|
| total add/remove calls | O(n log n) |

> **Gotchas.** Your structure must be **global** (one copy, reused). Recursion depth equals tree height — fine on Codeforces (large stack), but locally use `ulimit -s unlimited` for 10⁶ chains.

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
