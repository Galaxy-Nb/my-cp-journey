// Strongly Connected Components (Tarjan, iterative). O(V + E).
//   SCC scc(adj);
//   scc.count           -> number of components
//   scc.comp[v]         -> component id; ids are in TOPOLOGICAL order
//                          (an edge u->v between components always has comp[u] < comp[v])
//   scc.groups()        -> vertices of every component
//   scc.condensation()  -> DAG of components (deduplicated edges)
struct SCC {
    int n, count = 0;
    std::vector<int> comp;

    explicit SCC(const std::vector<std::vector<int>>& adj) : n((int)adj.size()), comp(n, -1) {
        std::vector<int> low(n), tin(n, -1), stack, call, edge_idx(n, 0);
        std::vector<bool> on_stack(n, false);
        int timer = 0;
        for (int s = 0; s < n; s++) {
            if (tin[s] != -1) continue;
            call.push_back(s);
            while (!call.empty()) {
                int v = call.back();
                if (edge_idx[v] == 0 && tin[v] == -1) {
                    tin[v] = low[v] = timer++;
                    stack.push_back(v);
                    on_stack[v] = true;
                }
                if (edge_idx[v] < (int)adj[v].size()) {
                    int to = adj[v][edge_idx[v]++];
                    if (tin[to] == -1) call.push_back(to);
                    else if (on_stack[to]) low[v] = std::min(low[v], tin[to]);
                    continue;
                }
                call.pop_back();
                if (!call.empty()) low[call.back()] = std::min(low[call.back()], low[v]);
                if (low[v] == tin[v]) {  // v is the root of a component
                    while (true) {
                        int x = stack.back();
                        stack.pop_back();
                        on_stack[x] = false;
                        comp[x] = count;
                        if (x == v) break;
                    }
                    count++;
                }
            }
        }
        for (int& c : comp) c = count - 1 - c;  // Tarjan finds components in reverse topological order
    }

    std::vector<std::vector<int>> groups() const {
        std::vector<std::vector<int>> g(count);
        for (int v = 0; v < n; v++) g[comp[v]].push_back(v);
        return g;
    }

    std::vector<std::vector<int>> condensation(const std::vector<std::vector<int>>& adj) const {
        std::vector<std::vector<int>> dag(count);
        for (int v = 0; v < n; v++)
            for (int to : adj[v])
                if (comp[v] != comp[to]) dag[comp[v]].push_back(comp[to]);
        for (auto& lst : dag) {
            std::sort(lst.begin(), lst.end());
            lst.erase(std::unique(lst.begin(), lst.end()), lst.end());
        }
        return dag;
    }
};
