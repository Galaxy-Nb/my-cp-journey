// Bridges, articulation points and 2-edge-connected components of an UNDIRECTED graph.
// Works with multi-edges and disconnected graphs. Iterative DFS, O(V + E).
//
//   LowLink g(n);  int id = g.add_edge(u, v);  ...  g.build();
//   g.bridges          -> ids of bridge edges (removing one disconnects the graph)
//   g.articulation     -> articulation vertices (removing one disconnects the graph)
//   g.two_edge_comp[v] -> id of v's 2-edge-connected component (components connected by bridges)
struct LowLink {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;  // (to, edge id)
    std::vector<std::pair<int, int>> edges;
    std::vector<int> tin, low, bridges, articulation, two_edge_comp;
    std::vector<bool> is_bridge;
    int two_edge_count = 0;

    explicit LowLink(int n_) : n(n_), adj(n_) {}

    int add_edge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
        return id;
    }

    void build() {
        tin.assign(n, -1);
        low.assign(n, 0);
        is_bridge.assign(edges.size(), false);
        std::vector<int> parent_edge(n, -1), idx(n, 0), children(n, 0), stack;
        std::vector<bool> is_art(n, false);
        int timer = 0;
        for (int s = 0; s < n; s++) {
            if (tin[s] != -1) continue;
            tin[s] = low[s] = timer++;
            stack = {s};
            while (!stack.empty()) {
                int v = stack.back();
                if (idx[v] < (int)adj[v].size()) {
                    auto [to, id] = adj[v][idx[v]++];
                    if (id == parent_edge[v]) continue;  // skip only the SAME edge (multi-edges count)
                    if (tin[to] == -1) {
                        parent_edge[to] = id;
                        tin[to] = low[to] = timer++;
                        children[v]++;
                        stack.push_back(to);
                    } else {
                        low[v] = std::min(low[v], tin[to]);
                    }
                    continue;
                }
                stack.pop_back();
                if (stack.empty()) {
                    if (children[v] > 1) is_art[v] = true;  // DFS root rule
                    continue;
                }
                int p = stack.back();
                low[p] = std::min(low[p], low[v]);
                if (low[v] > tin[p]) is_bridge[parent_edge[v]] = true;
                if (low[v] >= tin[p] && parent_edge[p] != -1) is_art[p] = true;
            }
        }
        bridges.clear();
        articulation.clear();
        for (int i = 0; i < (int)edges.size(); i++) if (is_bridge[i]) bridges.push_back(i);
        for (int v = 0; v < n; v++) if (is_art[v]) articulation.push_back(v);
        // 2-edge-connected components: flood fill without crossing bridges
        two_edge_comp.assign(n, -1);
        two_edge_count = 0;
        for (int s = 0; s < n; s++) {
            if (two_edge_comp[s] != -1) continue;
            two_edge_comp[s] = two_edge_count;
            stack = {s};
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                for (auto [to, id] : adj[v])
                    if (!is_bridge[id] && two_edge_comp[to] == -1) two_edge_comp[to] = two_edge_count, stack.push_back(to);
            }
            two_edge_count++;
        }
    }
};
