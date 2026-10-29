// Li Chao tree: maintain a set of lines y = k*x + m and answer "min (or max) y at point x".
// Integer x in [lo, hi]. Nodes are created lazily, so the range can be huge (e.g. [-1e9, 1e9]).
//
//   LiChao<long long> lc(-1e9, 1e9);         // minimum
//   LiChao<long long, true> lc(0, 1e6);      // maximum
//   lc.add_line(k, m);                       // O(log range)
//   lc.add_segment(k, m, l, r);              // line only valid for x in [l, r], O(log^2 range)
//   lc.query(x);                             // O(log range); returns +-INF if no line covers x

template <class T, bool MAXIMUM = false>
struct LiChao {
    struct Line {
        T k, m;
        T eval(T x) const { return k * x + m; }
    };
    struct Node {
        Line line;
        int left = -1, right = -1;
        bool has = false;
    };
    static constexpr T INF = std::numeric_limits<T>::max() / 2;
    T lo, hi;
    std::vector<Node> nodes;

    LiChao(T lo_, T hi_) : lo(lo_), hi(hi_) { nodes.emplace_back(); }

    void add_line(T k, T m) {
        if (MAXIMUM) k = -k, m = -m;
        insert(0, lo, hi, Line{k, m});
    }
    void add_segment(T k, T m, T l, T r) {
        if (l > r) return;
        if (MAXIMUM) k = -k, m = -m;
        insert_segment(0, lo, hi, l, r, Line{k, m});
    }
    T query(T x) const {
        T res = INF;
        int node = 0;
        T l = lo, r = hi;
        while (node != -1) {
            if (nodes[node].has) res = std::min(res, nodes[node].line.eval(x));
            T mid = l + (r - l) / 2;
            if (x <= mid) node = nodes[node].left, r = mid;
            else node = nodes[node].right, l = mid + 1;
        }
        return MAXIMUM ? -res : res;
    }

private:
    int child(int node, bool right_side) {
        int c = right_side ? nodes[node].right : nodes[node].left;
        if (c == -1) {
            c = (int)nodes.size();
            nodes.emplace_back();
            if (right_side) nodes[node].right = c;
            else nodes[node].left = c;
        }
        return c;
    }
    void insert(int node, T l, T r, Line line) {
        while (true) {
            if (!nodes[node].has) {
                nodes[node].line = line, nodes[node].has = true;
                return;
            }
            T mid = l + (r - l) / 2;
            Line& cur = nodes[node].line;
            bool better_left = line.eval(l) < cur.eval(l);
            bool better_mid = line.eval(mid) < cur.eval(mid);
            if (better_mid) std::swap(cur, line);  // node keeps the line that wins at mid
            if (l == r) return;
            if (better_left != better_mid) node = child(node, false), r = mid;
            else node = child(node, true), l = mid + 1;
        }
    }
    void insert_segment(int node, T l, T r, T ql, T qr, const Line& line) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            insert(node, l, r, line);
            return;
        }
        T mid = l + (r - l) / 2;
        if (ql <= mid) insert_segment(child(node, false), l, mid, ql, qr, line);
        if (qr > mid) insert_segment(child(node, true), mid + 1, r, ql, qr, line);
    }
};
