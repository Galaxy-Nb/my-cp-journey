// Sparse table: O(n log n) build, O(1) query for IDEMPOTENT operations
// (op(x, x) == x): min, max, gcd, bitwise and / or.  Static array only (no updates).
//
//   SparseTable st(a, [](int x, int y) { return std::min(x, y); });
//   st.query(l, r)  -> op over a[l..r), requires l < r

template <class T, class Op>
struct SparseTable {
    std::vector<std::vector<T>> table;  // table[k][i] = op over a[i .. i + 2^k)
    std::vector<int> lg;
    Op op;

    SparseTable() = default;
    SparseTable(const std::vector<T>& a, Op op_) : op(op_) {
        int n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        table.assign(lg[n] + 1, std::vector<T>(n));
        if (n) table[0] = a;
        for (int k = 1; k < (int)table.size(); k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                table[k][i] = op(table[k - 1][i], table[k - 1][i + (1 << (k - 1))]);
    }

    T query(int l, int r) const {
        assert(0 <= l && l < r && r <= (int)table[0].size());
        int k = lg[r - l];
        return op(table[k][l], table[k][r - (1 << k)]);  // two overlapping blocks cover [l, r)
    }
};
