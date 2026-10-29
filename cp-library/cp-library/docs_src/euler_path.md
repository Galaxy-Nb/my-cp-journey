---
title: Eulerian path & circuit (Hierholzer)
level: Expert
summary: A walk using every edge exactly once — existence test and construction in O(V + E).
---
## Part 1 — Using it (black box)

**In one line:** finds a walk that uses **every edge exactly once** (an Euler path / circuit), or tells you that none exists — in O(V + E).

### When to use it

Don't confuse it with Hamiltonian paths (every *vertex* once — NP-hard). Euler paths are about edges and are easy:

- "draw the figure without lifting the pen" / "walk every street exactly once";
- **reconstruct a string from its pieces**: all substrings of length 3 are given; make vertices = 2-letter prefixes/suffixes and edges = pieces — an Euler path spells the string;
- de Bruijn sequences (every k-digit combination appears once);
- orient edges so that in-degree and out-degree differ by at most 1 at every vertex (walk an Euler circuit and orient along it).

**Signals in the statement:** "each road/piece/domino used exactly once", "restore the string from all its substrings of length k", "orient every edge so that…".

**Existence rules** (all edges must be in one connected piece):

| | Euler circuit (start = end) | Euler path |
|---|---|---|
| undirected | every vertex has even degree | exactly 0 or 2 vertices of odd degree (start at one of them) |
| directed | in-degree = out-degree for every vertex | one vertex with out = in + 1 (start), one with in = out + 1 (end), all others equal |

### Interface

| Call | Meaning | Time |
|---|---|---|
| `EulerPath ep(n, directed)` | empty graph; `directed = true/false` | O(n) |
| `ep.add_edge(u, v)` | add an edge (ids 0, 1, 2, … in order); self-loops and parallel edges are fine | O(1) |
| `auto [ok, verts, eids] = ep.find()` | picks a valid start automatically. `ok` = path exists; `verts` = vertex sequence (m + 1 vertices); `eids` = edge ids in walking order | O(V + E) |
| `ep.find(start)` | force the walk to begin at `start` (`ok` is false if impossible from there) | O(V + E) |

A circuit was found iff `ok && verts.front() == verts.back()`.

### How to use it, step by step

1. Build the graph (decide vertices and edges carefully for string problems — often vertices are (k−1)-length strings).
2. Call `find()`.
3. If `ok`, output `verts` (or translate them back to characters).

### Worked example

*Problem:* restore a string of length n + 2 from its n substrings of length 3 (given in any order), or print `NO`. Vertices are 2-letter strings; piece "abc" is an edge "ab" → "bc".

```example
// paste: euler_path
int main() {
    int n;
    cin >> n;
    map<string, int> id;
    vector<string> name;
    auto get = [&](const string& s) {
        auto it = id.find(s);
        if (it != id.end()) return it->second;
        id[s] = (int)name.size();
        name.push_back(s);
        return (int)name.size() - 1;
    };
    vector<pair<int, int>> pieces;
    for (int i = 0; i < n; i++) {
        string p;
        cin >> p;
        pieces.push_back({get(p.substr(0, 2)), get(p.substr(1, 2))});
    }
    EulerPath ep((int)name.size(), true);
    for (auto [u, v] : pieces) ep.add_edge(u, v);
    auto [ok, verts, eids] = ep.find();
    if (!ok) { cout << "NO\n"; return 0; }
    string s = name[verts[0]];
    for (size_t i = 1; i < verts.size(); i++) s += name[verts[i]][1];
    cout << "YES\n" << s << '\n';
}
```

```input
5
aca
aba
aba
cab
bac
```

```output
YES
abacaba
```

### Gotchas

- Isolated vertices (with no edges) are ignored by the connectivity check — only edges must be connected.
- For undirected graphs each edge is used once in either direction; for directed graphs only along its direction.
- The result is reversed-and-rebuilt internally; `eids[i]` is the edge between `verts[i]` and `verts[i+1]`.

## Part 2 — How it works inside

**Hierholzer's algorithm.** Walk from the start along unused edges, marking them, until you get stuck. In a graph satisfying the rules you can only get stuck at the end vertex. Some edges may be left unused — but they form loops attached to vertices you passed. Backtrack along your walk; at any vertex with unused edges, walk a loop from there and *splice* it into the path.

**Stack formulation (the code).** Keep a stack of vertices. Look at the top vertex: if it still has an unused edge, take it and push the other end. If not, pop it and append it to the answer. The answer comes out **reversed**, so reverse at the end. Each edge is used once and each vertex's adjacency pointer only moves forward → linear time.

**Connectivity check.** If the produced path has fewer than m edges, some edges were in another component → no Euler path.

## Practice problems

- [CF 508D — Tanya and Password](https://codeforces.com/problemset/problem/508/D) — edges = 3-letter pieces, vertices = 2-letter prefixes.
- [CF 723E — One-Way Reform](https://codeforces.com/problemset/problem/723/E) — pair odd vertices with a dummy, orient along an Euler circuit.
- [CF 1361C — Johnny and Megan's Necklace](https://codeforces.com/problemset/problem/1361/C) — binary search + Euler circuit.
