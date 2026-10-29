// DSU with rollback (undo). Union by size, NO path compression, so each operation is O(log n)
// and any sequence of unions can be undone in reverse order.
// Used for: offline dynamic connectivity, divide & conquer over time, "add edge, answer, remove edge".

struct RollbackDSU {
    std::vector<int> parent_or_size;
    std::vector<std::pair<int, int>> history;  // (b, old value of parent_or_size[a]) per successful unite
    int components;

    explicit RollbackDSU(int n = 0) : parent_or_size(n, -1), components(n) {}

    int find(int x) const {
        while (parent_or_size[x] >= 0) x = parent_or_size[x];
        return x;
    }
    bool same(int a, int b) const { return find(a) == find(b); }
    int size(int x) const { return -parent_or_size[find(x)]; }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) {
            history.push_back({-1, -1});  // record a no-op so snapshot()/rollback() counts stay simple
            return false;
        }
        if (parent_or_size[a] > parent_or_size[b]) std::swap(a, b);
        history.push_back({b, parent_or_size[a]});
        parent_or_size[a] += parent_or_size[b];
        parent_or_size[b] = a;
        components--;
        return true;
    }

    int snapshot() const { return (int)history.size(); }

    // Undo the most recent unite() call.
    void undo() {
        auto [b, old_a] = history.back();
        history.pop_back();
        if (b == -1) return;
        int a = parent_or_size[b];
        parent_or_size[b] = parent_or_size[a] - old_a;  // restore b's (negative) size
        parent_or_size[a] = old_a;
        components++;
    }
    // Undo until the history size equals t (value returned earlier by snapshot()).
    void rollback(int t) {
        while ((int)history.size() > t) undo();
    }
};
