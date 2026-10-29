// Topological sort of a directed graph (Kahn's algorithm). O(V + E).
//   topological_sort(adj)                 -> an order where every edge u->v has u before v; {} if a cycle exists
//   topological_sort(adj, true)           -> the lexicographically smallest such order (O((V+E) log V))
//   longest_path_dag(adj, order)          -> longest path (in edges) ending at each vertex
std::vector<int> topological_sort(const std::vector<std::vector<int>>& adj, bool lexicographically_smallest = false) {
    int n = (int)adj.size();
    std::vector<int> indeg(n, 0), order;
    order.reserve(n);
    for (int v = 0; v < n; v++)
        for (int to : adj[v]) indeg[to]++;
    if (lexicographically_smallest) {
        std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
        for (int v = 0; v < n; v++) if (indeg[v] == 0) pq.push(v);
        while (!pq.empty()) {
            int v = pq.top();
            pq.pop();
            order.push_back(v);
            for (int to : adj[v]) if (--indeg[to] == 0) pq.push(to);
        }
    } else {
        for (int v = 0; v < n; v++) if (indeg[v] == 0) order.push_back(v);
        for (size_t i = 0; i < order.size(); i++)
            for (int to : adj[order[i]]) if (--indeg[to] == 0) order.push_back(to);
    }
    if ((int)order.size() != n) return {};  // some vertices never reached indegree 0 -> cycle
    return order;
}

std::vector<int> longest_path_dag(const std::vector<std::vector<int>>& adj, const std::vector<int>& order) {
    std::vector<int> best(adj.size(), 0);
    for (int v : order)
        for (int to : adj[v]) best[to] = std::max(best[to], best[v] + 1);
    return best;
}
