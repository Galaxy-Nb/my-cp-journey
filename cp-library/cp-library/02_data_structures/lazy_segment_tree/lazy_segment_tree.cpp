// Lazy segment tree: range update + range query in O(log n).
//
// You describe the problem with:
//   S                 : the value stored for a segment (e.g. {sum, length})
//   F                 : a pending update (e.g. "add 5")
//   op(S a, S b)      : combine two adjacent segments              (associative)
//   e                 : identity of op                              (op(e, x) == x)
//   mapping(F f, S x) : apply update f to a whole segment value x
//   compose(F f, F g) : the single update equal to "first g, then f"
//   id                : the "do nothing" update                     (mapping(id, x) == x)
//
//   LazySegTree seg(a, e, op, id, mapping, compose);
//   seg.apply(l, r, f); seg.query(l, r); seg.set(p, x); seg.get(p); seg.all();
//   seg.max_right(l, pred), seg.min_left(r, pred)  -- same meaning as in SegTree

template <class S, class F, class Op, class Mapping, class Compose>
struct LazySegTree {
    int n = 0, size = 1, log = 0;
    S e;
    Op op;
    F id;
    Mapping mapping;
    Compose compose;
    std::vector<S> tree;
    std::vector<F> lazy;

    LazySegTree(int n_, S e_, Op op_, F id_, Mapping mp, Compose cp)
        : LazySegTree(std::vector<S>(n_, e_), e_, op_, id_, mp, cp) {}
    LazySegTree(const std::vector<S>& a, S e_, Op op_, F id_, Mapping mp, Compose cp)
        : n((int)a.size()), e(e_), op(op_), id(id_), mapping(mp), compose(cp) {
        while (size < n) size <<= 1, log++;
        tree.assign(2 * size, e);
        lazy.assign(size, id);
        for (int i = 0; i < n; i++) tree[size + i] = a[i];
        for (int i = size - 1; i >= 1; i--) pull(i);
    }

    void set(int p, const S& x) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        tree[p] = x;
        for (int i = 1; i <= log; i++) pull(p >> i);
    }
    S get(int p) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        return tree[p];
    }

    S query(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return e;
        l += size, r += size;
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        S left = e, right = e;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = op(left, tree[l++]);
            if (r & 1) right = op(tree[--r], right);
        }
        return op(left, right);
    }
    S all() const { return tree[1]; }

    void apply(int p, const F& f) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        tree[p] = mapping(f, tree[p]);
        for (int i = 1; i <= log; i++) pull(p >> i);
    }
    void apply(int l, int r, const F& f) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        l += size, r += size;
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        {
            int l2 = l, r2 = r;
            for (; l < r; l >>= 1, r >>= 1) {
                if (l & 1) apply_node(l++, f);
                if (r & 1) apply_node(--r, f);
            }
            l = l2, r = r2;
        }
        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) pull(l >> i);
            if (((r >> i) << i) != r) pull((r - 1) >> i);
        }
    }

    template <class Pred>
    int max_right(int l, Pred pred) {
        assert(0 <= l && l <= n && pred(e));
        if (l == n) return n;
        l += size;
        for (int i = log; i >= 1; i--) push(l >> i);
        S acc = e;
        do {
            while (l % 2 == 0) l >>= 1;
            if (!pred(op(acc, tree[l]))) {
                while (l < size) {
                    push(l);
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
    int min_left(int r, Pred pred) {
        assert(0 <= r && r <= n && pred(e));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--) push((r - 1) >> i);
        S acc = e;
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!pred(op(tree[r], acc))) {
                while (r < size) {
                    push(r);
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
    void pull(int k) { tree[k] = op(tree[2 * k], tree[2 * k + 1]); }
    void apply_node(int k, const F& f) {
        tree[k] = mapping(f, tree[k]);
        if (k < size) lazy[k] = compose(f, lazy[k]);
    }
    void push(int k) {
        apply_node(2 * k, lazy[k]);
        apply_node(2 * k + 1, lazy[k]);
        lazy[k] = id;
    }
};
