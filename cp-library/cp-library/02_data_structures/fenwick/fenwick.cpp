// Fenwick tree (Binary Indexed Tree). 0-indexed interface, half-open ranges [l, r).
//   Fenwick<T>          : point add, prefix / range sum, k-th search
//   RangeFenwick<T>     : range add, range sum
//   Fenwick2D<T>        : point add, rectangle sum

template <class T>
struct Fenwick {
    int n;
    std::vector<T> tree;  // 1-indexed internally

    explicit Fenwick(int n_ = 0) : n(n_), tree(n_ + 1, T(0)) {}
    template <class U>
    explicit Fenwick(const std::vector<U>& a) : n((int)a.size()), tree(a.size() + 1, T(0)) {
        for (int i = 1; i <= n; i++) {  // O(n) build
            tree[i] += T(a[i - 1]);
            int j = i + (i & -i);
            if (j <= n) tree[j] += tree[i];
        }
    }

    void add(int i, T v) {
        for (i++; i <= n; i += i & -i) tree[i] += v;
    }
    // Sum of a[0..r).
    T prefix(int r) const {
        T s = T(0);
        for (; r > 0; r -= r & -r) s += tree[r];
        return s;
    }
    // Sum of a[l..r).
    T sum(int l, int r) const { return l >= r ? T(0) : prefix(r) - prefix(l); }

    // Smallest r such that prefix(r + 1) >= k  (i.e. index of the element where the running sum
    // first reaches k). Requires all values >= 0. Returns n if the total sum < k.
    int lower_bound(T k) const {
        if (k <= T(0)) return 0;
        int pos = 0, step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step > 0; step /= 2) {
            if (pos + step <= n && tree[pos + step] < k) {
                pos += step;
                k -= tree[pos];
            }
        }
        return pos;
    }
};

template <class T>
struct RangeFenwick {
    Fenwick<T> b1, b2;  // prefix(r) = b1.prefix(r) * r + b2.prefix(r)
    explicit RangeFenwick(int n = 0) : b1(n), b2(n) {}

    // Add v to a[l..r).
    void add(int l, int r, T v) {
        if (l >= r) return;
        b1.add(l, v);
        b2.add(l, -v * T(l));
        if (r < b1.n) {
            b1.add(r, -v);
            b2.add(r, v * T(r));
        }
    }
    T prefix(int r) const { return b1.prefix(r) * T(r) + b2.prefix(r); }
    T sum(int l, int r) const { return l >= r ? T(0) : prefix(r) - prefix(l); }
};

template <class T>
struct Fenwick2D {
    int n, m;
    std::vector<std::vector<T>> tree;
    Fenwick2D(int n_, int m_) : n(n_), m(m_), tree(n_ + 1, std::vector<T>(m_ + 1, T(0))) {}

    void add(int x, int y, T v) {
        for (int i = x + 1; i <= n; i += i & -i)
            for (int j = y + 1; j <= m; j += j & -j) tree[i][j] += v;
    }
    // Sum over [0, x) x [0, y).
    T prefix(int x, int y) const {
        T s = T(0);
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += tree[i][j];
        return s;
    }
    // Sum over rows [x1, x2) and columns [y1, y2).
    T sum(int x1, int y1, int x2, int y2) const {
        if (x1 >= x2 || y1 >= y2) return T(0);
        return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);
    }
};
