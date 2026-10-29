// Centroid decomposition. Builds the "centroid tree" (depth O(log n)) and, for every vertex,
// its distances to all of its centroid ancestors.
//
//   CentroidDecomposition cd(adj);
//   cd.root                  -> root of the centroid tree
//   cd.cpar[v]               -> parent of v in the centroid tree (-1 for the root)
//   cd.level[v]              -> depth of v in the centroid tree (root = 0)
//   cd.anc[v][i], cd.dist[v][i] -> i-th centroid ancestor of v (i = 0 is the top) and dist to it;
//                               anc[v].back() == v with dist 0
//
// Divide & conquer usage: cd.decompose(process) calls process(c, blocked) for every centroid c,
// top-down. `blocked[x]` is true for c and for all vertices already used as centroids, so a DFS
// from c's neighbours that skips blocked vertices explores exactly c's current component.

struct CentroidDecomposition {
    int n, root = -1;
    std::vector<std::vector<int>> adj;  // own copy (safe even if the caller's graph is a temporary)
    std::vector<int> cpar, level;
    std::vector<std::vector<int>> anc, dist;

    explicit CentroidDecomposition(const std::vector<std::vector<int>>& adj_)
        : n((int)adj_.size()), adj(adj_), cpar(n, -1), level(n, 0), anc(n), dist(n) {
        decompose([&](int c, const std::vector<bool>& blocked) {
            // record distance from c to every vertex of its component
            std::vector<int> q = {c}, d = {0}, par = {-1};
            for (size_t i = 0; i < q.size(); i++) {
                int v = q[i];
                anc[v].push_back(c);
                dist[v].push_back(d[i]);
                for (int to : adj[v])
                    if (to != par[i] && !blocked[to]) q.push_back(to), d.push_back(d[i] + 1), par.push_back(v);
            }
        });
    }

    template <class F>
    void decompose(F process) {
        std::vector<bool> blocked(n, false);
        std::vector<int> sz(n, 0), par(n, -1);
        struct Task { int start, parent_centroid, lvl; };
        std::vector<Task> tasks = {{0, -1, 0}};
        for (size_t ti = 0; ti < tasks.size(); ti++) {  // BFS over centroid tree levels
            Task task = tasks[ti];
            int c = find_centroid(task.start, blocked, sz, par);
            cpar[c] = task.parent_centroid;
            level[c] = task.lvl;
            if (task.parent_centroid == -1) root = c;
            blocked[c] = true;
            process(c, blocked);
            for (int to : adj[c])
                if (!blocked[to]) tasks.push_back({to, c, task.lvl + 1});
        }
    }

private:
    int find_centroid(int start, const std::vector<bool>& blocked, std::vector<int>& sz, std::vector<int>& par) const {
        std::vector<int> order = {start};
        par[start] = -1;
        for (size_t i = 0; i < order.size(); i++) {
            int v = order[i];
            for (int to : adj[v])
                if (to != par[v] && !blocked[to]) par[to] = v, order.push_back(to);
        }
        int total = (int)order.size();
        for (int i = total - 1; i >= 0; i--) {
            int v = order[i];
            sz[v] = 1;
            for (int to : adj[v])
                if (to != par[v] && !blocked[to]) sz[v] += sz[to];
        }
        for (int v : order) {
            int biggest = total - sz[v];
            for (int to : adj[v])
                if (to != par[v] && !blocked[to] && sz[to] > biggest) biggest = sz[to];
            if (2 * biggest <= total) return v;
        }
        return start;
    }
};
