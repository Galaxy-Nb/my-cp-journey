// Implicit treap ("rope"): a sequence supporting, all in O(log n) expected:
//   insert(pos, x), erase(pos), get(pos), set(pos, x)
//   reverse(l, r), add(l, r, v), sum(l, r), min(l, r)   on [l, r)
//   move a block anywhere via split / merge.
// Nodes live in vectors (index based) -> fast and no memory leaks.

template <class T>
struct ImplicitTreap {
    struct Node {
        T val, sum, mn, add = T(0);
        unsigned priority;
        int left = 0, right = 0, size = 1;
        bool rev = false;
    };
    std::vector<Node> t;  // t[0] is the null node
    int root = 0;
    std::mt19937 rng{(unsigned)std::chrono::steady_clock::now().time_since_epoch().count()};

    ImplicitTreap() {
        t.push_back(Node{T(0), T(0), std::numeric_limits<T>::max(), T(0), 0, 0, 0, 0, false});
    }
    explicit ImplicitTreap(const std::vector<T>& a) : ImplicitTreap() {
        for (const T& x : a) root = merge(root, make(x));
    }

    int size() const { return t[root].size; }

    void insert(int pos, const T& x) {
        auto [a, b] = split(root, pos);
        root = merge(merge(a, make(x)), b);
    }
    void erase(int pos) {
        auto [a, bc] = split(root, pos);
        auto [b, c] = split(bc, 1);
        (void)b;
        root = merge(a, c);
    }
    T get(int pos) {
        auto [a, bc] = split(root, pos);
        auto [b, c] = split(bc, 1);
        T res = t[b].val;
        root = merge(a, merge(b, c));
        return res;
    }
    void set(int pos, const T& x) {
        auto [a, bc] = split(root, pos);
        auto [b, c] = split(bc, 1);
        t[b].val = t[b].sum = t[b].mn = x;
        root = merge(a, merge(b, c));
    }
    void reverse(int l, int r) { on_range(l, r, [&](int v) { t[v].rev ^= 1; }); }
    void add(int l, int r, const T& v) { on_range(l, r, [&](int x) { apply_add(x, v); }); }
    T sum(int l, int r) {
        T res = T(0);
        on_range(l, r, [&](int v) { res = t[v].sum; });
        return res;
    }
    T min(int l, int r) {
        T res = std::numeric_limits<T>::max();
        on_range(l, r, [&](int v) { res = t[v].mn; });
        return res;
    }
    std::vector<T> to_vector() {
        std::vector<T> out;
        out.reserve(size());
        collect(root, out);
        return out;
    }

    // Low-level API (use these to cut / paste blocks).
    // split(v, k): first k elements go left, the rest go right.
    std::pair<int, int> split(int v, int k) {
        if (!v) return {0, 0};
        push(v);
        if (t[t[v].left].size >= k) {
            auto [a, b] = split(t[v].left, k);
            t[v].left = b;
            pull(v);
            return {a, v};
        } else {
            auto [a, b] = split(t[v].right, k - t[t[v].left].size - 1);
            t[v].right = a;
            pull(v);
            return {v, b};
        }
    }
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[a].priority > t[b].priority) {
            push(a);
            t[a].right = merge(t[a].right, b);
            pull(a);
            return a;
        } else {
            push(b);
            t[b].left = merge(a, t[b].left);
            pull(b);
            return b;
        }
    }

private:
    int make(const T& x) {
        t.push_back(Node{x, x, x, T(0), (unsigned)rng(), 0, 0, 1, false});
        return (int)t.size() - 1;
    }
    void apply_add(int v, const T& x) {
        if (!v) return;
        t[v].val += x, t[v].mn += x, t[v].add += x;
        t[v].sum += x * T(t[v].size);
    }
    void push(int v) {
        if (t[v].rev) {
            std::swap(t[v].left, t[v].right);
            if (t[v].left) t[t[v].left].rev ^= 1;
            if (t[v].right) t[t[v].right].rev ^= 1;
            t[v].rev = false;
        }
        if (t[v].add != T(0)) {
            apply_add(t[v].left, t[v].add);
            apply_add(t[v].right, t[v].add);
            t[v].add = T(0);
        }
    }
    void pull(int v) {
        const Node& L = t[t[v].left];
        const Node& R = t[t[v].right];
        t[v].size = 1 + L.size + R.size;
        t[v].sum = t[v].val + L.sum + R.sum;
        t[v].mn = std::min({t[v].val, L.mn, R.mn});
    }
    template <class F>
    void on_range(int l, int r, F f) {
        auto [a, bc] = split(root, l);
        auto [b, c] = split(bc, r - l);
        if (b) f(b);
        root = merge(a, merge(b, c));
    }
    void collect(int v, std::vector<T>& out) {
        if (!v) return;
        push(v);
        collect(t[v].left, out);
        out.push_back(t[v].val);
        collect(t[v].right, out);
    }
};
