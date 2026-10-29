// Persistent segment tree: every point update creates a NEW version (a new root) in O(log n)
// extra memory, and all old versions stay queryable.
//
//   PersistentSegTree pst(n, 0, [](int a, int b) { return a + b; });
//   int v0 = pst.empty_root();                                   // all values = identity
//   int v1 = pst.update(v0, pos, [](int old) { return old + 1; }); // returns the new root
//   pst.query(v1, l, r);                                          // op over [l, r) in version v1
//
// kth_smallest(): classic "k-th smallest in a[l..r)" using count trees built on compressed values.

template <class T, class Op>
struct PersistentSegTree {
    struct Node {
        T val;
        int left, right;
    };
    int n;
    T e;
    Op op;
    std::vector<Node> nodes;  // node 0 is the shared "all identity" node

    PersistentSegTree(int n_, T identity, Op op_, int reserve_nodes = 0) : n(n_), e(identity), op(op_) {
        nodes.reserve(reserve_nodes);
        nodes.push_back({e, 0, 0});
    }

    int empty_root() const { return 0; }

    // Root of a version containing the array a.
    int build(const std::vector<T>& a) {
        assert((int)a.size() == n);
        return build_rec(a, 0, n);
    }

    // New version where a[pos] = f(a[pos]).
    template <class F>
    int update(int root, int pos, F f) {
        assert(0 <= pos && pos < n);
        return update_rec(root, 0, n, pos, f);
    }
    int set(int root, int pos, const T& v) {
        return update(root, pos, [&](const T&) { return v; });
    }

    T query(int root, int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query_rec(root, 0, n, l, r);
    }
    T get(int root, int pos) const { return query(root, pos, pos + 1); }

    // Requires T to be a count and the trees to be prefix versions:
    // roots[i] = tree after inserting compressed values of a[0..i).
    // Returns the k-th (0-indexed) smallest compressed value among a[l..r).
    int kth_smallest(int root_l, int root_r, int k) const {
        int lo = 0, hi = n, a = root_l, b = root_r;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            T left_count = nodes[nodes[b].left].val - nodes[nodes[a].left].val;
            if (k < left_count) {
                a = nodes[a].left, b = nodes[b].left, hi = mid;
            } else {
                k -= left_count;
                a = nodes[a].right, b = nodes[b].right, lo = mid;
            }
        }
        return lo;
    }

private:
    int new_node(const T& v, int l, int r) {
        nodes.push_back({v, l, r});
        return (int)nodes.size() - 1;
    }
    int build_rec(const std::vector<T>& a, int lo, int hi) {
        if (hi - lo == 1) return new_node(a[lo], 0, 0);
        int mid = (lo + hi) / 2;
        int l = build_rec(a, lo, mid), r = build_rec(a, mid, hi);
        return new_node(op(nodes[l].val, nodes[r].val), l, r);
    }
    template <class F>
    int update_rec(int node, int lo, int hi, int pos, F& f) {
        if (hi - lo == 1) return new_node(f(nodes[node].val), 0, 0);
        int mid = (lo + hi) / 2;
        int l = nodes[node].left, r = nodes[node].right;
        if (pos < mid) l = update_rec(l, lo, mid, pos, f);
        else r = update_rec(r, mid, hi, pos, f);
        return new_node(op(nodes[l].val, nodes[r].val), l, r);
    }
    T query_rec(int node, int lo, int hi, int l, int r) const {
        // Node 0 is a segment where every element is the identity, so its answer is the identity.
        if (r <= lo || hi <= l || node == 0) return e;
        if (l <= lo && hi <= r) return nodes[node].val;
        int mid = (lo + hi) / 2;
        return op(query_rec(nodes[node].left, lo, mid, l, r), query_rec(nodes[node].right, mid, hi, l, r));
    }
};
