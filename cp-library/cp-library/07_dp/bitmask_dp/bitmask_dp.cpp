// Bitmask DP over subsets of n <= ~20 items.
//   tsp_path(cost)        -> min cost of a path visiting all vertices exactly once (any start/end)   O(2^n n^2)
//   tsp_cycle(cost)       -> min cost Hamiltonian CYCLE starting and ending at vertex 0
//   count_hamiltonian_paths(adj_matrix) -> number of Hamiltonian paths (T for ModInt / long long)
//   min_partition_into_groups(n, fits)  -> min number of groups so every group mask satisfies fits(mask) (O(3^n))
// cost[i][j] = INF (large) when there is no edge.
template <class W>
W tsp_path(const std::vector<std::vector<W>>& cost) {
    int n = (int)cost.size();
    const W INF = std::numeric_limits<W>::max() / 2;
    std::vector<std::vector<W>> dp(1 << n, std::vector<W>(n, INF));  // dp[mask][v]: visited mask, standing at v
    for (int v = 0; v < n; v++) dp[1 << v][v] = W(0);
    for (int mask = 1; mask < (1 << n); mask++)
        for (int v = 0; v < n; v++) {
            if (!(mask >> v & 1) || dp[mask][v] >= INF) continue;
            for (int to = 0; to < n; to++)
                if (!(mask >> to & 1) && cost[v][to] < INF)
                    dp[mask | 1 << to][to] = std::min(dp[mask | 1 << to][to], dp[mask][v] + cost[v][to]);
        }
    W best = INF;
    for (int v = 0; v < n; v++) best = std::min(best, dp[(1 << n) - 1][v]);
    return best;
}

template <class W>
W tsp_cycle(const std::vector<std::vector<W>>& cost) {
    int n = (int)cost.size();
    const W INF = std::numeric_limits<W>::max() / 2;
    if (n == 1) return W(0);
    std::vector<std::vector<W>> dp(1 << n, std::vector<W>(n, INF));
    dp[1][0] = W(0);
    for (int mask = 1; mask < (1 << n); mask += 2)  // masks containing vertex 0
        for (int v = 0; v < n; v++) {
            if (!(mask >> v & 1) || dp[mask][v] >= INF) continue;
            for (int to = 0; to < n; to++)
                if (!(mask >> to & 1) && cost[v][to] < INF)
                    dp[mask | 1 << to][to] = std::min(dp[mask | 1 << to][to], dp[mask][v] + cost[v][to]);
        }
    W best = INF;
    for (int v = 1; v < n; v++)
        if (dp[(1 << n) - 1][v] < INF && cost[v][0] < INF) best = std::min(best, dp[(1 << n) - 1][v] + cost[v][0]);
    return best;
}

template <class T>
T count_hamiltonian_paths(const std::vector<std::vector<int>>& adj_matrix) {
    int n = (int)adj_matrix.size();
    std::vector<std::vector<T>> dp(1 << n, std::vector<T>(n, T(0)));
    for (int v = 0; v < n; v++) dp[1 << v][v] = T(1);
    for (int mask = 1; mask < (1 << n); mask++)
        for (int v = 0; v < n; v++) {
            if (!(mask >> v & 1) || dp[mask][v] == T(0)) continue;
            for (int to = 0; to < n; to++)
                if (!(mask >> to & 1) && adj_matrix[v][to]) dp[mask | 1 << to][to] = dp[mask | 1 << to][to] + dp[mask][v];
        }
    T total = T(0);
    for (int v = 0; v < n; v++) total = total + dp[(1 << n) - 1][v];
    return total;
}

template <class Fits>
int min_partition_into_groups(int n, Fits fits) {
    const int INF = 1e9;
    std::vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int sub = mask; sub; sub = (sub - 1) & mask)  // enumerate submasks: O(3^n) overall
            if (dp[mask ^ sub] + 1 < dp[mask] && fits(sub)) dp[mask] = dp[mask ^ sub] + 1;
    return dp[(1 << n) - 1];
}
