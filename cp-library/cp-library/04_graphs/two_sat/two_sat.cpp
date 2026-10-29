// 2-SAT: n boolean variables, clauses of the form (x_i == f) OR (x_j == g). O(n + clauses).
//
//   TwoSAT ts(n);
//   ts.add_clause(i, true, j, false);   // x_i OR (NOT x_j)
//   ts.add_implication(i, true, j, true); // x_i -> x_j
//   ts.must_be(i, false);               // force x_i = false
//   ts.at_most_one(i, true, j, true);   // NOT (x_i AND x_j)
//   if (ts.satisfiable()) ts.answer[i]
// Requires: SCC  (04_graphs/scc/scc.cpp)
struct TwoSAT {
    int n;
    std::vector<std::vector<int>> g;  // node 2i = "x_i true", 2i+1 = "x_i false"
    std::vector<bool> answer;

    explicit TwoSAT(int n_) : n(n_), g(2 * n_), answer(n_) {}

    static int node(int i, bool value) { return 2 * i + (value ? 0 : 1); }

    void add_clause(int i, bool f, int j, bool g_) {
        // (a OR b)  ==  (NOT a -> b) AND (NOT b -> a)
        g[node(i, !f)].push_back(node(j, g_));
        g[node(j, !g_)].push_back(node(i, f));
    }
    void add_implication(int i, bool f, int j, bool g_) { add_clause(i, !f, j, g_); }
    void must_be(int i, bool f) { add_clause(i, f, i, f); }
    void at_most_one(int i, bool f, int j, bool g_) { add_clause(i, !f, j, !g_); }
    void equal(int i, int j) { add_implication(i, true, j, true), add_implication(j, true, i, true); }
    void different(int i, int j) { add_clause(i, true, j, true), add_clause(i, false, j, false); }

    bool satisfiable() {
        SCC scc(g);
        for (int i = 0; i < n; i++) {
            int t = scc.comp[node(i, true)], f = scc.comp[node(i, false)];
            if (t == f) return false;      // x_i <-> NOT x_i : contradiction
            answer[i] = t > f;             // pick the literal that comes LATER in topological order
        }
        return true;
    }
};
