// Euler tour / tree flattening: give every vertex an index tin[v] so that the subtree of v
// is the contiguous range [tin[v], tout[v]) of the array `order`.
// Combine with Fenwick / SegTree / LazySegTree for subtree updates & queries.
//
//   EulerTour et(adj, root);
//   et.tin[v], et.tout[v], et.order[i] (vertex at position i), et.parent[v], et.depth[v]
//   et.is_ancestor(u, v)  -> is u an ancestor of v (or u == v)?

struct EulerTour {
    int n;
    std::vector<int> tin, tout, order, parent, depth;

    EulerTour(const std::vector<std::vector<int>>& adj, int root = 0)
        : n((int)adj.size()), tin(n, -1), tout(n, -1), parent(n, -1), depth(n, 0) {
        order.reserve(n);
        std::vector<int> stack = {root}, edge_idx(n, 0);
        parent[root] = -1;
        tin[root] = 0;
        order.push_back(root);
        while (!stack.empty()) {  // iterative DFS: no stack overflow on deep trees
            int v = stack.back();
            if (edge_idx[v] < (int)adj[v].size()) {
                int to = adj[v][edge_idx[v]++];
                if (to == parent[v]) continue;
                parent[to] = v;
                depth[to] = depth[v] + 1;
                tin[to] = (int)order.size();
                order.push_back(to);
                stack.push_back(to);
            } else {
                tout[v] = (int)order.size();
                stack.pop_back();
            }
        }
    }

    bool is_ancestor(int u, int v) const { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
    int subtree_size(int v) const { return tout[v] - tin[v]; }
};
