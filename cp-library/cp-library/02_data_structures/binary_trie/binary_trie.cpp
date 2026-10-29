// Binary trie over the bits of integers: a multiset of numbers that answers XOR questions.
//
//   BinaryTrie<int, 30> bt;   // values in [0, 2^30)
//   bt.insert(x); bt.erase(x); bt.count(x);
//   bt.max_xor(x)  -> max over stored y of (x ^ y)     (set must be non-empty)
//   bt.min_xor(x)  -> min over stored y of (x ^ y)
//   bt.kth(k)      -> k-th smallest stored value (0-indexed)
//   bt.count_xor_less(x, limit) -> how many stored y have (x ^ y) < limit

template <class T = int, int BITS = 30>
struct BinaryTrie {
    struct Node {
        std::array<int, 2> next{-1, -1};
        int cnt = 0;
    };
    std::vector<Node> nodes;

    BinaryTrie() { nodes.emplace_back(); }

    void insert(T x, int times = 1) {
        int v = 0;
        nodes[v].cnt += times;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (nodes[v].next[bit] == -1) {
                nodes[v].next[bit] = (int)nodes.size();
                nodes.emplace_back();
            }
            v = nodes[v].next[bit];
            nodes[v].cnt += times;
        }
    }
    int count(T x) const {
        int v = 0;
        for (int b = BITS - 1; b >= 0 && v != -1; b--) v = nodes[v].next[(x >> b) & 1];
        return v == -1 ? 0 : nodes[v].cnt;
    }
    bool erase(T x) {
        if (count(x) == 0) return false;
        insert(x, -1);
        return true;
    }
    int size() const { return nodes[0].cnt; }

    T max_xor(T x) const { return extreme_xor(x, true); }
    T min_xor(T x) const { return extreme_xor(x, false); }

    T kth(int k) const {
        assert(0 <= k && k < size());
        int v = 0;
        T res = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int zero = nodes[v].next[0];
            int zc = alive(zero) ? nodes[zero].cnt : 0;
            if (k < zc) v = zero;
            else k -= zc, v = nodes[v].next[1], res |= T(1) << b;
        }
        return res;
    }

    int count_xor_less(T x, T limit) const {
        if (limit >> BITS) return size();  // every xor fits in BITS bits, so all are < limit
        int v = 0, res = 0;
        for (int b = BITS - 1; b >= 0 && v != -1; b--) {
            int xb = (x >> b) & 1, lb = (limit >> b) & 1;
            if (lb == 1) {
                int same = nodes[v].next[xb];  // y with this bit = xb gives xor bit 0 < 1
                if (alive(same)) res += nodes[same].cnt;
                v = nodes[v].next[xb ^ 1];
            } else {
                v = nodes[v].next[xb];
            }
        }
        return res;
    }

private:
    bool alive(int v) const { return v != -1 && nodes[v].cnt > 0; }
    T extreme_xor(T x, bool want_max) const {
        assert(size() > 0);
        int v = 0;
        T res = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            int prefer = want_max ? bit ^ 1 : bit;
            if (alive(nodes[v].next[prefer])) {
                v = nodes[v].next[prefer];
                if (prefer != bit) res |= T(1) << b;
            } else {
                v = nodes[v].next[prefer ^ 1];
                if ((prefer ^ 1) != bit) res |= T(1) << b;
            }
        }
        return res;
    }
};
