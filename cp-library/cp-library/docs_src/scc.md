---
title: Strongly Connected Components
level: Expert
summary: Group vertices that can all reach each other; the groups form a DAG (condensation). Tarjan, iterative, O(V + E).
---
## Part 1 — Using it (black box)

**In one line:** groups the vertices of a directed graph into "strongly connected components" — sets where everyone can reach everyone — and gives the DAG between those groups.

### When to use it

In a directed graph with cycles, vertices on a common cycle behave like one big vertex: from any of them you can reach all the others. Collapsing each such group (SCC) to a single node always produces a **DAG** (the *condensation*), and DAGs are easy: topological order, DP, sources and sinks.

- "minimum number of edges to add so everything is reachable from vertex 1" → count source components of the condensation;
- "choose one vertex per group with minimum cost / count the ways" → per-SCC minimum;
- "maximum sum collected along a walk where vertices can be revisited" → condense, then DP on the DAG with each SCC's total;
- 2-SAT is built on SCCs.

**Signals in the statement:** directed graph with cycles, "mutually reachable", "can travel from u to v and back", "minimum checkposts", "collect coins, revisiting allowed".

**Use something else when:** the graph is undirected → connected components (BFS/DSU) or bridges for 2-edge-connectivity; the graph is already a DAG → topological sort.

### Interface

| Call / field | Meaning | Time |
|---|---|---|
| `SCC scc(adj)` | compute components (iterative Tarjan) | O(V + E) |
| `scc.count` | number of components | O(1) |
| `scc.comp[v]` | component id of v, **in topological order**: for any edge u → v between different components, `comp[u] < comp[v]` | O(1) |
| `scc.groups()` | `vector<vector<int>>`: vertices of each component, indexed by id | O(V) |
| `scc.condensation(adj)` | DAG on component ids, duplicate edges removed | O(V + E log E) |

### How to use it, step by step

1. Build the directed graph.
2. `SCC scc(adj);`
3. Aggregate per component (sum, min, count) with a loop over vertices using `comp[v]`.
4. Build `scc.condensation(adj)` and run DP in id order (ids are already topologically sorted, so `for (c = 0; c < count; c++)` processes predecessors first).

### Worked example

*Problem:* each junction has a cost for building a police checkpost. A checkpost at i protects j if i can reach j and j can reach i. Protect all junctions with minimum total cost; print the cost and the number of components, and how many "source" components (with no incoming edge from another component) there are.

```example
// paste: scc
int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> cost(n);
    for (auto& c : cost) cin >> c;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    SCC scc(adj);
    vector<long long> cheapest(scc.count, LLONG_MAX);
    for (int v = 0; v < n; v++) cheapest[scc.comp[v]] = min(cheapest[scc.comp[v]], cost[v]);
    cout << accumulate(cheapest.begin(), cheapest.end(), 0LL) << ' ' << scc.count << '\n';
    auto dag = scc.condensation(adj);
    vector<int> indeg(scc.count, 0);
    for (int c = 0; c < scc.count; c++) for (int d : dag[c]) indeg[d]++;
    cout << count(indeg.begin(), indeg.end(), 0) << '\n';
}
```

```input
5 6
4 7 2 9 1
1 2
2 3
3 1
3 4
4 5
5 4
```

```output
3 2
1
```

(Components {1, 2, 3} with cheapest cost 2 and {4, 5} with cheapest cost 1.)

### Gotchas

- Component ids are **topological** here (many other implementations give the reverse) — this matters for 2-SAT and DAG DP.
- Self-loops don't change components; a single vertex with no cycle is its own component.
- The implementation is iterative, so 10⁶-vertex chains don't overflow the stack.

## Part 2 — How it works inside

**SCC.** u and v are in the same strongly connected component if u reaches v and v reaches u. Compressing each SCC to a single node always gives a DAG (if two components could reach each other, they'd be one component).

**Tarjan's idea.** Run a DFS, giving each vertex its discovery time `tin`. `low[v]` = smallest `tin` reachable from v's DFS subtree using at most one edge to a vertex **still on the stack**. Vertices are pushed on a stack when discovered.

- If `low[v] == tin[v]`, nothing in v's subtree can climb above v: v is the "root" of a component. Pop the stack down to v — those vertices are the component.
- Otherwise v belongs to a component whose root is higher; leave it on the stack.

Vertices already assigned to a finished component are off the stack and ignored, because that component can't reach back.

**Order.** Tarjan finishes a component only after all components reachable from it, so components come out in **reverse** topological order. The code renumbers `id → count − 1 − id` so ids are in topological order, which is what 2-SAT uses.

**Iterative DFS.** An explicit call stack plus per-vertex edge index replaces recursion; when a vertex finishes, its parent's `low` is updated with the child's `low`.

## Practice problems

- [CF 427C — Checkposts](https://codeforces.com/problemset/problem/427/C) — min cost per SCC, count ways.
- [CF 999E — Reachability from the Capital](https://codeforces.com/problemset/problem/999/E) — count source components of the condensation.
- [CF 1239D — Catowice City](https://codeforces.com/problemset/problem/1239/D) — use a sink SCC.
