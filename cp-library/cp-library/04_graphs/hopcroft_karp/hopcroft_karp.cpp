// Hopcroft-Karp maximum bipartite matching. O(E sqrt V).
// Left side vertices 0..L-1, right side 0..R-1.
//
//   HopcroftKarp hk(L, R);
//   hk.add_edge(l, r);
//   int m = hk.max_matching();
//   hk.match_left[l]  -> right partner of l, or -1;   hk.match_right[r] -> left partner, or -1
//   hk.min_vertex_cover() -> {left vertices, right vertices} (König's theorem; size == matching)
struct HopcroftKarp {
    int L, R;
    std::vector<std::vector<int>> adj;
    std::vector<int> match_left, match_right, dist;

    HopcroftKarp(int L_, int R_) : L(L_), R(R_), adj(L_), match_left(L_, -1), match_right(R_, -1), dist(L_) {}

    void add_edge(int l, int r) { adj[l].push_back(r); }

    int max_matching() {
        int result = 0;
        while (bfs()) {
            std::vector<int> it(L, 0);
            for (int l = 0; l < L; l++)
                if (match_left[l] == -1 && dfs(l, it)) result++;
        }
        return result;
    }

    std::pair<std::vector<int>, std::vector<int>> min_vertex_cover() {
        // vertices reachable from free left vertices by alternating paths
        std::vector<bool> vis_l(L, false), vis_r(R, false);
        std::vector<int> q;
        for (int l = 0; l < L; l++) if (match_left[l] == -1) vis_l[l] = true, q.push_back(l);
        for (size_t i = 0; i < q.size(); i++)
            for (int r : adj[q[i]])
                if (!vis_r[r]) {
                    vis_r[r] = true;
                    int l2 = match_right[r];
                    if (l2 != -1 && !vis_l[l2]) vis_l[l2] = true, q.push_back(l2);
                }
        std::vector<int> left, right;
        for (int l = 0; l < L; l++) if (!vis_l[l]) left.push_back(l);
        for (int r = 0; r < R; r++) if (vis_r[r]) right.push_back(r);
        return {left, right};
    }

private:
    bool bfs() {
        std::vector<int> q;
        bool found = false;
        for (int l = 0; l < L; l++) {
            if (match_left[l] == -1) dist[l] = 0, q.push_back(l);
            else dist[l] = -1;
        }
        for (size_t i = 0; i < q.size(); i++) {
            int l = q[i];
            for (int r : adj[l]) {
                int l2 = match_right[r];
                if (l2 == -1) found = true;
                else if (dist[l2] == -1) dist[l2] = dist[l] + 1, q.push_back(l2);
            }
        }
        return found;
    }
    bool dfs(int l, std::vector<int>& it) {
        for (int& i = it[l]; i < (int)adj[l].size(); i++) {
            int r = adj[l][i], l2 = match_right[r];
            if (l2 == -1 || (dist[l2] == dist[l] + 1 && dfs(l2, it))) {
                match_left[l] = r;
                match_right[r] = l;
                return true;
            }
        }
        dist[l] = -1;  // dead end: never try l again in this phase
        return false;
    }
};
