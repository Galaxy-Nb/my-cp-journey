// Minimum-cost maximum flow (successive shortest paths + Johnson potentials + Dijkstra).
// Negative edge costs are allowed as long as there is no negative cycle.
//
//   MinCostFlow<long long, long long> mcf(n);
//   int id = mcf.add_edge(u, v, cap, cost);
//   auto [flow, cost] = mcf.flow(s, t);           // max flow, and the min cost among max flows
//   auto [flow, cost] = mcf.flow(s, t, k);        // send at most k units
//   mcf.flow_on(id)
template <class Cap, class Cost>
struct MinCostFlow {
    struct Edge {
        int to;
        Cap cap;
        Cost cost;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<std::vector<int>> g;
    std::vector<Cap> original;

    explicit MinCostFlow(int n_) : n(n_), g(n_) {}

    int add_edge(int u, int v, Cap cap, Cost cost) {
        int id = (int)edges.size();
        edges.push_back({v, cap, cost});
        g[u].push_back(id);
        edges.push_back({u, Cap(0), -cost});
        g[v].push_back(id + 1);
        original.push_back(cap);
        return id / 2;
    }
    Cap flow_on(int id) const { return original[id] - edges[2 * id].cap; }

    std::pair<Cap, Cost> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        const Cost INF = std::numeric_limits<Cost>::max();
        std::vector<Cost> pot(n, Cost(0)), dist(n);
        std::vector<int> prev_edge(n);
        // Bellman-Ford once so that potentials make all residual costs non-negative.
        {
            std::vector<Cost> d(n, INF);
            d[s] = Cost(0);
            for (int it = 0; it < n; it++) {
                bool changed = false;
                for (int v = 0; v < n; v++) {
                    if (d[v] == INF) continue;
                    for (int id : g[v])
                        if (edges[id].cap > Cap(0) && d[v] + edges[id].cost < d[edges[id].to])
                            d[edges[id].to] = d[v] + edges[id].cost, changed = true;
                }
                if (!changed) break;
            }
            for (int v = 0; v < n; v++) pot[v] = d[v] == INF ? Cost(0) : d[v];
        }
        Cap total_flow = Cap(0);
        Cost total_cost = Cost(0);
        while (total_flow < limit) {
            std::fill(dist.begin(), dist.end(), INF);
            using Item = std::pair<Cost, int>;
            std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
            dist[s] = Cost(0);
            pq.push({Cost(0), s});
            while (!pq.empty()) {
                auto [d, v] = pq.top();
                pq.pop();
                if (d != dist[v]) continue;
                for (int id : g[v]) {
                    const Edge& e = edges[id];
                    if (e.cap <= Cap(0)) continue;
                    Cost nd = d + e.cost + pot[v] - pot[e.to];  // reduced cost >= 0
                    if (nd < dist[e.to]) dist[e.to] = nd, prev_edge[e.to] = id, pq.push({nd, e.to});
                }
            }
            if (dist[t] == INF) break;
            for (int v = 0; v < n; v++)
                if (dist[v] != INF) pot[v] += dist[v];
            Cap push = limit - total_flow;
            for (int v = t; v != s; v = edges[prev_edge[v] ^ 1].to) push = std::min(push, edges[prev_edge[v]].cap);
            for (int v = t; v != s; v = edges[prev_edge[v] ^ 1].to) {
                edges[prev_edge[v]].cap -= push;
                edges[prev_edge[v] ^ 1].cap += push;
            }
            total_flow += push;
            total_cost += Cost(push) * (pot[t] - pot[s]);
        }
        return {total_flow, total_cost};
    }
};
