// Aho-Corasick automaton: search MANY patterns in a text at once. O(total length * ALPHA) build.
//
//   AhoCorasick<26, 'a'> ac;
//   int id = ac.add(pattern);      // pattern ids 0, 1, 2, ...
//   ac.build();
//   ac.count_each(text)            -> occurrences of every pattern in text, O(|text| + nodes)
//   ac.go[state][c], ac.link[state], ac.terminal[state] -> for DP over the automaton
//   ac.out_count[state]            -> number of patterns ending at this state or along its suffix links
template <int ALPHA = 26, char BASE = 'a'>
struct AhoCorasick {
    std::vector<std::array<int, ALPHA>> go;
    std::vector<int> link, out_count, order;
    std::vector<std::vector<int>> terminal;  // terminal[state] = pattern ids ending exactly here
    std::vector<int> pattern_node;

    AhoCorasick() { new_node(); }

    int add(const std::string& p) {
        int v = 0;
        for (char ch : p) {
            int c = ch - BASE;
            if (go[v][c] == -1) {
                int u = new_node();
                go[v][c] = u;
            }
            v = go[v][c];
        }
        terminal[v].push_back((int)pattern_node.size());
        pattern_node.push_back(v);
        return (int)pattern_node.size() - 1;
    }

    void build() {
        link.assign(go.size(), 0);
        out_count.assign(go.size(), 0);
        order.clear();
        std::vector<int> q;
        for (int c = 0; c < ALPHA; c++) {
            if (go[0][c] == -1) go[0][c] = 0;
            else link[go[0][c]] = 0, q.push_back(go[0][c]);
        }
        for (size_t i = 0; i < q.size(); i++) {  // BFS: suffix links point to shallower states
            int v = q[i];
            order.push_back(v);
            for (int c = 0; c < ALPHA; c++) {
                int u = go[v][c];
                if (u == -1) {
                    go[v][c] = go[link[v]][c];  // missing transition = follow the suffix link
                } else {
                    link[u] = go[link[v]][c];
                    q.push_back(u);
                }
            }
        }
        for (int v = 0; v < (int)go.size(); v++) out_count[v] = (int)terminal[v].size();
        for (int v : order) out_count[v] += out_count[link[v]];
    }

    std::vector<long long> count_each(const std::string& text) const {
        std::vector<long long> hits(go.size(), 0), res(pattern_node.size(), 0);
        int v = 0;
        for (char ch : text) v = go[v][ch - BASE], hits[v]++;
        for (int i = (int)order.size() - 1; i >= 0; i--) hits[link[order[i]]] += hits[order[i]];  // push up the link tree
        for (size_t id = 0; id < pattern_node.size(); id++) res[id] = hits[pattern_node[id]];
        return res;
    }

    long long count_total(const std::string& text) const {
        long long total = 0;
        int v = 0;
        for (char ch : text) v = go[v][ch - BASE], total += out_count[v];
        return total;
    }

private:
    int new_node() {
        go.emplace_back();
        go.back().fill(-1);
        terminal.emplace_back();
        return (int)go.size() - 1;
    }
};
