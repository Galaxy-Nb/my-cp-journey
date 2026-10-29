// Dinic's maximum flow. O(V^2 E) in general, O(E sqrt V) on unit-capacity / bipartite graphs.
//
//   Dinic<long long> mf(n);
//   int id = mf.add_edge(u, v, cap);    // directed edge; for undirected add (v, u, cap) too
//   long long f = mf.max_flow(s, t);
//   mf.flow_on(id)                      // flow currently sent through edge id
//   mf.min_cut_side()                   // vertices reachable from s in the residual graph (S side of a min cut)
template <class Cap>
struct Dinic {
    struct Edge {
        int to;
        Cap cap;  // remaining capacity
    };
    int n;
    std::vector<Edge> edges;               // edge i and i^1 are a pair (forward, backward)
    std::vector<std::vector<int>> g;       // g[v] = ids of edges leaving v
    std::vector<int> level, iter;
    std::vector<Cap> original;

    explicit Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}

    int add_edge(int u, int v, Cap cap) {
        int id = (int)edges.size();
        edges.push_back({v, cap});
        g[u].push_back(id);
        edges.push_back({u, Cap(0)});
        g[v].push_back(id + 1);
        original.push_back(cap);
        return id / 2;
    }
    Cap flow_on(int id) const { return original[id] - edges[2 * id].cap; }

    Cap max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        Cap total = Cap(0);
        while (total < limit && bfs(s, t)) {
            std::fill(iter.begin(), iter.end(), 0);
            while (Cap pushed = dfs(s, t, limit - total)) total += pushed;
        }
        return total;
    }

    std::vector<bool> min_cut_side() const {
        std::vector<bool> seen(n, false);
        std::vector<int> q = {last_source};
        seen[last_source] = true;
        for (size_t i = 0; i < q.size(); i++)
            for (int id : g[q[i]])
                if (edges[id].cap > Cap(0) && !seen[edges[id].to]) seen[edges[id].to] = true, q.push_back(edges[id].to);
        return seen;
    }

private:
    int last_source = 0;
    bool bfs(int s, int t) {  // build the level graph
        last_source = s;
        std::fill(level.begin(), level.end(), -1);
        std::vector<int> q = {s};
        level[s] = 0;
        for (size_t i = 0; i < q.size(); i++) {
            int v = q[i];
            for (int id : g[v])
                if (edges[id].cap > Cap(0) && level[edges[id].to] == -1) {
                    level[edges[id].to] = level[v] + 1;
                    q.push_back(edges[id].to);
                }
        }
        return level[t] != -1;
    }
    Cap dfs(int v, int t, Cap f) {  // one augmenting path in the level graph
        if (v == t) return f;
        for (int& i = iter[v]; i < (int)g[v].size(); i++) {
            int id = g[v][i];
            Edge& e = edges[id];
            if (e.cap > Cap(0) && level[e.to] == level[v] + 1) {
                Cap d = dfs(e.to, t, std::min(f, e.cap));
                if (d > Cap(0)) {
                    edges[id].cap -= d;
                    edges[id ^ 1].cap += d;
                    return d;
                }
            }
        }
        return Cap(0);
    }
};
