---
title: Strongly Connected Components
level: Expert
summary: Group vertices that can all reach each other; the groups form a DAG (condensation). Tarjan, iterative, O(V + E).
---
## Part 1 — Using it (black box)

**When to use.** Directed graphs with cycles where "mutually reachable" vertices behave as one: collapse them, then solve the problem on the resulting DAG (DP, counting sources/sinks). Also the core of 2-SAT.

```cpp
SCC scc(adj);
scc.count;                  // number of components
scc.comp[v];                // component id, in TOPOLOGICAL order: edge u->v between comps has comp[u] < comp[v]
scc.groups();               // vertices of each component
auto dag = scc.condensation(adj);   // DAG over component ids, duplicate edges removed
```

| | Time |
|---|---|
| build | O(V + E), no recursion |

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
