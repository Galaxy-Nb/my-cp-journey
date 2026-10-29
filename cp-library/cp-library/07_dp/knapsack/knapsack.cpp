// Knapsack family. W = capacity, items (weight, value).
//   knapsack_01(items, W)          each item at most once           O(n W)  -> best value for capacity W
//   knapsack_unbounded(items, W)   each item any number of times    O(n W)
//   knapsack_bounded(items, cnt, W) item i at most cnt[i] times     O(W * sum log cnt)  (binary splitting)
//   subset_sum<MAXW>(weights)      which sums are reachable (bitset, O(n * MAXW / 64))
//   count_subsets(weights, W)      number of subsets per sum (template T for ModInt)
template <class V>
V knapsack_01(const std::vector<std::pair<int, V>>& items, int W) {
    std::vector<V> dp(W + 1, V(0));  // dp[c] = best value with total weight <= c
    for (auto [w, v] : items)
        for (int c = W; c >= w; c--)  // backwards: each item used once
            dp[c] = std::max(dp[c], dp[c - w] + v);
    return dp[W];
}

template <class V>
V knapsack_unbounded(const std::vector<std::pair<int, V>>& items, int W) {
    std::vector<V> dp(W + 1, V(0));
    for (auto [w, v] : items)
        for (int c = w; c <= W; c++)  // forwards: the same item may be reused
            dp[c] = std::max(dp[c], dp[c - w] + v);
    return dp[W];
}

template <class V>
V knapsack_bounded(const std::vector<std::pair<int, V>>& items, const std::vector<int>& cnt, int W) {
    std::vector<std::pair<int, V>> split;  // k copies -> bundles of 1, 2, 4, ..., remainder
    for (size_t i = 0; i < items.size(); i++) {
        int k = cnt[i];
        for (int p = 1; k > 0; p <<= 1) {
            int take = std::min(p, k);
            split.push_back({items[i].first * take, items[i].second * V(take)});
            k -= take;
        }
    }
    return knapsack_01(split, W);
}

template <size_t MAXW>
std::bitset<MAXW> subset_sum(const std::vector<int>& weights) {
    std::bitset<MAXW> can;
    can[0] = 1;
    for (int w : weights) can |= can << w;
    return can;
}

template <class T>
std::vector<T> count_subsets(const std::vector<int>& weights, int W) {
    std::vector<T> ways(W + 1, T(0));
    ways[0] = T(1);
    for (int w : weights)
        for (int c = W; c >= w; c--) ways[c] = ways[c] + ways[c - w];
    return ways;
}
