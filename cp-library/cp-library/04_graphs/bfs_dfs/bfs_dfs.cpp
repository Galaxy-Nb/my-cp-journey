// Graph traversal basics. Graph = adjacency list: std::vector<std::vector<int>> adj (0-indexed).
//   bfs(adj, sources)             -> dist (-1 = unreachable), shortest paths in unweighted graphs
//   bfs_with_parent(adj, s)       -> {dist, parent} to rebuild a path with restore_path
//   zero_one_bfs(adj01, s)        -> shortest paths when every weight is 0 or 1
//   connected_components(adj)     -> comp[v] in 0..k-1, and k
//   bipartite_coloring(adj)       -> colors 0/1, or empty vector if not bipartite
//   find_cycle(adj, directed)     -> vertices of some cycle, empty if acyclic
//   grid_bfs(grid, sr, sc, wall)  -> distances on a 2D grid with 4-neighbour moves

inline std::vector<int> bfs(const std::vector<std::vector<int>>& adj, const std::vector<int>& sources) {
    std::vector<int> dist(adj.size(), -1), q;
    for (int s : sources) if (dist[s] == -1) dist[s] = 0, q.push_back(s);
    for (size_t i = 0; i < q.size(); i++) {
        int v = q[i];
        for (int to : adj[v])
            if (dist[to] == -1) dist[to] = dist[v] + 1, q.push_back(to);
    }
    return dist;
}

inline std::pair<std::vector<int>, std::vector<int>> bfs_with_parent(const std::vector<std::vector<int>>& adj, int s) {
    std::vector<int> dist(adj.size(), -1), parent(adj.size(), -1), q = {s};
    dist[s] = 0;
    for (size_t i = 0; i < q.size(); i++) {
        int v = q[i];
        for (int to : adj[v])
            if (dist[to] == -1) dist[to] = dist[v] + 1, parent[to] = v, q.push_back(to);
    }
    return {dist, parent};
}

// Path source -> t using a parent array (empty if t unreachable).
inline std::vector<int> restore_path(const std::vector<int>& parent, int s, int t) {
    std::vector<int> path;
    for (int v = t; v != -1; v = parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    if (path.empty() || path[0] != s) return {};
    return path;
}

// adj[v] = list of (to, weight) with weight in {0, 1}.
template <class W = int>
std::vector<W> zero_one_bfs(const std::vector<std::vector<std::pair<int, W>>>& adj, int s) {
    const W INF = std::numeric_limits<W>::max();
    std::vector<W> dist(adj.size(), INF);
    std::deque<int> dq = {s};
    dist[s] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (auto [to, w] : adj[v]) {
            if (dist[v] + w < dist[to]) {
                dist[to] = dist[v] + w;
                if (w == 0) dq.push_front(to);
                else dq.push_back(to);
            }
        }
    }
    return dist;
}

inline std::pair<std::vector<int>, int> connected_components(const std::vector<std::vector<int>>& adj) {
    int n = (int)adj.size(), k = 0;
    std::vector<int> comp(n, -1), stack;
    for (int s = 0; s < n; s++) {
        if (comp[s] != -1) continue;
        comp[s] = k;
        stack = {s};
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int to : adj[v])
                if (comp[to] == -1) comp[to] = k, stack.push_back(to);
        }
        k++;
    }
    return {comp, k};
}

inline std::vector<int> bipartite_coloring(const std::vector<std::vector<int>>& adj) {
    int n = (int)adj.size();
    std::vector<int> color(n, -1), q;
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        color[s] = 0;
        q = {s};
        for (size_t i = 0; i < q.size(); i++) {
            int v = q[i];
            for (int to : adj[v]) {
                if (color[to] == -1) color[to] = color[v] ^ 1, q.push_back(to);
                else if (color[to] == color[v]) return {};
            }
        }
    }
    return color;
}

// Returns the vertices of one cycle in order, or {} if the graph has no cycle.
// Undirected graphs: a single edge u-v is not a cycle; parallel edges are not detected.
inline std::vector<int> find_cycle(const std::vector<std::vector<int>>& adj, bool directed) {
    int n = (int)adj.size();
    std::vector<int> state(n, 0), parent(n, -1), idx(n, 0), stack;  // 0 new, 1 on stack, 2 done
    for (int s = 0; s < n; s++) {
        if (state[s]) continue;
        stack = {s};
        state[s] = 1;
        while (!stack.empty()) {
            int v = stack.back();
            if (idx[v] == (int)adj[v].size()) {
                state[v] = 2;
                stack.pop_back();
                continue;
            }
            int to = adj[v][idx[v]++];
            if (!directed && to == parent[v]) continue;
            if (state[to] == 0) {
                parent[to] = v, state[to] = 1, stack.push_back(to);
            } else if (state[to] == 1) {
                std::vector<int> cyc;
                for (int x = v; x != to; x = parent[x]) cyc.push_back(x);
                cyc.push_back(to);
                std::reverse(cyc.begin(), cyc.end());
                return cyc;
            }
        }
    }
    return {};
}

// Grid BFS: cells with grid[r][c] == wall are blocked. Returns distance grid (-1 unreachable).
inline std::vector<std::vector<int>> grid_bfs(const std::vector<std::string>& grid, int sr, int sc, char wall = '#') {
    int R = (int)grid.size(), C = R ? (int)grid[0].size() : 0;
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    if (grid[sr][sc] == wall) return dist;
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    std::vector<std::pair<int, int>> q = {{sr, sc}};
    dist[sr][sc] = 0;
    for (size_t i = 0; i < q.size(); i++) {
        auto [r, c] = q[i];
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C || grid[nr][nc] == wall || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push_back({nr, nc});
        }
    }
    return dist;
}
