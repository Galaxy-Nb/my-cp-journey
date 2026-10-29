// Eulerian path / circuit (Hierholzer's algorithm, iterative). O(V + E).
// A path that uses every EDGE exactly once.
//
//   EulerPath ep(n, directed);
//   ep.add_edge(u, v);
//   auto [ok, verts, edge_ids] = ep.find();        // any start
//   auto [ok, verts, edge_ids] = ep.find(start);   // must start at `start`
//   ok == false if no Euler path exists (or the edges are not all connected).
//   For a CIRCUIT, check verts.front() == verts.back().
struct EulerPath {
    int n, m = 0;
    bool directed;
    std::vector<std::vector<std::pair<int, int>>> adj;  // (to, edge id)
    std::vector<int> indeg, outdeg;

    EulerPath(int n_, bool directed_) : n(n_), directed(directed_), adj(n_), indeg(n_, 0), outdeg(n_, 0) {}

    void add_edge(int u, int v) {
        adj[u].push_back({v, m});
        if (!directed) adj[v].push_back({u, m});
        outdeg[u]++, indeg[v]++;
        m++;
    }

    std::tuple<bool, std::vector<int>, std::vector<int>> find(int start = -1) {
        if (start == -1) start = choose_start();
        if (start == -1) return {false, {}, {}};
        std::vector<bool> used(m, false);
        std::vector<int> ptr(n, 0), verts, eids;
        std::vector<std::pair<int, int>> stack = {{start, -1}};  // (vertex, edge used to arrive)
        while (!stack.empty()) {
            auto [v, e] = stack.back();
            int& i = ptr[v];
            while (i < (int)adj[v].size() && used[adj[v][i].second]) i++;
            if (i == (int)adj[v].size()) {
                verts.push_back(v);
                if (e != -1) eids.push_back(e);
                stack.pop_back();
            } else {
                auto [to, id] = adj[v][i];
                used[id] = true;
                stack.push_back({to, id});
            }
        }
        if ((int)eids.size() != m) return {false, {}, {}};  // graph not connected
        std::reverse(verts.begin(), verts.end());
        std::reverse(eids.begin(), eids.end());
        return {true, verts, eids};
    }

private:
    int choose_start() const {
        int start = -1, odd = 0, plus = 0, minus = 0;
        for (int v = 0; v < n; v++) if (outdeg[v] + indeg[v] > 0 && start == -1) start = v;
        if (start == -1) return 0;  // no edges: trivial path
        for (int v = 0; v < n; v++) {
            if (directed) {
                int d = outdeg[v] - indeg[v];
                if (d == 1) plus++, start = v;
                else if (d == -1) minus++;
                else if (d != 0) return -1;
            } else if ((outdeg[v] + indeg[v]) % 2) {
                if (odd++ == 0) start = v;
            }
        }
        if (directed && !((plus == 0 && minus == 0) || (plus == 1 && minus == 1))) return -1;
        if (!directed && odd != 0 && odd != 2) return -1;
        return start;
    }
};
