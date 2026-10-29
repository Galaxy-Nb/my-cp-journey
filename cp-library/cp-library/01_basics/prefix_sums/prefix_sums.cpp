// Prefix sums (1D, 2D) and difference arrays (1D, 2D).
// All ranges are 0-indexed and half-open: [l, r).

template <class T>
struct PrefixSum {
    std::vector<T> pre;  // pre[i] = a[0] + ... + a[i-1]
    PrefixSum() = default;
    template <class U>
    explicit PrefixSum(const std::vector<U>& a) : pre(a.size() + 1, T(0)) {
        for (size_t i = 0; i < a.size(); i++) pre[i + 1] = pre[i] + T(a[i]);
    }
    T sum(int l, int r) const { return l >= r ? T(0) : pre[r] - pre[l]; }
};

template <class T>
struct PrefixSum2D {
    int n = 0, m = 0;
    std::vector<std::vector<T>> pre;  // pre[i][j] = sum of a[0..i) x [0..j)
    PrefixSum2D() = default;
    template <class U>
    explicit PrefixSum2D(const std::vector<std::vector<U>>& a)
        : n((int)a.size()), m(a.empty() ? 0 : (int)a[0].size()), pre(n + 1, std::vector<T>(m + 1, T(0))) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                pre[i + 1][j + 1] = pre[i][j + 1] + pre[i + 1][j] - pre[i][j] + T(a[i][j]);
    }
    // Sum over rows [r1, r2) and columns [c1, c2).
    T sum(int r1, int c1, int r2, int c2) const {
        if (r1 >= r2 || c1 >= c2) return T(0);
        return pre[r2][c2] - pre[r1][c2] - pre[r2][c1] + pre[r1][c1];
    }
};

// Many "add v to a[l..r)" updates, then read the final array once.
template <class T>
struct DifferenceArray {
    std::vector<T> diff;
    explicit DifferenceArray(int n) : diff(n + 1, T(0)) {}
    void add(int l, int r, T v) {
        if (l >= r) return;
        diff[l] += v;
        diff[r] -= v;
    }
    std::vector<T> build() const {
        std::vector<T> a(diff.size() - 1);
        T run = T(0);
        for (size_t i = 0; i + 1 < diff.size(); i++) run += diff[i], a[i] = run;
        return a;
    }
};

template <class T>
struct DifferenceArray2D {
    int n, m;
    std::vector<std::vector<T>> diff;
    DifferenceArray2D(int n_, int m_) : n(n_), m(m_), diff(n_ + 1, std::vector<T>(m_ + 1, T(0))) {}
    // Add v to every cell in rows [r1, r2) and columns [c1, c2).
    void add(int r1, int c1, int r2, int c2, T v) {
        if (r1 >= r2 || c1 >= c2) return;
        diff[r1][c1] += v;
        diff[r1][c2] -= v;
        diff[r2][c1] -= v;
        diff[r2][c2] += v;
    }
    std::vector<std::vector<T>> build() const {
        std::vector<std::vector<T>> a(n, std::vector<T>(m, T(0)));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                T v = diff[i][j];
                if (i) v += a[i - 1][j];
                if (j) v += a[i][j - 1];
                if (i && j) v -= a[i - 1][j - 1];
                a[i][j] = v;
            }
        return a;
    }
};
