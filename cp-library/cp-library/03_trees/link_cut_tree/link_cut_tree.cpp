// Link-Cut Tree: a forest that changes over time (add edge / remove edge) with path queries.
// All operations O(log n) amortized. Vertices 0..n-1.
//
//   LinkCutTree lct(n, 0LL, [](long long a, long long b) { return a + b; });
//   lct.set(v, x)              value of vertex v
//   lct.link(u, v)             add edge u-v (returns false if already connected)
//   lct.cut(u, v)              remove edge u-v (returns false if no such edge)
//   lct.connected(u, v)
//   lct.path_query(u, v)       op of values along the path u -> v (in that order)
//   lct.make_root(r); lct.lca(u, v)   LCA with respect to root r

template <class T, class Op>
struct LinkCutTree {
    struct Node {
        int ch[2] = {0, 0}, p = 0;
        bool rev = false;
        T val, agg, ragg;  // agg: top->bottom along the path, ragg: bottom->top
    };
    std::vector<Node> t;  // index 0 = null
    T e;
    Op op;

    LinkCutTree(int n, T identity, Op op_) : t(n + 1), e(identity), op(op_) {
        for (auto& x : t) x.val = x.agg = x.ragg = e;
    }

    void set(int v, const T& x) {
        v++;
        access(v);
        t[v].val = x;
        pull(v);
    }
    T get(int v) const { return t[v + 1].val; }

    void make_root(int v) { v++, access(v), flip(v); }
    int find_root(int v) {
        v++;
        access(v);
        while (t[v].ch[0]) push(v), v = t[v].ch[0];
        splay(v);
        return v - 1;
    }
    bool connected(int u, int v) { return find_root(u) == find_root(v); }

    bool link(int u, int v) {
        if (connected(u, v)) return false;
        make_root(u);
        t[u + 1].p = v + 1;
        return true;
    }
    bool cut(int u, int v) {
        make_root(u);
        int a = u + 1, b = v + 1;
        access(b);
        if (t[b].ch[0] != a || t[a].ch[1] != 0) return false;
        t[b].ch[0] = 0;
        t[a].p = 0;
        pull(b);
        return true;
    }
    T path_query(int u, int v) {
        make_root(u);
        access(v + 1);
        return t[v + 1].agg;
    }
    int lca(int u, int v) {
        access(u + 1);
        return access(v + 1) - 1;
    }

private:
    bool is_root(int x) const {
        int p = t[x].p;
        return p == 0 || (t[p].ch[0] != x && t[p].ch[1] != x);
    }
    void flip(int x) {
        if (!x) return;
        std::swap(t[x].ch[0], t[x].ch[1]);
        std::swap(t[x].agg, t[x].ragg);
        t[x].rev ^= 1;
    }
    void push(int x) {
        if (t[x].rev) {
            flip(t[x].ch[0]);
            flip(t[x].ch[1]);
            t[x].rev = false;
        }
    }
    void pull(int x) {
        int l = t[x].ch[0], r = t[x].ch[1];
        t[x].agg = op(op(l ? t[l].agg : e, t[x].val), r ? t[r].agg : e);
        t[x].ragg = op(op(r ? t[r].ragg : e, t[x].val), l ? t[l].ragg : e);
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p;
        int dx = t[y].ch[1] == x;
        if (!is_root(y)) t[z].ch[t[z].ch[1] == y] = x;
        t[x].p = z;
        t[y].ch[dx] = t[x].ch[dx ^ 1];
        if (t[x].ch[dx ^ 1]) t[t[x].ch[dx ^ 1]].p = y;
        t[x].ch[dx ^ 1] = y;
        t[y].p = x;
        pull(y);
        pull(x);
    }
    void splay(int x) {
        static std::vector<int> stk;
        stk.clear();
        for (int y = x;; y = t[y].p) {
            stk.push_back(y);
            if (is_root(y)) break;
        }
        while (!stk.empty()) push(stk.back()), stk.pop_back();
        while (!is_root(x)) {
            int y = t[x].p, z = t[y].p;
            if (!is_root(y)) rotate(((t[y].ch[1] == x) == (t[z].ch[1] == y)) ? y : x);
            rotate(x);
        }
    }
    int access(int x) {
        int last = 0;
        for (int y = x; y; y = t[y].p) {
            splay(y);
            t[y].ch[1] = last;
            pull(y);
            last = y;
        }
        splay(x);
        return last;
    }
};
