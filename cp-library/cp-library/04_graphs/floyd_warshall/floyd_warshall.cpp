// Floyd-Warshall: all-pairs shortest paths in O(V^3). Negative edges OK.
// d is an n x n matrix: d[i][i] = 0, d[i][j] = edge weight or INF if no edge.
// After the call d[i][j] = shortest distance; d[i][i] < 0 means i lies on a negative cycle.
//
//   auto d = make_dist_matrix<long long>(n);  d[u][v] = min(d[u][v], w);  floyd_warshall(d);
template <class W>
std::vector<std::vector<W>> make_dist_matrix(int n) {
    const W INF = std::numeric_limits<W>::max() / 2;  // /2 so INF + INF does not overflow
    std::vector<std::vector<W>> d(n, std::vector<W>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = W(0);
    return d;
}

template <class W>
void floyd_warshall(std::vector<std::vector<W>>& d) {
    const W INF = std::numeric_limits<W>::max() / 2;
    int n = (int)d.size();
    for (int k = 0; k < n; k++)          // allow vertex k as an intermediate stop
        for (int i = 0; i < n; i++) {
            if (d[i][k] >= INF) continue;
            for (int j = 0; j < n; j++)
                if (d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        }
}
