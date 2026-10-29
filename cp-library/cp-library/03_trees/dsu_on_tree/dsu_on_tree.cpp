// DSU on tree / "small to large" / Sack technique. Answers "for every vertex v, something about
// the multiset of values in v's subtree" in O(n log n) add/remove calls.
//
//   dsu_on_tree(adj, root, add, remove, query);
//     add(x)    : put vertex x's data into your global structure
//     remove(x) : take it out again
//     query(v)  : called exactly when the structure holds the subtree of v
// Recursion depth = height of the tree (fine on Codeforces, which has a large stack).

template <class Add, class Remove, class Query>
void dsu_on_tree(const std::vector<std::vector<int>>& adj, int root, Add add, Remove remove, Query query) {
    int n = (int)adj.size();
    std::vector<int> sz(n, 1), heavy(n, -1), tin(n), tout(n), ver(n), parent(n, -1);
    {  // iterative preprocessing: parent, size, heavy child, euler order
        std::vector<int> order = {root};
        for (size_t i = 0; i < order.size(); i++)
            for (int to : adj[order[i]])
                if (to != parent[order[i]]) parent[to] = order[i], order.push_back(to);
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            sz[p] += sz[v];
            if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
        }
        int timer = 0;
        std::vector<int> st = {root}, idx(n, 0);
        tin[root] = timer, ver[timer++] = root;
        while (!st.empty()) {
            int v = st.back();
            if (idx[v] < (int)adj[v].size()) {
                int to = adj[v][idx[v]++];
                if (to == parent[v]) continue;
                tin[to] = timer, ver[timer++] = to;
                st.push_back(to);
            } else {
                tout[v] = timer;
                st.pop_back();
            }
        }
    }
    auto dfs = [&](auto&& self, int v, bool keep) -> void {
        for (int to : adj[v])
            if (to != parent[v] && to != heavy[v]) self(self, to, false);
        if (heavy[v] != -1) self(self, heavy[v], true);
        for (int to : adj[v])
            if (to != parent[v] && to != heavy[v])
                for (int t = tin[to]; t < tout[to]; t++) add(ver[t]);
        add(v);
        query(v);
        if (!keep)
            for (int t = tin[v]; t < tout[v]; t++) remove(ver[t]);
    };
    dfs(dfs, root, false);
}
