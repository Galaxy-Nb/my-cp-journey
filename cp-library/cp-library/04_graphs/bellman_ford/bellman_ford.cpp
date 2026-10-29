// Bellman-Ford: shortest paths with NEGATIVE weights allowed; detects negative cycles. O(V * E).
// Edges given as a list (from, to, weight).
//
//   auto res = bellman_ford(n, edges, source);
//   res.dist[v]          -> distance (INF if unreachable)
//   res.neg_inf[v]       -> true if v can be made arbitrarily small (reachable from a negative cycle)
//   res.cycle            -> vertices of one negative cycle reachable from source ({} if none)
template <class W>
struct BellmanFordResult {
    std::vector<W> dist;
    std::vector<bool> neg_inf;
    std::vector<int> cycle;
};

template <class W>
BellmanFordResult<W> bellman_ford(int n, const std::vector<std::tuple<int, int, W>>& edges, int source) {
    const W INF = std::numeric_limits<W>::max();
    BellmanFordResult<W> res;
    res.dist.assign(n, INF);
    res.neg_inf.assign(n, false);
    std::vector<int> parent(n, -1);
    res.dist[source] = W(0);
    int last_relaxed = -1;
    for (int it = 0; it < n; it++) {  // n-1 rounds are enough; a change in round n means a negative cycle
        last_relaxed = -1;
        for (const auto& [u, v, w] : edges) {
            if (res.dist[u] == INF) continue;
            if (res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                parent[v] = u;
                last_relaxed = v;
            }
        }
        if (last_relaxed == -1) break;
    }
    if (last_relaxed != -1) {
        int x = last_relaxed;
        for (int i = 0; i < n; i++) x = parent[x];  // walk back n steps to land inside the cycle
        for (int v = x;; v = parent[v]) {
            res.cycle.push_back(v);
            if (v == x && res.cycle.size() > 1) break;
        }
        res.cycle.pop_back();
        std::reverse(res.cycle.begin(), res.cycle.end());
        // mark every vertex reachable from a vertex still relaxable
        for (int it = 0; it < n; it++)
            for (const auto& [u, v, w] : edges) {
                if (res.dist[u] == INF) continue;
                if (res.neg_inf[u] || res.dist[u] + w < res.dist[v]) res.neg_inf[v] = true, res.dist[v] = res.dist[u] + w;
            }
    }
    return res;
}
