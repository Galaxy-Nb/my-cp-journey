// Rerooting DP: compute a tree DP "as if every vertex were the root" in O(n) total.
//
// Describe the DP with:
//   T identity                       : value of "no children"
//   merge(T a, T b) -> T             : combine contributions of two children (associative + commutative)
//   add_root(T children, int v) -> T : value of the subtree rooted at v given merged children
//
//   std::vector<T> ans = rerooting(adj, identity, merge, add_root);
//   ans[v] = add_root(merge of all neighbours' contributions, v) when v is the root.
//
// Example (sum of distances from v to all vertices):
//   T = pair<long long,long long> {size, sum_of_depths}
//   merge = component-wise +;  add_root(c, v) = {c.first + 1, c.second + c.first}

template <class T, class Merge, class AddRoot>
std::vector<T> rerooting(const std::vector<std::vector<int>>& adj, T identity, Merge merge, AddRoot add_root) {
    int n = (int)adj.size();
    if (n == 0) return {};
    std::vector<int> order = {0}, parent(n, -1);
    order.reserve(n);
    for (size_t i = 0; i < order.size(); i++)
        for (int to : adj[order[i]])
            if (to != parent[order[i]]) parent[to] = order[i], order.push_back(to);

    std::vector<T> down(n, identity), up(n, identity), ans(n, identity);
    // down[v] = value of v's subtree (rooted at 0)
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        T acc = identity;
        for (int to : adj[v])
            if (to != parent[v]) acc = merge(acc, down[to]);
        down[v] = add_root(acc, v);
    }
    // up[v] = value of the "everything except v's subtree" tree, hanging from parent[v], seen from v
    std::vector<T> pre, suf;
    for (int v : order) {
        std::vector<int> nb;
        for (int to : adj[v])
            if (to != parent[v]) nb.push_back(to);
        int k = (int)nb.size();
        pre.assign(k + 1, identity);
        suf.assign(k + 1, identity);
        for (int i = 0; i < k; i++) pre[i + 1] = merge(pre[i], down[nb[i]]);
        for (int i = k - 1; i >= 0; i--) suf[i] = merge(down[nb[i]], suf[i + 1]);
        T from_parent = parent[v] == -1 ? identity : up[v];
        ans[v] = add_root(merge(pre[k], from_parent), v);
        for (int i = 0; i < k; i++) up[nb[i]] = add_root(merge(merge(pre[i], suf[i + 1]), from_parent), v);
    }
    return ans;
}
