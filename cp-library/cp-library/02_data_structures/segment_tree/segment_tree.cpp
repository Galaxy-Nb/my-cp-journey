// Segment tree over a monoid (associative op + identity element).
// Point update, range query, and binary search on the tree. Iterative (fast, no recursion).
//
//   SegTree seg(n, 0LL, [](long long a, long long b) { return a + b; });          // range sum
//   SegTree seg(a, INT_MAX, [](int a, int b) { return std::min(a, b); });         // range min
//
//   seg.set(i, v); seg.get(i); seg.query(l, r) over [l, r); seg.all();
//   seg.max_right(l, pred): largest r with pred(query(l, r)) == true   (pred monotone, pred(e) true)
//   seg.min_left(r, pred):  smallest l with pred(query(l, r)) == true

template <class T, class Op>
struct SegTree {
    int n = 0, size = 1, log = 0;
    T e;
    Op op;
    std::vector<T> tree;

    SegTree(int n_, T identity, Op op_) : SegTree(std::vector<T>(n_, identity), identity, op_) {}
    SegTree(const std::vector<T>& a, T identity, Op op_) : n((int)a.size()), e(identity), op(op_) {
        while (size < n) size <<= 1, log++;
        tree.assign(2 * size, e);
        for (int i = 0; i < n; i++) tree[size + i] = a[i];
        for (int i = size - 1; i >= 1; i--) pull(i);
    }

    void set(int p, const T& v) {
        assert(0 <= p && p < n);
        p += size;
        tree[p] = v;
        for (p >>= 1; p >= 1; p >>= 1) pull(p);
    }
    const T& get(int p) const { return tree[p + size]; }

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        T left = e, right = e;  // keep order: op is not assumed commutative
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = op(left, tree[l++]);
            if (r & 1) right = op(tree[--r], right);
        }
        return op(left, right);
    }
    T all() const { return tree[1]; }

    template <class Pred>
    int max_right(int l, Pred pred) const {
        assert(0 <= l && l <= n && pred(e));
        if (l == n) return n;
        l += size;
        T acc = e;
        do {
            while (l % 2 == 0) l >>= 1;
            if (!pred(op(acc, tree[l]))) {
                while (l < size) {
                    l = 2 * l;
                    if (pred(op(acc, tree[l]))) acc = op(acc, tree[l++]);
                }
                return l - size;
            }
            acc = op(acc, tree[l++]);
        } while ((l & -l) != l);
        return n;
    }

    template <class Pred>
    int min_left(int r, Pred pred) const {
        assert(0 <= r && r <= n && pred(e));
        if (r == 0) return 0;
        r += size;
        T acc = e;
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!pred(op(tree[r], acc))) {
                while (r < size) {
                    r = 2 * r + 1;
                    if (pred(op(tree[r], acc))) acc = op(tree[r--], acc);
                }
                return r + 1 - size;
            }
            acc = op(tree[r], acc);
        } while ((r & -r) != r);
        return 0;
    }

private:
    void pull(int i) { tree[i] = op(tree[2 * i], tree[2 * i + 1]); }
};
