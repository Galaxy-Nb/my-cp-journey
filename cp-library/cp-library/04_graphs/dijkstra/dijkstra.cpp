// Dijkstra's shortest paths for NON-NEGATIVE edge weights. O((V + E) log V).
// Graph: std::vector<std::vector<std::pair<int, W>>> adj  where adj[v] = {(to, weight), ...}
//
//   auto [dist, parent] = dijkstra(adj, source);   // dist[v] == INF if unreachable
//   dijkstra_multi(adj, {s1, s2, ...})             // nearest-source distances

template <class W>
std::pair<std::vector<W>, std::vector<int>> dijkstra_multi(const std::vector<std::vector<std::pair<int, W>>>& adj,
                                                            const std::vector<int>& sources) {
    const W INF = std::numeric_limits<W>::max();
    int n = (int)adj.size();
    std::vector<W> dist(n, INF);
    std::vector<int> parent(n, -1);
    using Item = std::pair<W, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    for (int s : sources) dist[s] = W(0), pq.push({W(0), s});
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (d != dist[v]) continue;  // stale entry (lazy deletion)
        for (const auto& [to, w] : adj[v]) {
            W nd = d + w;
            if (nd < dist[to]) {
                dist[to] = nd;
                parent[to] = v;
                pq.push({nd, to});
            }
        }
    }
    return {dist, parent};
}

template <class W>
std::pair<std::vector<W>, std::vector<int>> dijkstra(const std::vector<std::vector<std::pair<int, W>>>& adj, int source) {
    return dijkstra_multi(adj, std::vector<int>{source});
}

// O(V^2) version for DENSE graphs given as an adjacency matrix (mat[u][v] = INF if no edge).
template <class W>
std::vector<W> dijkstra_dense(const std::vector<std::vector<W>>& mat, int source) {
    const W INF = std::numeric_limits<W>::max();
    int n = (int)mat.size();
    std::vector<W> dist(n, INF);
    std::vector<bool> done(n, false);
    dist[source] = W(0);
    for (int it = 0; it < n; it++) {
        int v = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && (v == -1 || dist[i] < dist[v])) v = i;
        if (dist[v] == INF) break;
        done[v] = true;
        for (int to = 0; to < n; to++)
            if (mat[v][to] != INF && dist[v] + mat[v][to] < dist[to]) dist[to] = dist[v] + mat[v][to];
    }
    return dist;
}
