// Minimum Spanning Tree.
//   kruskal(n, edges)  edges = {(w, u, v)}  -> {total weight, ids of chosen edges}   O(E log E)
//   prim(adj)          adj[v] = {(to, w)}   -> total weight (graph must be connected) O(E log V)
// If the graph is disconnected, kruskal returns a minimum spanning FOREST (fewer than n-1 edges).
// Requires: DSU  (02_data_structures/dsu/dsu.cpp) for kruskal.
template <class W>
std::pair<W, std::vector<int>> kruskal(int n, const std::vector<std::tuple<W, int, int>>& edges) {
    std::vector<int> ids(edges.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int a, int b) { return std::get<0>(edges[a]) < std::get<0>(edges[b]); });
    DSU dsu(n);
    W total = W(0);
    std::vector<int> chosen;
    for (int id : ids) {
        auto [w, u, v] = edges[id];
        if (dsu.unite(u, v)) total += w, chosen.push_back(id);
    }
    return {total, chosen};
}

template <class W>
W prim(const std::vector<std::vector<std::pair<int, W>>>& adj, int start = 0) {
    int n = (int)adj.size();
    std::vector<bool> in_tree(n, false);
    using Item = std::pair<W, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    pq.push({W(0), start});
    W total = W(0);
    while (!pq.empty()) {
        auto [w, v] = pq.top();
        pq.pop();
        if (in_tree[v]) continue;
        in_tree[v] = true;
        total += w;
        for (auto [to, cost] : adj[v])
            if (!in_tree[to]) pq.push({cost, to});
    }
    return total;
}
