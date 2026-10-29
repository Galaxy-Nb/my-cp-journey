// Disjoint Set Union (Union-Find) with union by size + path compression.
// Also: PotentialDSU<T> which additionally stores value[x] - value[root] differences.

struct DSU {
    std::vector<int> parent_or_size;  // negative = root, and -value is the size
    int components;

    explicit DSU(int n = 0) : parent_or_size(n, -1), components(n) {}

    int find(int x) {
        int root = x;
        while (parent_or_size[root] >= 0) root = parent_or_size[root];
        while (x != root) {  // path compression (iterative, no recursion depth problems)
            int next = parent_or_size[x];
            parent_or_size[x] = root;
            x = next;
        }
        return root;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return -parent_or_size[find(x)]; }

    // Returns false if a and b were already in the same set.
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (parent_or_size[a] > parent_or_size[b]) std::swap(a, b);  // a = bigger set
        parent_or_size[a] += parent_or_size[b];
        parent_or_size[b] = a;
        components--;
        return true;
    }

    std::vector<std::vector<int>> groups() {
        int n = (int)parent_or_size.size();
        std::vector<std::vector<int>> by_root(n), res;
        for (int i = 0; i < n; i++) by_root[find(i)].push_back(i);
        for (auto& g : by_root) if (!g.empty()) res.push_back(std::move(g));
        return res;
    }
};

// Weighted / potential DSU: keeps diff(x) = value[x] - value[root(x)].
// unite(a, b, w) records the fact value[b] - value[a] = w.
// T must form a group: +, -, and T() as zero (e.g. long long, or ints mod p, or xor via a wrapper).
template <class T>
struct PotentialDSU {
    std::vector<int> parent, sz;
    std::vector<T> diff;  // value[x] - value[parent[x]]

    explicit PotentialDSU(int n = 0) : parent(n), sz(n, 1), diff(n, T()) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        int r = find(parent[x]);
        diff[x] = diff[x] + diff[parent[x]];
        parent[x] = r;
        return r;
    }
    T potential(int x) { find(x); return diff[x]; }  // value[x] - value[root]
    bool same(int a, int b) { return find(a) == find(b); }
    // value[b] - value[a] (only valid if same(a, b)).
    T difference(int a, int b) { return potential(b) - potential(a); }

    // Adds the constraint value[b] - value[a] = w.
    // Returns false if it contradicts earlier constraints.
    bool unite(int a, int b, T w) {
        w = w + potential(a) - potential(b);
        a = find(a), b = find(b);
        if (a == b) return w == T();
        if (sz[a] < sz[b]) std::swap(a, b), w = T() - w;
        parent[b] = a;
        diff[b] = w;
        sz[a] += sz[b];
        return true;
    }
};
