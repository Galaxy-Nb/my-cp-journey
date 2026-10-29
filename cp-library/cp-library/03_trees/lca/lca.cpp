// Lowest Common Ancestor with binary lifting.
//   LCA lca(adj, root);           O(n log n) build
//   lca.lca(u, v)                 O(log n)
//   lca.dist(u, v)                number of edges on the path
//   lca.kth_ancestor(v, k)        k steps up, -1 if it does not exist
//   lca.kth_on_path(u, v, k)      vertex at distance k from u on the path u -> v (-1 if k > dist)
//   lca.depth[v], lca.parent(v)
// Weighted distance: precompute rootdist[v]; answer rootdist[u] + rootdist[v] - 2 * rootdist[lca].

struct LCA {
    int n, LOG;
    std::vector<std::vector<int>> up;  // up[k][v] = 2^k-th ancestor of v (root's parent = root)
    std::vector<int> depth;

    LCA(const std::vector<std::vector<int>>& adj, int root = 0) : n((int)adj.size()), LOG(1), depth(n, 0) {
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, std::vector<int>(n, root));
        std::vector<int> queue = {root};
        std::vector<bool> seen(n, false);
        seen[root] = true;
        for (size_t i = 0; i < queue.size(); i++) {  // BFS: parents are computed before children
            int v = queue[i];
            for (int to : adj[v]) {
                if (seen[to]) continue;
                seen[to] = true;
                up[0][to] = v;
                depth[to] = depth[v] + 1;
                queue.push_back(to);
            }
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }

    int parent(int v) const { return depth[v] == 0 ? -1 : up[0][v]; }

    int kth_ancestor(int v, int k) const {
        if (k > depth[v]) return -1;
        for (int b = 0; k; b++, k >>= 1)
            if (k & 1) v = up[b][v];
        return v;
    }

    int lca(int a, int b) const {
        if (depth[a] < depth[b]) std::swap(a, b);
        a = kth_ancestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    }

    int dist(int a, int b) const { return depth[a] + depth[b] - 2 * depth[lca(a, b)]; }

    int kth_on_path(int u, int v, int k) const {
        int w = lca(u, v);
        int du = depth[u] - depth[w], dv = depth[v] - depth[w];
        if (k > du + dv) return -1;
        if (k <= du) return kth_ancestor(u, k);
        return kth_ancestor(v, du + dv - k);
    }
};
