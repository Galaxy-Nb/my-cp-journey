// DP speed-ups.
//
// 1) Divide & Conquer optimization                         O(k n log n)
//    dp[i][j] = min over p < j of dp[i-1][p] + cost(p, j)   when opt(i, j) <= opt(i, j+1)
//    (holds when cost satisfies the quadrangle inequality, e.g. cost = (sum of a segment)^2 )
//    divide_conquer_dp(n, k, cost) -> minimal cost of splitting [0, n) into exactly k non-empty segments,
//    cost(l, r) = cost of segment [l, r).
//
// 2) Knuth optimization                                      O(n^2)
//    dp[l][r] = min over l < m < r of dp[l][m] + dp[m][r] + w(l, r) when opt(l, r-1) <= opt(l, r) <= opt(l+1, r)
//    knuth_dp(n, w) -> dp[0][n]  (e.g. optimal merging of adjacent piles, w = sum of the range)
//
// 3) Monotone Convex Hull Trick                              O(n) amortized
//    MonotoneCHT: add lines with DECREASING slopes, query min at INCREASING x.
//    (For arbitrary order use LiChao from 02_data_structures/li_chao_tree.)
//
// 4) Aliens trick / WQS binary search ("exactly k items" -> penalty lambda)
//    aliens(k, lo, hi, solve): solve(lambda) must return {min over solutions of (cost - lambda * count),
//    count used by that optimum (take the LARGEST count among ties)}. Requires answer(k) convex in k
//    (minimisation). Search range [lo, hi] for lambda, e.g. [-1e12, 1e12]  (integer costs).
template <class T, class Cost>
T divide_conquer_dp(int n, int k, Cost cost) {
    const T INF = std::numeric_limits<T>::max() / 4;
    std::vector<T> prev(n + 1, INF), cur(n + 1, INF);
    prev[0] = T(0);
    for (int layer = 1; layer <= k; layer++) {
        std::fill(cur.begin(), cur.end(), INF);
        auto rec = [&](auto&& self, int lo, int hi, int opt_lo, int opt_hi) -> void {
            if (lo > hi) return;
            int mid = (lo + hi) / 2, best_p = opt_lo;
            T best = INF;
            for (int p = opt_lo; p <= std::min(mid - 1, opt_hi); p++) {
                if (prev[p] >= INF) continue;
                T val = prev[p] + cost(p, mid);
                if (val < best) best = val, best_p = p;
            }
            cur[mid] = best;
            self(self, lo, mid - 1, opt_lo, best_p);
            self(self, mid + 1, hi, best_p, opt_hi);
        };
        rec(rec, 1, n, 0, n - 1);
        std::swap(prev, cur);
    }
    return prev[n];
}

template <class T, class Weight>
T knuth_dp(int n, Weight w) {
    const T INF = std::numeric_limits<T>::max() / 4;
    std::vector<std::vector<T>> dp(n + 1, std::vector<T>(n + 1, INF));
    std::vector<std::vector<int>> opt(n + 1, std::vector<int>(n + 1, 0));
    for (int i = 0; i < n; i++) dp[i][i + 1] = T(0), opt[i][i + 1] = i + 1;
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len <= n; l++) {
            int r = l + len;
            for (int m = std::max(l + 1, opt[l][r - 1]); m <= std::min(r - 1, opt[l + 1][r]); m++) {
                T val = dp[l][m] + dp[m][r] + w(l, r);
                if (val < dp[l][r]) dp[l][r] = val, opt[l][r] = m;
            }
        }
    return n == 0 ? T(0) : dp[0][n];
}

template <class T>
struct MonotoneCHT {
    struct Line { T k, m; };
    std::deque<Line> hull;

    static bool bad(const Line& a, const Line& b, const Line& c) {  // is b useless between a and c?
        return (__int128)(c.m - a.m) * (a.k - b.k) <= (__int128)(b.m - a.m) * (a.k - c.k);
    }
    // slopes must be added in non-increasing order (for minimum queries)
    void add(T k, T m) {
        Line l{k, m};
        if (!hull.empty() && hull.back().k == k) {
            if (hull.back().m <= m) return;
            hull.pop_back();
        }
        while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull.back(), l)) hull.pop_back();
        hull.push_back(l);
    }
    // x must be non-decreasing across calls
    T query(T x) {
        while (hull.size() >= 2 && hull[0].k * x + hull[0].m >= hull[1].k * x + hull[1].m) hull.pop_front();
        return hull[0].k * x + hull[0].m;
    }
};

template <class Solve>
long long aliens(int k, long long lo, long long hi, Solve solve) {
    // smallest lambda whose optimal solution (largest count among ties) uses at least k items
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (solve(mid).second >= k) hi = mid;
        else lo = mid + 1;
    }
    return solve(lo).first + lo * k;  // undo the penalty for exactly k items
}
