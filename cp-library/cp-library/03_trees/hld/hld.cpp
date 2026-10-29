// Heavy-Light Decomposition: any root-to-leaf path crosses O(log n) "heavy chains", and each
// chain is a contiguous range of positions. So a path u-v becomes O(log n) ranges, which you
// feed to a SegTree / LazySegTree / Fenwick built over positions.
//
//   HLD hld(adj, root);
//   hld.pos[v]                                -> index of v in the base array
//   hld.path(u, v, edge_values, f)            -> calls f(l, r) for O(log n) half-open ranges
//   hld.subtree(v)                            -> {pos[v], pos[v] + size[v]}
//   hld.lca(u, v), hld.dist(u, v)
//
// Vertex values: put value of v at base[pos[v]], use edge_values = false.
// Edge values:   put weight of edge (parent[v], v) at base[pos[v]], use edge_values = true.
// The op used inside f should be commutative (sum, min, max, xor, ...).

struct HLD {
    int n;
    std::vector<int> parent, depth, heavy, head, pos, size;

    HLD(const std::vector<std::vector<int>>& adj, int root = 0)
        : n((int)adj.size()), parent(n, -1), depth(n, 0), heavy(n, -1), head(n), pos(n), size(n, 1) {
        std::vector<int> order = {root};
        order.reserve(n);
        for (size_t i = 0; i < order.size(); i++) {  // BFS order
            int v = order[i];
            for (int to : adj[v])
                if (to != parent[v]) parent[to] = v, depth[to] = depth[v] + 1, order.push_back(to);
        }
        for (int i = n - 1; i > 0; i--) {  // subtree sizes + heavy child, bottom-up
            int v = order[i], p = parent[v];
            size[p] += size[v];
            if (heavy[p] == -1 || size[v] > size[heavy[p]]) heavy[p] = v;
        }
        int cur = 0;
        std::vector<int> stack = {root};
        while (!stack.empty()) {  // walk each heavy chain, assigning consecutive positions
            int h = stack.back();
            stack.pop_back();
            for (int v = h; v != -1; v = heavy[v]) {
                head[v] = h;
                pos[v] = cur++;
                for (int to : adj[v])
                    if (to != parent[v] && to != heavy[v]) stack.push_back(to);
            }
        }
    }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) std::swap(u, v);
            u = parent[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }
    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    template <class F>
    void path(int u, int v, bool edge_values, F f) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) std::swap(u, v);
            f(pos[head[u]], pos[u] + 1);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) std::swap(u, v);
        // u is the LCA; for edge values the LCA's own slot (edge to its parent) is excluded
        if (pos[u] + edge_values < pos[v] + 1) f(pos[u] + edge_values, pos[v] + 1);
    }

    std::pair<int, int> subtree(int v) const { return {pos[v], pos[v] + size[v]}; }
};
