// Randomized tests: every library snippet against a slow brute force.
// Run via tools/run_tests.sh, which pastes the template + ALL snippets above this file
// (proving they are compatible with each other) and then compiles this file.

static mt19937 trng(12345);
static int rnd(int lo, int hi) { return uniform_int_distribution<int>(lo, hi)(trng); }
static long long rndll(long long lo, long long hi) { return uniform_int_distribution<long long>(lo, hi)(trng); }
static int failures = 0, checks = 0;
#define CHECK(cond)                                                                        \
    do {                                                                                   \
        checks++;                                                                          \
        if (!(cond)) {                                                                     \
            failures++;                                                                    \
            if (failures < 20) cerr << "FAIL line " << __LINE__ << ": " << #cond << '\n'; \
        }                                                                                  \
    } while (0)

static vector<vector<int>> random_tree(int n) {
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int p = rnd(0, i - 1);
        adj[i].push_back(p), adj[p].push_back(i);
    }
    return adj;
}
static vector<int> tree_parent_dfs(const vector<vector<int>>& adj, int root, vector<int>& depth) {
    int n = adj.size();
    vector<int> par(n, -1), q = {root};
    depth.assign(n, 0);
    vector<bool> seen(n);
    seen[root] = true;
    for (size_t i = 0; i < q.size(); i++)
        for (int to : adj[q[i]])
            if (!seen[to]) seen[to] = true, par[to] = q[i], depth[to] = depth[q[i]] + 1, q.push_back(to);
    return par;
}
static int brute_lca(int a, int b, const vector<int>& par, const vector<int>& dep) {
    while (dep[a] > dep[b]) a = par[a];
    while (dep[b] > dep[a]) b = par[b];
    while (a != b) a = par[a], b = par[b];
    return a;
}

void test_basics() {
    for (int it = 0; it < 200; it++) {
        int x = rnd(-50, 50);
        CHECK(first_true(-100, 101, [&](int v) { return v >= x; }) == x);
        CHECK(last_true(-100, 101, [&](int v) { return v <= x; }) == x);
        auto [arg, val] = ternary_search_int(-100, 100, [&](int v) { return (long long)(v - x) * (v - x); });
        CHECK(arg == x && val == 0);
        double r = ternary_search_real(-100.0, 100.0, [&](double v) { return (v - x) * (v - x); });
        CHECK(fabs(r - x) < 1e-6);
        CHECK(fabs(first_true_real(0.0, 100.0, [&](double v) { return v * v >= 2; }) - sqrt(2.0)) < 1e-9);
    }
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 30);
        vector<int> a(n);
        for (auto& v : a) v = rnd(-10, 10);
        PrefixSum<long long> ps(a);
        DifferenceArray<long long> da(n);
        vector<long long> naive(n, 0);
        for (int q = 0; q < 30; q++) {
            int l = rnd(0, n), r = rnd(0, n);
            if (l > r) swap(l, r);
            long long s = 0;
            for (int i = l; i < r; i++) s += a[i];
            CHECK(ps.sum(l, r) == s);
            int v = rnd(-5, 5);
            da.add(l, r, v);
            for (int i = l; i < r; i++) naive[i] += v;
        }
        CHECK(da.build() == naive);
        vector<vector<int>> g(n, vector<int>(n));
        for (auto& row : g) for (auto& v : row) v = rnd(-5, 5);
        PrefixSum2D<long long> p2(g);
        DifferenceArray2D<long long> d2(n, n);
        vector<vector<long long>> nv(n, vector<long long>(n, 0));
        for (int q = 0; q < 20; q++) {
            int r1 = rnd(0, n), r2 = rnd(0, n), c1 = rnd(0, n), c2 = rnd(0, n);
            if (r1 > r2) swap(r1, r2);
            if (c1 > c2) swap(c1, c2);
            long long s = 0;
            for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) s += g[i][j], nv[i][j] += 3;
            CHECK(p2.sum(r1, c1, r2, c2) == s);
            d2.add(r1, c1, r2, c2, 3);
        }
        CHECK(d2.build() == nv);
        // merge sort inversions
        long long inv = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += a[j] < a[i];
        vector<int> b = a;
        CHECK(merge_sort_count(b) == inv);
        CHECK(is_sorted(b.begin(), b.end()));
        CHECK(count_inversions(a) == inv);
        // compression
        Compressor<int> cp(a);
        for (int i = 0; i < n; i++) CHECK(cp[cp.get(a[i])] == a[i]);
        for (int i = 0; i + 1 < cp.size(); i++) CHECK(cp[i] < cp[i + 1]);
        // two pointers: longest window with sum of |a| <= 15
        long long cur = 0;
        auto R = two_pointers(n, [&](int r) { return cur + abs(a[r]) <= 15; }, [&](int r) { cur += abs(a[r]); },
                              [&](int l) { cur -= abs(a[l]); });
        for (int l = 0; l < n; l++) {
            int r = l;
            long long s = 0;
            while (r < n && s + abs(a[r]) <= 15) s += abs(a[r++]);
            CHECK(R[l] == r);
        }
    }
    CHECK(bit_popcount(13) == 3 && top_bit(13) == 3 && low_bit(12) == 2 && is_pow2(64) && !is_pow2(65));
    CHECK(ceil_pow2(17) == 32 && xor_upto(5) == (1 ^ 2 ^ 3 ^ 4 ^ 5) && next_same_popcount(0b0111) == 0b1011);
    CHECK(submasks(0b101).size() == 4);
}

void test_data_structures() {
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 40);
        vector<int> a(n);
        for (auto& v : a) v = rnd(0, 10);
        auto pb = previous_better(a), nb = next_better(a, greater<int>());
        for (int i = 0; i < n; i++) {
            int j = i - 1;
            while (j >= 0 && !(a[j] < a[i])) j--;
            CHECK(pb[i] == j);
            int k = i + 1;
            while (k < n && !(a[k] > a[i])) k++;
            CHECK(nb[i] == k);
        }
        int k = rnd(1, n);
        auto sw = sliding_window(a, k);
        for (int i = 0; i + k <= n; i++) CHECK(sw[i] == *min_element(a.begin() + i, a.begin() + i + k));
        // sparse table + segtree
        SparseTable st(a, [](int x, int y) { return max(x, y); });
        SegTree seg(a, 0, [](int x, int y) { return x + y; });
        Fenwick<long long> fw(a);
        RangeFenwick<long long> rf(n);
        vector<long long> arr(a.begin(), a.end()), arr2(n, 0);
        for (int q = 0; q < 60; q++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            CHECK(st.query(l, r) == *max_element(a.begin() + l, a.begin() + r));
            int p = rnd(0, n - 1), v = rnd(0, 10);
            seg.set(p, v);
            fw.add(p, v - arr[p]);
            arr[p] = v;
            long long s = 0;
            for (int i = l; i < r; i++) s += arr[i];
            CHECK(seg.query(l, r) == s && fw.sum(l, r) == s);
            int lim = rnd(0, 40);
            int mr = seg.max_right(l, [&](int x) { return x <= lim; });
            long long acc = 0;
            int exp = l;
            while (exp < n && acc + arr[exp] <= lim) acc += arr[exp++];
            CHECK(mr == exp);
            int ml = seg.min_left(r, [&](int x) { return x <= lim; });
            acc = 0, exp = r;
            while (exp > 0 && acc + arr[exp - 1] <= lim) acc += arr[--exp];
            CHECK(ml == exp);
            long long kk = rnd(1, 50);
            int lb = fw.lower_bound(kk);
            long long run = 0;
            int expect = n;
            for (int i = 0; i < n; i++) { run += arr[i]; if (run >= kk) { expect = i; break; } }
            CHECK(lb == expect);
            int add = rnd(-5, 5);
            rf.add(l, r, add);
            for (int i = l; i < r; i++) arr2[i] += add;
            int l2 = rnd(0, n), r2 = rnd(0, n);
            if (l2 > r2) swap(l2, r2);
            long long s2 = 0;
            for (int i = l2; i < r2; i++) s2 += arr2[i];
            CHECK(rf.sum(l2, r2) == s2);
        }
        Fenwick2D<long long> f2(n, n);
        vector<vector<long long>> m2(n, vector<long long>(n, 0));
        for (int q = 0; q < 20; q++) {
            int x = rnd(0, n - 1), y = rnd(0, n - 1), v = rnd(-3, 3);
            f2.add(x, y, v), m2[x][y] += v;
            int x1 = rnd(0, n), x2 = rnd(0, n), y1 = rnd(0, n), y2 = rnd(0, n);
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            long long s = 0;
            for (int i = x1; i < x2; i++) for (int j = y1; j < y2; j++) s += m2[i][j];
            CHECK(f2.sum(x1, y1, x2, y2) == s);
        }
    }
    // lazy segtree: range add, range min + sum
    struct S { long long sum, mn; int len; };
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 40);
        vector<long long> arr(n);
        vector<S> init(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(-10, 10), init[i] = {arr[i], arr[i], 1};
        LazySegTree lst(init, S{0, LLONG_MAX, 0}, [](S x, S y) { return S{x.sum + y.sum, min(x.mn, y.mn), x.len + y.len}; },
                        0LL, [](long long f, S x) { return x.len ? S{x.sum + f * x.len, x.mn + f, x.len} : x; },
                        [](long long f, long long g) { return f + g; });
        for (int q = 0; q < 60; q++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n), v = rnd(-5, 5);
            if (rnd(0, 2) == 0) {
                lst.apply(l, r, (long long)v);
                for (int i = l; i < r; i++) arr[i] += v;
            } else if (rnd(0, 1)) {
                int p = rnd(0, n - 1);
                lst.set(p, S{(long long)v, (long long)v, 1});
                arr[p] = v;
            }
            S res = lst.query(l, r);
            long long s = 0, mn = LLONG_MAX;
            for (int i = l; i < r; i++) s += arr[i], mn = min(mn, arr[i]);
            CHECK(res.sum == s && res.mn == mn);
            int p = rnd(0, n - 1);
            CHECK(lst.get(p).sum == arr[p]);
            long long lim = rnd(-20, 20);
            int mr = lst.max_right(l, [&](const S& x) { return x.len == 0 || x.mn >= lim; });
            int e = l;
            while (e < n && arr[e] >= lim) e++;
            CHECK(mr == e);
            int ml = lst.min_left(r, [&](const S& x) { return x.len == 0 || x.mn >= lim; });
            e = r;
            while (e > 0 && arr[e - 1] >= lim) e--;
            CHECK(ml == e);
        }
    }
    // DSU, potential DSU, rollback DSU
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 30);
        DSU d(n);
        vector<int> label(n);
        iota(label.begin(), label.end(), 0);
        auto merge_labels = [&](vector<int>& lab, int a, int b) {
            int la = lab[a], lb = lab[b];
            for (auto& x : lab) if (x == lb) x = la;
        };
        for (int q = 0; q < 50; q++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            CHECK(d.unite(a, b) == (label[a] != label[b]));
            merge_labels(label, a, b);
            int sz = count(label.begin(), label.end(), label[a]);
            CHECK(d.size(a) == sz && d.size(b) == sz);
        }
        set<int> distinct(label.begin(), label.end());
        CHECK(d.components == (int)distinct.size() && (int)d.groups().size() == (int)distinct.size());
        // rollback: random unites, snapshots and rollbacks (stack discipline)
        RollbackDSU rb(n);
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        vector<pair<vector<int>, int>> snaps;
        for (int q = 0; q < 80; q++) {
            int op = rnd(0, 5);
            if (op == 0) {
                snaps.push_back({lab, rb.snapshot()});
            } else if (op == 1 && !snaps.empty()) {
                rb.rollback(snaps.back().second);
                lab = snaps.back().first;
                snaps.pop_back();
            } else {
                int a = rnd(0, n - 1), b = rnd(0, n - 1);
                CHECK(rb.unite(a, b) == (lab[a] != lab[b]));
                merge_labels(lab, a, b);
            }
            set<int> dd(lab.begin(), lab.end());
            CHECK(rb.components == (int)dd.size());
            for (int x = 0; x < n; x++) {
                int y = rnd(0, n - 1);
                CHECK(rb.same(x, y) == (lab[x] == lab[y]));
                CHECK(rb.size(x) == (int)count(lab.begin(), lab.end(), lab[x]));
            }
        }
        PotentialDSU<long long> pd(n);
        vector<long long> val(n);
        for (auto& v : val) v = rnd(-100, 100);
        for (int q = 0; q < 40; q++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            CHECK(pd.unite(a, b, val[b] - val[a]));
            CHECK(pd.difference(a, b) == val[b] - val[a]);
            if (pd.same(a, b) && val[b] != val[a] + 1) CHECK(!pd.unite(a, b, val[b] - val[a] + 1) || val[b] - val[a] + 1 == pd.difference(a, b));
        }
    }
    // persistent segment tree: k-th smallest in range
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 30);
        vector<int> a(n);
        for (auto& v : a) v = rnd(0, 9);
        PersistentSegTree<int, plus<int>> pst(10, 0, plus<int>());
        vector<int> roots = {pst.empty_root()};
        for (int i = 0; i < n; i++) roots.push_back(pst.update(roots.back(), a[i], [](int c) { return c + 1; }));
        for (int q = 0; q < 30; q++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            vector<int> sub(a.begin() + l, a.begin() + r);
            sort(sub.begin(), sub.end());
            int k = rnd(0, r - l - 1);
            CHECK(pst.kth_smallest(roots[l], roots[r], k) == sub[k]);
            int lo = rnd(0, 9), hi = rnd(lo, 10);
            int c = 0;
            for (int i = 0; i < r; i++) c += a[i] >= lo && a[i] < hi;
            CHECK(pst.query(roots[r], lo, hi) == c);
        }
        vector<int> base(10);
        for (auto& v : base) v = rnd(0, 5);
        int root = pst.build(base);
        int r2 = pst.set(root, 3, 100);
        CHECK(pst.get(root, 3) == base[3] && pst.get(r2, 3) == 100);
    }
    // Li Chao
    for (int it = 0; it < 30; it++) {
        LiChao<long long> mn(-50, 50);
        LiChao<long long, true> mx(-50, 50);
        vector<array<long long, 4>> lines;
        for (int q = 0; q < 30; q++) {
            long long k = rnd(-10, 10), m = rnd(-100, 100);
            long long l = rnd(-50, 50), r = rnd(-50, 50);
            if (l > r) swap(l, r);
            if (rnd(0, 1)) l = -50, r = 50, mn.add_line(k, m), mx.add_line(k, m);
            else mn.add_segment(k, m, l, r), mx.add_segment(k, m, l, r);
            lines.push_back({k, m, l, r});
            long long x = rnd(-50, 50);
            long long bmn = LiChao<long long>::INF, bmx = -LiChao<long long>::INF;
            for (auto [kk, mm, ll_, rr] : lines)
                if (ll_ <= x && x <= rr) bmn = min(bmn, kk * x + mm), bmx = max(bmx, kk * x + mm);
            CHECK(mn.query(x) == bmn);
            CHECK(mx.query(x) == bmx);
        }
    }
    // ordered set / multiset
    {
        ordered_set<int> os;
        OrderedMultiset<int> om;
        multiset<int> ref;
        for (int q = 0; q < 500; q++) {
            int x = rnd(0, 30);
            if (rnd(0, 2)) os.insert(x), om.insert(x), ref.insert(x);
            else {
                bool had = ref.count(x);
                CHECK(om.erase(x) == had);
                if (had) ref.erase(ref.find(x));
                os.erase(x);
            }
            if (!ref.empty()) {
                int k = rnd(0, (int)ref.size() - 1);
                CHECK(om.kth(k) == *next(ref.begin(), k));
            }
            int y = rnd(0, 30);
            CHECK(om.count_less(y) == (int)distance(ref.begin(), ref.lower_bound(y)));
            CHECK(om.count(y) == (int)ref.count(y));
            CHECK((int)os.order_of_key(y) == (int)distance(os.begin(), os.lower_bound(y)));
        }
    }
    // trie + binary trie
    {
        Trie<> t;
        map<string, int> words;
        BinaryTrie<int, 6> bt;
        multiset<int> nums;
        for (int q = 0; q < 400; q++) {
            string s;
            int len = rnd(0, 4);
            for (int i = 0; i < len; i++) s += char('a' + rnd(0, 2));
            if (rnd(0, 2)) t.insert(s), words[s]++;
            else if (t.erase(s)) words[s]--;
            string p;
            for (int i = 0, L = rnd(0, 3); i < L; i++) p += char('a' + rnd(0, 2));
            int pc = 0;
            for (auto& [w, c] : words) if (w.compare(0, p.size(), p) == 0 && w.size() >= p.size()) pc += c;
            CHECK(t.count_prefix(p) == pc);
            CHECK(t.count(p) == (words.count(p) ? words[p] : 0));
            int x = rnd(0, 63);
            if (rnd(0, 2)) bt.insert(x), nums.insert(x);
            else if (bt.erase(x)) nums.erase(nums.find(x));
            if (!nums.empty()) {
                int y = rnd(0, 63), best = 0, worst = INT_MAX, lim = rnd(0, 64), less_cnt = 0;
                for (int v : nums) best = max(best, v ^ y), worst = min(worst, v ^ y), less_cnt += (v ^ y) < lim;
                CHECK(bt.max_xor(y) == best && bt.min_xor(y) == worst);
                CHECK(bt.count_xor_less(y, lim) == less_cnt);
                int k = rnd(0, (int)nums.size() - 1);
                CHECK(bt.kth(k) == *next(nums.begin(), k));
            }
        }
    }
    // implicit treap
    for (int it = 0; it < 30; it++) {
        vector<long long> ref;
        for (int i = 0, n = rnd(0, 10); i < n; i++) ref.push_back(rnd(-10, 10));
        ImplicitTreap<long long> tr(ref);
        for (int q = 0; q < 100; q++) {
            int op = rnd(0, 6), n = ref.size();
            if (op == 0 || n == 0) {
                int p = rnd(0, n);
                long long v = rnd(-10, 10);
                tr.insert(p, v), ref.insert(ref.begin() + p, v);
            } else if (op == 1) {
                int p = rnd(0, n - 1);
                tr.erase(p), ref.erase(ref.begin() + p);
            } else if (op == 2) {
                int l = rnd(0, n - 1), r = rnd(l + 1, n);
                tr.reverse(l, r), reverse(ref.begin() + l, ref.begin() + r);
            } else if (op == 3) {
                int l = rnd(0, n - 1), r = rnd(l + 1, n);
                long long v = rnd(-5, 5);
                tr.add(l, r, v);
                for (int i = l; i < r; i++) ref[i] += v;
            } else if (op == 4) {
                int l = rnd(0, n - 1), r = rnd(l + 1, n);
                CHECK(tr.sum(l, r) == accumulate(ref.begin() + l, ref.begin() + r, 0LL));
                CHECK(tr.min(l, r) == *min_element(ref.begin() + l, ref.begin() + r));
            } else if (op == 5) {
                int p = rnd(0, n - 1);
                CHECK(tr.get(p) == ref[p]);
            } else {
                int p = rnd(0, n - 1);
                long long v = rnd(-10, 10);
                tr.set(p, v), ref[p] = v;
            }
            CHECK(tr.size() == (int)ref.size());
        }
        CHECK(tr.to_vector() == ref);
    }
    // Mo: number of distinct values
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 60);
        vector<int> a(n);
        for (auto& v : a) v = rnd(0, 8);
        vector<pair<int, int>> qs;
        for (int q = 0; q < 50; q++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            qs.push_back({l, r});
        }
        vector<int> cnt(9, 0), ans(qs.size());
        int distinct = 0;
        mo_run_simple(n, qs, [&](int i) { if (cnt[a[i]]++ == 0) distinct++; },
                      [&](int i) { if (--cnt[a[i]] == 0) distinct--; }, [&](int qi) { ans[qi] = distinct; });
        for (size_t q = 0; q < qs.size(); q++) {
            set<int> s(a.begin() + qs[q].first, a.begin() + qs[q].second);
            CHECK(ans[q] == (int)s.size());
        }
    }
}

void test_trees() {
    for (int it = 0; it < 40; it++) {
        int n = rnd(1, 40);
        auto adj = random_tree(n);
        int root = rnd(0, n - 1);
        vector<int> dep;
        auto par = tree_parent_dfs(adj, root, dep);
        EulerTour et(adj, root);
        LCA lc(adj, root);
        HLD hld(adj, root);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) {
                bool anc = brute_lca(u, v, par, dep) == u;
                CHECK(et.is_ancestor(u, v) == anc);
                int w = brute_lca(u, v, par, dep);
                CHECK(lc.lca(u, v) == w && hld.lca(u, v) == w);
                CHECK(lc.dist(u, v) == dep[u] + dep[v] - 2 * dep[w]);
            }
        for (int v = 0; v < n; v++) {
            int k = rnd(0, n);
            int x = v, s = 0;
            while (x != -1 && s < k) x = par[x], s++;
            CHECK(lc.kth_ancestor(v, k) == (s == k ? x : -1));
        }
        // kth on path
        for (int q = 0; q < 20; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            int w = brute_lca(u, v, par, dep);
            vector<int> path;
            for (int x = u; x != w; x = par[x]) path.push_back(x);
            path.push_back(w);
            vector<int> tail;
            for (int x = v; x != w; x = par[x]) tail.push_back(x);
            path.insert(path.end(), tail.rbegin(), tail.rend());
            int k = rnd(0, path.size());
            CHECK(lc.kth_on_path(u, v, k) == (k < (int)path.size() ? path[k] : -1));
        }
        // HLD path sums with vertex values via Fenwick
        vector<long long> val(n);
        for (auto& v : val) v = rnd(-10, 10);
        Fenwick<long long> fw(n);
        for (int v = 0; v < n; v++) fw.add(hld.pos[v], val[v]);
        for (int q = 0; q < 30; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            long long got = 0, got_edges = 0;
            hld.path(u, v, false, [&](int l, int r) { got += fw.sum(l, r); });
            hld.path(u, v, true, [&](int l, int r) { got_edges += fw.sum(l, r); });
            int w = brute_lca(u, v, par, dep);
            long long expect = val[w], expect_e = 0;
            for (int x = u; x != w; x = par[x]) expect += val[x], expect_e += val[x];
            for (int x = v; x != w; x = par[x]) expect += val[x], expect_e += val[x];
            CHECK(got == expect && got_edges == expect_e);
            auto [sl, sr] = hld.subtree(u);
            long long sub = 0;
            for (int x = 0; x < n; x++) if (brute_lca(u, x, par, dep) == u) sub += val[x];
            CHECK(fw.sum(sl, sr) == sub);
            CHECK(fw.sum(sl, sr) == [&] { long long s = 0; for (int i = et.tin[u]; i < et.tout[u]; i++) s += val[et.order[i]]; return s; }());
        }
        // centroid: distances to ancestors are true distances, depth is O(log n)
        CentroidDecomposition cd(adj);
        int maxlvl = 0;
        for (int v = 0; v < n; v++) {
            maxlvl = max(maxlvl, cd.level[v]);
            CHECK(cd.anc[v].back() == v && cd.dist[v].back() == 0);
            for (size_t i = 0; i < cd.anc[v].size(); i++) CHECK(cd.dist[v][i] == lc.dist(v, cd.anc[v][i]));
        }
        CHECK((1 << maxlvl) <= n);
        // dsu on tree: number of distinct colours in each subtree
        vector<int> col(n), cnt(5, 0), ans(n);
        for (auto& c : col) c = rnd(0, 4);
        int distinct = 0;
        dsu_on_tree(adj, root, [&](int x) { if (cnt[col[x]]++ == 0) distinct++; },
                    [&](int x) { if (--cnt[col[x]] == 0) distinct--; }, [&](int v) { ans[v] = distinct; });
        for (int v = 0; v < n; v++) {
            set<int> s;
            for (int x = 0; x < n; x++) if (brute_lca(v, x, par, dep) == v) s.insert(col[x]);
            CHECK(ans[v] == (int)s.size());
        }
        // rerooting: sum of distances
        using P = pair<long long, long long>;
        auto rr = rerooting(adj, P{0, 0}, [](P a, P b) { return P{a.first + b.first, a.second + b.second}; },
                            [](P c, int) { return P{c.first + 1, c.second + c.first}; });
        for (int v = 0; v < n; v++) {
            long long s = 0;
            for (int x = 0; x < n; x++) s += lc.dist(v, x);
            CHECK(rr[v].second == s && rr[v].first == n);
        }
    }
    // link-cut tree vs brute force forest
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 15);
        LinkCutTree lct(n, 0LL, [](long long a, long long b) { return a + b; });
        vector<long long> val(n);
        set<pair<int, int>> edges;
        for (int v = 0; v < n; v++) val[v] = rnd(-5, 5), lct.set(v, val[v]);
        auto brute_path = [&](int s, int t, vector<int>& path) {
            vector<vector<int>> g(n);
            for (auto [a, b] : edges) g[a].push_back(b), g[b].push_back(a);
            vector<int> pr(n, -2);
            vector<int> q = {s};
            pr[s] = -1;
            for (size_t i = 0; i < q.size(); i++) for (int to : g[q[i]]) if (pr[to] == -2) pr[to] = q[i], q.push_back(to);
            if (pr[t] == -2) return false;
            path.clear();
            for (int x = t; x != -1; x = pr[x]) path.push_back(x);
            return true;
        };
        for (int q = 0; q < 100; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), op = rnd(0, 3);
            vector<int> path;
            bool conn = brute_path(u, v, path);
            if (op == 0) {
                bool ok = lct.link(u, v);
                CHECK(ok == !conn);
                if (ok) edges.insert({min(u, v), max(u, v)});
            } else if (op == 1) {
                bool has = edges.count({min(u, v), max(u, v)});
                CHECK(lct.cut(u, v) == has);
                if (has) edges.erase({min(u, v), max(u, v)});
            } else if (op == 2) {
                long long x = rnd(-5, 5);
                lct.set(u, x), val[u] = x;
            } else {
                CHECK(lct.connected(u, v) == conn);
                if (conn) {
                    long long s = 0;
                    for (int x : path) s += val[x];
                    CHECK(lct.path_query(u, v) == s);
                    int r = rnd(0, n - 1);
                    vector<int> p1, p2;
                    if (brute_path(r, u, p1) && brute_path(r, v, p2)) {
                        lct.make_root(r);
                        // lca = last common vertex of the root->u and root->v paths
                        reverse(p1.begin(), p1.end()), reverse(p2.begin(), p2.end());
                        int w = r;
                        for (size_t i = 0; i < min(p1.size(), p2.size()) && p1[i] == p2[i]; i++) w = p1[i];
                        CHECK(lct.lca(u, v) == w);
                    }
                }
            }
        }
    }
}

static vector<vector<int>> random_digraph(int n, int m) {
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) adj[rnd(0, n - 1)].push_back(rnd(0, n - 1));
    return adj;
}

void test_graphs() {
    for (int it = 0; it < 60; it++) {
        int n = rnd(1, 12), m = rnd(0, 25);
        // weighted graph
        vector<vector<pair<int, long long>>> wadj(n);
        vector<vector<pair<int, int>>> adj01(n);
        vector<tuple<int, int, long long>> edges;
        auto d = make_dist_matrix<long long>(n);
        auto d01 = make_dist_matrix<long long>(n);
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            long long w = rnd(0, 20);
            int w01 = rnd(0, 1);
            wadj[u].push_back({v, w});
            adj01[u].push_back({v, w01});
            edges.push_back({u, v, w});
            d[u][v] = min(d[u][v], w);
            d01[u][v] = min(d01[u][v], (long long)w01);
        }
        floyd_warshall(d);
        floyd_warshall(d01);
        int s = rnd(0, n - 1);
        auto [dist, parent] = dijkstra(wadj, s);
        auto bf = bellman_ford(n, edges, s);
        auto zo = zero_one_bfs(adj01, s);
        const long long BIG = numeric_limits<long long>::max() / 2;
        for (int v = 0; v < n; v++) {
            long long expect = d[s][v] >= BIG ? numeric_limits<long long>::max() : d[s][v];
            CHECK(dist[v] == expect && bf.dist[v] == expect);
            CHECK((d01[s][v] >= BIG ? INT_MAX : d01[s][v]) == zo[v]);
        }
        CHECK(bf.cycle.empty());
        // unweighted bfs vs floyd
        vector<vector<int>> adj(n);
        auto du = make_dist_matrix<long long>(n);
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            adj[u].push_back(v), adj[v].push_back(u);
            if (u != v) du[u][v] = du[v][u] = 1;
        }
        floyd_warshall(du);
        auto bd = bfs(adj, {s});
        auto [bd2, bpar] = bfs_with_parent(adj, s);
        for (int v = 0; v < n; v++) {
            CHECK(bd[v] == (du[s][v] >= BIG ? -1 : du[s][v]) && bd2[v] == bd[v]);
            auto path = restore_path(bpar, s, v);
            CHECK((int)path.size() == (bd[v] == -1 ? 0 : bd[v] + 1));
        }
        auto [comp, k] = connected_components(adj);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) CHECK((comp[u] == comp[v]) == (du[u][v] < BIG));
        // bipartite brute: try all colourings
        bool brute_bip = false;
        for (int mask = 0; mask < (1 << n) && !brute_bip; mask++) {
            bool ok = true;
            for (int u = 0; u < n && ok; u++) for (int v : adj[u]) if ((mask >> u & 1) == (mask >> v & 1)) ok = false;
            brute_bip = ok;
        }
        auto colr = bipartite_coloring(adj);
        CHECK(colr.empty() != brute_bip);
        // directed: SCC, topological sort, cycle
        auto dg = random_digraph(n, rnd(0, 20));
        vector<vector<bool>> reach(n, vector<bool>(n, false));
        for (int u = 0; u < n; u++) {
            reach[u][u] = true;
            vector<int> st = {u};
            while (!st.empty()) {
                int x = st.back();
                st.pop_back();
                for (int to : dg[x]) if (!reach[u][to]) reach[u][to] = true, st.push_back(to);
            }
        }
        SCC scc(dg);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) {
                CHECK((scc.comp[u] == scc.comp[v]) == (reach[u][v] && reach[v][u]));
                if (reach[u][v] && scc.comp[u] != scc.comp[v]) CHECK(scc.comp[u] < scc.comp[v]);
            }
        auto dag = scc.condensation(dg);
        CHECK((int)topological_sort(dag).size() == scc.count);
        bool acyclic = scc.count == n;
        for (int u = 0; u < n; u++) for (int to : dg[u]) if (to == u) acyclic = false;
        auto topo = topological_sort(dg);
        CHECK(topo.empty() == (!acyclic && n > 0));
        if (!topo.empty()) {
            vector<int> pos(n);
            for (int i = 0; i < n; i++) pos[topo[i]] = i;
            for (int u = 0; u < n; u++) for (int to : dg[u]) CHECK(pos[u] < pos[to]);
            auto lex = topological_sort(dg, true);
            auto all = lex;  // check lexicographic minimality by brute force on small n
            if (n <= 7) {
                vector<int> p(n);
                iota(p.begin(), p.end(), 0);
                vector<int> best;
                do {
                    vector<int> ps(n);
                    for (int i = 0; i < n; i++) ps[p[i]] = i;
                    bool ok = true;
                    for (int u = 0; u < n && ok; u++) for (int to : dg[u]) if (ps[u] > ps[to]) ok = false;
                    if (ok) { best = p; break; }
                } while (next_permutation(p.begin(), p.end()));
                CHECK(lex == best);
            }
            (void)all;
        }
        auto cyc = find_cycle(dg, true);
        CHECK(cyc.empty() == acyclic);
        for (size_t i = 0; i < cyc.size(); i++) {
            int a = cyc[i], b = cyc[(i + 1) % cyc.size()];
            CHECK(find(dg[a].begin(), dg[a].end(), b) != dg[a].end());
        }
        // 2-SAT brute force
        int vars = rnd(1, 6);
        TwoSAT ts(vars);
        vector<array<int, 4>> clauses;
        for (int c = 0, cnt = rnd(0, 12); c < cnt; c++) {
            int i = rnd(0, vars - 1), j = rnd(0, vars - 1), f = rnd(0, 1), g = rnd(0, 1);
            ts.add_clause(i, f, j, g);
            clauses.push_back({i, f, j, g});
        }
        bool brute = false;
        for (int mask = 0; mask < (1 << vars) && !brute; mask++) {
            bool ok = true;
            for (auto [i, f, j, g] : clauses) ok &= ((mask >> i & 1) == f) || ((mask >> j & 1) == g);
            brute = ok;
        }
        CHECK(ts.satisfiable() == brute);
        if (brute) for (auto [i, f, j, g] : clauses) CHECK(ts.answer[i] == (bool)f || ts.answer[j] == (bool)g);
    }
    // bridges / articulation brute force
    for (int it = 0; it < 60; it++) {
        int n = rnd(1, 10), m = rnd(0, 15);
        LowLink low(n);
        vector<pair<int, int>> es;
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            if (u == v) continue;
            es.push_back({u, v});
            low.add_edge(u, v);
        }
        low.build();
        auto comps = [&](int skip_edge, int skip_vertex) {
            DSU d(n);
            for (int i = 0; i < (int)es.size(); i++)
                if (i != skip_edge && es[i].first != skip_vertex && es[i].second != skip_vertex) d.unite(es[i].first, es[i].second);
            return d.components - (skip_vertex >= 0 ? 1 : 0);
        };
        int base = comps(-1, -1);
        set<int> br(low.bridges.begin(), low.bridges.end()), ar(low.articulation.begin(), low.articulation.end());
        for (int i = 0; i < (int)es.size(); i++) CHECK((comps(i, -1) > base) == (br.count(i) > 0));
        for (int v = 0; v < n; v++) CHECK((comps(-1, v) > base) == (ar.count(v) > 0));
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) {
                DSU d(n);
                for (int i = 0; i < (int)es.size(); i++) if (!br.count(i)) d.unite(es[i].first, es[i].second);
                CHECK(d.same(u, v) == (low.two_edge_comp[u] == low.two_edge_comp[v]));
            }
        // MST: kruskal vs prim (connected only)
        vector<tuple<long long, int, int>> we;
        vector<vector<pair<int, long long>>> wadj(n);
        for (auto [u, v] : es) {
            long long w = rnd(1, 20);
            we.push_back({w, u, v});
            wadj[u].push_back({v, w}), wadj[v].push_back({u, w});
        }
        auto [kw, kids] = kruskal(n, we);
        if (base == 1) CHECK(kw == prim(wadj) && (int)kids.size() == n - 1);
        // brute MST over edge subsets for tiny graphs
        if (es.size() <= 12) {
            long long best = LLONG_MAX;
            for (int mask = 0; mask < (1 << es.size()); mask++) {
                if (__builtin_popcount(mask) != n - base) continue;
                DSU d(n);
                long long w = 0;
                bool ok = true;
                for (int i = 0; i < (int)es.size(); i++)
                    if (mask >> i & 1) { ok &= d.unite(get<1>(we[i]), get<2>(we[i])); w += get<0>(we[i]); }
                if (ok) best = min(best, w);
            }
            CHECK(best == kw);
        }
    }
    // flows: Dinic vs brute min cut, MCMF flow == Dinic flow, cost vs brute; Hopcroft-Karp vs Dinic
    for (int it = 0; it < 60; it++) {
        int n = rnd(2, 7), m = rnd(0, 14);
        Dinic<long long> din(n);
        MinCostFlow<long long, long long> mcf(n);
        vector<array<long long, 4>> es;
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            long long c = rnd(0, 6), w = rnd(0, 6);
            din.add_edge(u, v, c), mcf.add_edge(u, v, c, w);
            es.push_back({u, v, c, w});
        }
        int s = 0, t = n - 1;
        long long f = din.max_flow(s, t);
        long long cut = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!(mask & 1) || (mask >> t & 1)) continue;
            long long c = 0;
            for (auto [u, v, cap, w] : es) if ((mask >> u & 1) && !(mask >> v & 1)) c += cap;
            cut = min(cut, c);
        }
        CHECK(f == cut);
        auto side = din.min_cut_side();
        long long c2 = 0;
        for (auto [u, v, cap, w] : es) if (side[u] && !side[v]) c2 += cap;
        CHECK(c2 == f);
        long long through = 0;
        for (int i = 0; i < m; i++) {
            CHECK(din.flow_on(i) >= 0 && din.flow_on(i) <= es[i][2]);
            if (es[i][0] == s) through += din.flow_on(i);
            if (es[i][1] == s) through -= din.flow_on(i);
        }
        CHECK(through == f);
        auto [mf, mc] = mcf.flow(s, t);
        CHECK(mf == f);
        // brute min cost via integer flow enumeration is expensive; verify cost with an LP-free check:
        // the cost equals sum flow_on * cost and no negative residual cycle exists (Bellman-Ford).
        long long cost = 0;
        for (int i = 0; i < m; i++) cost += mcf.flow_on(i) * es[i][3];
        CHECK(cost == mc);
        vector<tuple<int, int, long long>> resid;
        for (int i = 0; i < m; i++) {
            auto [u, v, cap, w] = es[i];
            if (mcf.flow_on(i) < cap) resid.push_back({(int)u, (int)v, w});
            if (mcf.flow_on(i) > 0) resid.push_back({(int)v, (int)u, -w});
        }
        for (int src = 0; src < n; src++) CHECK(bellman_ford(n, resid, src).cycle.empty());
        // bipartite matching
        int L = rnd(1, 6), R = rnd(1, 6);
        HopcroftKarp hk(L, R);
        Dinic<int> bd(L + R + 2);
        for (int l = 0; l < L; l++) bd.add_edge(L + R, l, 1);
        for (int r = 0; r < R; r++) bd.add_edge(L + r, L + R + 1, 1);
        for (int e = 0, cnt = rnd(0, 15); e < cnt; e++) {
            int l = rnd(0, L - 1), r = rnd(0, R - 1);
            hk.add_edge(l, r), bd.add_edge(l, L + r, 1);
        }
        int mm = hk.max_matching();
        CHECK(mm == bd.max_flow(L + R, L + R + 1));
        auto [cl, cr] = hk.min_vertex_cover();
        CHECK((int)(cl.size() + cr.size()) == mm);
        set<int> sl(cl.begin(), cl.end()), sr(cr.begin(), cr.end());
        for (int l = 0; l < L; l++) for (int r : hk.adj[l]) CHECK(sl.count(l) || sr.count(r));
        for (int l = 0; l < L; l++) if (hk.match_left[l] != -1) CHECK(hk.match_right[hk.match_left[l]] == l);
    }
    // MCMF min cost vs brute force on tiny assignment problems
    for (int it = 0; it < 40; it++) {
        int k = rnd(1, 5);
        vector<vector<long long>> c(k, vector<long long>(k));
        MinCostFlow<int, long long> mcf(2 * k + 2);
        for (int i = 0; i < k; i++) mcf.add_edge(2 * k, i, 1, 0), mcf.add_edge(k + i, 2 * k + 1, 1, 0);
        for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) c[i][j] = rnd(-10, 10), mcf.add_edge(i, k + j, 1, c[i][j]);
        vector<int> p(k);
        iota(p.begin(), p.end(), 0);
        long long best = LLONG_MAX;
        do {
            long long s = 0;
            for (int i = 0; i < k; i++) s += c[i][p[i]];
            best = min(best, s);
        } while (next_permutation(p.begin(), p.end()));
        auto [f, cost] = mcf.flow(2 * k, 2 * k + 1);
        CHECK(f == k && cost == best);
    }
    // Bellman-Ford negative cycle
    for (int it = 0; it < 60; it++) {
        int n = rnd(1, 7), m = rnd(0, 12);
        vector<tuple<int, int, long long>> es;
        auto d = make_dist_matrix<long long>(n);
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            long long w = rnd(-5, 10);
            es.push_back({u, v, w});
            d[u][v] = min(d[u][v], w);
        }
        floyd_warshall(d);
        int s = rnd(0, n - 1);
        auto bf = bellman_ford(n, es, s);
        const long long BIG = numeric_limits<long long>::max() / 2;
        for (int v = 0; v < n; v++) {
            bool neg = false;  // v reachable through a vertex on a negative cycle reachable from s
            for (int x = 0; x < n; x++) if (d[s][x] < BIG && d[x][x] < 0 && d[x][v] < BIG) neg = true;
            CHECK(bf.neg_inf[v] == neg);
            if (!neg) CHECK(bf.dist[v] == (d[s][v] >= BIG ? numeric_limits<long long>::max() : d[s][v]));
        }
        bool any = false;
        for (int x = 0; x < n; x++) if (d[s][x] < BIG && d[x][x] < 0) any = true;
        CHECK(any == !bf.cycle.empty());
        if (!bf.cycle.empty()) {  // verify it really is a negative cycle
            long long tot = 0;
            bool ok = true;
            for (size_t i = 0; i < bf.cycle.size(); i++) {
                int a = bf.cycle[i], b = bf.cycle[(i + 1) % bf.cycle.size()];
                long long best = LLONG_MAX;
                for (auto [u, v, w] : es) if (u == a && v == b) best = min(best, w);
                if (best == LLONG_MAX) ok = false;
                else tot += best;
            }
            CHECK(ok && tot < 0);
        }
    }
    // Euler path validity
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 6), m = rnd(0, 8);
        bool directed = rnd(0, 1);
        EulerPath ep(n, directed);
        vector<pair<int, int>> es;
        for (int i = 0; i < m; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            ep.add_edge(u, v), es.push_back({u, v});
        }
        auto [ok, verts, eids] = ep.find();
        // brute force: try all edge orders and orientations
        bool brute = false;
        vector<int> p(m);
        iota(p.begin(), p.end(), 0);
        do {
            for (int orient = 0; orient < (directed ? 1 : (1 << m)) && !brute; orient++) {
                bool good = true;
                int cur = -1;
                for (int i = 0; i < m && good; i++) {
                    auto [u, v] = es[p[i]];
                    if (orient >> i & 1) swap(u, v);
                    if (cur != -1 && cur != u) good = false;
                    cur = v;
                }
                brute = good;
            }
        } while (!brute && next_permutation(p.begin(), p.end()));
        CHECK(ok == brute);
        if (ok) {
            CHECK((int)eids.size() == m && (int)verts.size() == m + 1);
            vector<bool> used(m, false);
            for (int i = 0; i < m; i++) {
                int e = eids[i];
                CHECK(!used[e]);
                used[e] = true;
                auto [u, v] = es[e];
                CHECK((u == verts[i] && v == verts[i + 1]) || (!directed && v == verts[i] && u == verts[i + 1]));
            }
        }
    }
    // grid bfs
    {
        vector<string> g = {"..#", ".##", "..."};
        auto dd = grid_bfs(g, 0, 0);
        CHECK(dd[2][2] == 4 && dd[0][2] == -1 && dd[0][1] == 1);
    }
}

using mint = ModInt<998244353>;
using mint7 = ModInt<1000000007>;

void test_math() {
    for (int it = 0; it < 200; it++) {
        long long a = rndll(-1e9, 1e9), b = rndll(-1e9, 1e9);
        mint x = a, y = b;
        long long M = 998244353;
        auto md = [&](long long v) { v %= M; return v < 0 ? v + M : v; };
        CHECK((x + y).val() == md(a + b) && (x - y).val() == md(a - b));
        CHECK((x * y).val() == (long long)((__int128)md(a) * md(b) % M));
        if (y != mint(0)) CHECK(x / y * y == x);
        CHECK(x.pow(M - 1) == mint(md(a) == 0 ? 0 : 1));
        DynamicModInt::set_mod(1000000006);  // not prime: inverse via ext gcd
        DynamicModInt z = 7;
        CHECK((z * z.inv()).val() == 1);
        long long e = rndll(0, 1e18), m = rndll(1, 1e18);
        long long base = rndll(0, 1e18);
        // pow_mod vs slow __int128 square-and-multiply
        __int128 r = 1, bb = base % m;
        for (long long ee = e; ee; ee >>= 1, bb = bb * bb % m) if (ee & 1) r = r * bb % m;
        CHECK(pow_mod(base, e, m) == (long long)(r % m));
        auto [g, px, py] = ext_gcd(a, b);
        CHECK(g == gcd(a, b) || g == -gcd(a, b));
        CHECK((__int128)a * px + (__int128)b * py == g);
        long long mm = rndll(2, 1000), aa = rndll(0, 2000);
        long long iv = inv_mod(aa, mm);
        if (gcd(aa, mm) == 1) CHECK(iv >= 0 && aa % mm * iv % mm == 1 % mm);
        else CHECK(iv == -1);
        CHECK(floor_div(a, b == 0 ? 1 : b) == (long long)floorl((long double)a / (b == 0 ? 1 : b)));
        CHECK(ceil_div(a, b == 0 ? 1 : b) == (long long)ceill((long double)a / (b == 0 ? 1 : b)));
    }
    // CRT brute
    for (int it = 0; it < 300; it++) {
        int k = rnd(1, 3);
        vector<long long> rs(k), ms(k);
        for (int i = 0; i < k; i++) ms[i] = rnd(1, 12), rs[i] = rnd(0, 20);
        auto [x, L] = crt(rs, ms);
        long long lcm_all = 1;
        for (auto v : ms) lcm_all = lcm(lcm_all, v);
        long long found = -1;
        for (long long c = 0; c < lcm_all && found == -1; c++) {
            bool ok = true;
            for (int i = 0; i < k; i++) ok &= c % ms[i] == rs[i] % ms[i];
            if (ok) found = c;
        }
        CHECK(x == found);
        if (found != -1) CHECK(L == lcm_all);
    }
    Sieve sv(2000);
    for (int v = 1; v <= 2000; v++) {
        int ph = 0;
        for (int i = 1; i <= v; i++) ph += gcd(i, v) == 1;
        CHECK(sv.phi[v] == ph && phi(v) == ph);
        bool pr = v > 1;
        for (int i = 2; i * i <= v; i++) if (v % i == 0) pr = false;
        CHECK(sv.is_prime(v) == pr && is_prime_u64(v) == pr);
        auto f1 = sv.factorize(v);
        auto f2 = factorize(v);
        CHECK(f1.size() == f2.size());
        vector<long long> dv;
        for (int i = 1; i <= v; i++) if (v % i == 0) dv.push_back(i);
        CHECK(divisors(v) == dv);
        auto sd = sv.divisors(v);
        CHECK(vector<long long>(sd.begin(), sd.end()) == dv);
        int mu = 1, x = v;
        for (int p = 2; p <= x; p++)
            if (x % p == 0) { int e = 0; while (x % p == 0) x /= p, e++; mu = e > 1 ? 0 : -mu; }
        CHECK(sv.mu[v] == mu);
    }
    {
        auto seg = segmented_sieve(1000000000000LL - 1000, 1000000000000LL);
        for (auto p : seg) CHECK(is_prime_u64(p));
        int cnt = 0;
        for (long long v = 1000000000000LL - 1000; v <= 1000000000000LL; v++) cnt += is_prime_u64(v);
        CHECK(cnt == (int)seg.size());
    }
    for (int it = 0; it < 200; it++) {
        unsigned long long n = rndll(1, 4e18);
        if (it % 3 == 0) n = (unsigned long long)rndll(1, 3e9) * (unsigned long long)rndll(1, 1e9);
        auto f = factor_u64(n);
        unsigned long long prod = 1;
        for (auto p : f) { CHECK(is_prime_u64(p)); prod *= p; }
        CHECK(prod == n);
    }
    CHECK(is_prime_u64(1000000007ULL) && is_prime_u64(18446744073709551557ULL) && !is_prime_u64(3215031751ULL));
    // discrete log brute
    for (int it = 0; it < 300; it++) {
        long long m = rnd(1, 60), a = rnd(0, 60), b = rnd(0, 60);
        long long expect = -1;
        for (long long x = 0; x <= 200 && expect == -1; x++) if (pow_mod(a, x, m) == b % m) expect = x;
        CHECK(discrete_log(a, b, m) == expect);
    }
    // combinatorics
    Combinatorics<mint> comb(100);
    vector<vector<long long>> pascal(101, vector<long long>(101, 0));
    for (int i = 0; i <= 100; i++) {
        pascal[i][0] = 1;
        for (int j = 1; j <= i; j++) pascal[i][j] = (pascal[i - 1][j - 1] + pascal[i - 1][j]) % 998244353;
    }
    for (int i = 0; i <= 100; i++) for (int j = 0; j <= 100; j++) CHECK(comb.C(i, j).val() == (unsigned)pascal[i][j]);
    CHECK(comb.catalan(5).val() == 42 && comb.inv(7) * mint(7) == mint(1) && comb.stars_and_bars(3, 2).val() == 4);
    {  // lucas vs exact pascal mod 13 (exact binomials via Pascal mod 13)
        vector<vector<int>> p13(101, vector<int>(101, 0));
        for (int i = 0; i <= 100; i++) { p13[i][0] = 1; for (int j = 1; j <= i; j++) p13[i][j] = (p13[i - 1][j - 1] + p13[i - 1][j]) % 13; }
        for (int i = 0; i <= 100; i++) for (int j = 0; j <= 100; j++) CHECK(lucas(i, j, 13) == p13[i][j]);
    }
    // matrix fibonacci
    {
        Matrix<mint7> M(2, 2);
        M[0][0] = 1, M[0][1] = 1, M[1][0] = 1;
        vector<long long> fib = {0, 1};
        for (int i = 2; i < 90; i++) fib.push_back((fib[i - 1] + fib[i - 2]) % 1000000007);
        for (int n = 0; n < 90; n++) CHECK(M.pow(n)[0][1].val() == fib[n]);
        auto v = M * vector<mint7>{1, 0};
        CHECK(v[0].val() == 1 && v[1].val() == 1);
    }
    // convolutions
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 200), m = rnd(1, 200);
        vector<long long> a(n), b(m);
        for (auto& v : a) v = rndll(0, 1e9);
        for (auto& v : b) v = rndll(0, 1e9);
        vector<long long> naive(n + m - 1, 0), naive7(n + m - 1, 0);
        vector<mint> am(a.begin(), a.end()), bm(b.begin(), b.end());
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                naive[i + j] = (naive[i + j] + a[i] % 998244353 * (b[j] % 998244353)) % 998244353;
                naive7[i + j] = (naive7[i + j] + a[i] % 1000000007 * (b[j] % 1000000007)) % 1000000007;
            }
        auto c = convolution(am, bm);
        for (int i = 0; i < n + m - 1; i++) CHECK(c[i].val() == naive[i]);
        auto c7 = convolution_mod(a, b, 1000000007);
        CHECK(c7 == naive7);
        vector<long long> sa(n), sb(m), ns(n + m - 1, 0);
        for (auto& v : sa) v = rnd(-1000, 1000);
        for (auto& v : sb) v = rnd(-1000, 1000);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) ns[i + j] += sa[i] * sb[j];
        CHECK(convolution_fft(sa, sb) == ns);
    }
    // xor basis brute
    for (int it = 0; it < 100; it++) {
        XorBasis<long long, 6> xb;
        vector<long long> vals;
        for (int i = 0, k = rnd(0, 6); i < k; i++) vals.push_back(rnd(0, 63)), xb.insert(vals.back());
        set<long long> span = {0};
        for (auto v : vals) { set<long long> nxt = span; for (auto s : span) nxt.insert(s ^ v); span = nxt; }
        CHECK((1 << xb.rank) == (int)span.size());
        int idx = 0;
        for (auto s : span) CHECK(xb.kth(idx++) == s);
        CHECK(xb.kth(idx) == -1);
        for (int x = 0; x < 64; x++) {
            CHECK(xb.can_make(x) == (span.count(x) > 0));
            long long best = 0;
            for (auto s : span) best = max(best, s ^ x);
            CHECK(xb.max_xor(x) == best);
        }
        CHECK(xb.min_xor_nonzero() == (span.size() > 1 ? *next(span.begin()) : 0));
    }
    // gauss: random systems mod p vs brute
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 3), m = rnd(1, 3);
        using M5 = ModInt<5>;
        vector<vector<M5>> A(n, vector<M5>(m));
        vector<M5> b(n);
        for (auto& row : A) for (auto& v : row) v = rnd(0, 4);
        for (auto& v : b) v = rnd(0, 4);
        int sols = 0;
        for (int mask = 0; mask < (int)pow(5, m); mask++) {
            vector<M5> x(m);
            for (int j = 0, t = mask; j < m; j++, t /= 5) x[j] = t % 5;
            bool ok = true;
            for (int i = 0; i < n; i++) { M5 s = 0; for (int j = 0; j < m; j++) s += A[i][j] * x[j]; ok &= s == b[i]; }
            sols += ok;
        }
        auto [status, x] = gauss(A, b);
        CHECK(status == (sols == 0 ? 0 : sols == 1 ? 1 : 2));
        if (status) for (int i = 0; i < n; i++) { M5 s = 0; for (int j = 0; j < m; j++) s += A[i][j] * x[j]; CHECK(s == b[i]); }
        if (n == m) {
            // determinant brute (permutations)
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            M5 det = 0;
            do {
                int inv = 0;
                for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += p[i] > p[j];
                M5 prod = 1;
                for (int i = 0; i < n; i++) prod *= A[i][p[i]];
                det += inv % 2 ? -prod : prod;
            } while (next_permutation(p.begin(), p.end()));
            CHECK(determinant(A) == det);
            CHECK((rank_of(A) == n) == (det != M5(0)));
        }
        // GF(2)
        vector<bitset<8>> rows(n);
        int sols2 = 0;
        for (auto& r : rows) for (int j = 0; j <= m; j++) r[j] = rnd(0, 1);
        for (int mask = 0; mask < (1 << m); mask++) {
            bool ok = true;
            for (auto& r : rows) { int s = 0; for (int j = 0; j < m; j++) s ^= r[j] & (mask >> j & 1); ok &= s == r[m]; }
            sols2 += ok;
        }
        auto [st2, x2] = gauss_xor(rows, m);
        CHECK(st2 == (sols2 == 0 ? 0 : sols2 == 1 ? 1 : 2));
    }
    {  // floating gauss
        vector<vector<double>> A = {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}};
        auto [st, x] = gauss(A, vector<double>{8, -11, -3});
        CHECK(st == 1 && fabs(x[0] - 2) < 1e-9 && fabs(x[1] - 3) < 1e-9 && fabs(x[2] + 1) < 1e-9);
        CHECK(fabs(determinant(A) + 1) < 1e-9);
    }
    // FWHT brute
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 16), m = rnd(1, 16);
        vector<long long> a(n), b(m);
        for (auto& v : a) v = rnd(-5, 5);
        for (auto& v : b) v = rnd(-5, 5);
        int N = 1;
        while (N < max(n, m)) N <<= 1;
        vector<long long> cx(N, 0), ca(N, 0), co(N, 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cx[i ^ j] += a[i] * b[j], ca[i & j] += a[i] * b[j], co[i | j] += a[i] * b[j];
        CHECK(xor_convolution(a, b) == cx && and_convolution(a, b) == ca && or_convolution(a, b) == co);
        vector<mint> am(a.begin(), a.end()), bm(b.begin(), b.end());
        auto xm = xor_convolution(am, bm);
        for (int i = 0; i < N; i++) CHECK(xm[i] == mint(cx[i]));
    }
}

void test_strings() {
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 30), alpha = rnd(1, 3);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rnd(0, alpha - 1));
        string p;
        for (int i = 0, m = rnd(1, 4); i < m; i++) p += char('a' + rnd(0, alpha - 1));
        vector<int> occ;
        for (int i = 0; i + (int)p.size() <= n; i++) if (s.compare(i, p.size(), p) == 0) occ.push_back(i);
        CHECK(kmp_find(s, p) == occ && z_find(s, p) == occ);
        auto pi = prefix_function(s);
        auto z = z_function(s);
        for (int i = 0; i < n; i++) {
            int best = 0;
            for (int k = 1; k <= i; k++) if (s.compare(0, k, s, i - k + 1, k) == 0) best = k;
            CHECK(pi[i] == best);
            int zz = 0;
            while (i + zz < n && s[zz] == s[i + zz]) zz++;
            CHECK(z[i] == zz);
        }
        auto po = prefix_occurrences(s);
        for (int k = 1; k <= n; k++) {
            int c = 0;
            for (int i = 0; i + k <= n; i++) c += s.compare(i, k, s, 0, k) == 0;
            CHECK(po[k] == c);
        }
        int per = n;
        for (int q = 1; q <= n; q++) { bool ok = true; for (int i = 0; i + q < n; i++) ok &= s[i] == s[i + q]; if (ok) { per = q; break; } }
        CHECK(smallest_period(s) == per);
        // hashing
        StringHash h(s);
        for (int q = 0; q < 30; q++) {
            int l1 = rnd(0, n - 1), len = rnd(0, n - l1), l2 = rnd(0, n - len);
            CHECK((h.get(l1, l1 + len) == h.get(l2, l2 + len)) == (s.compare(l1, len, s, l2, len) == 0));
            int i = rnd(0, n - 1), j = rnd(0, n - 1), L = 0;
            while (i + L < n && j + L < n && s[i + L] == s[j + L]) L++;
            CHECK(lcp(h, i, h, j) == L);
            int a = rnd(0, n), b = rnd(a, n), c = rnd(b, n);
            CHECK(StringHash::combine(h.get(a, b), h.get(b, c), c - b) == h.get(a, c));
        }
        // manacher
        Manacher man(s);
        long long pal = 0;
        int best = 0;
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r <= n; r++) {
                string t = s.substr(l, r - l), rt(t.rbegin(), t.rend());
                bool isp = t == rt;
                pal += isp;
                if (isp) best = max(best, r - l);
                CHECK(man.is_palindrome(l, r) == isp);
            }
        CHECK(man.count() == pal);
        auto [ls, lln] = man.longest();
        CHECK(lln == best);
        string lt = s.substr(ls, lln);
        CHECK(lt == string(lt.rbegin(), lt.rend()));
        // eertree
        PalindromicTree<26, 'a'> pt(s);
        set<string> dp;
        map<string, long long> pocc;
        for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) {
            string t = s.substr(l, r - l);
            if (t == string(t.rbegin(), t.rend())) dp.insert(t), pocc[t]++;
        }
        CHECK(pt.distinct() == (int)dp.size());
        auto oc = pt.occurrences();
        long long tot = 0;
        for (size_t v = 2; v < oc.size(); v++) tot += oc[v];
        CHECK(tot == pal);
        for (int i = 0; i < n; i++) {
            int c = 0;
            for (int l = 0; l <= i; l++) { string t = s.substr(l, i - l + 1); c += t == string(t.rbegin(), t.rend()); }
            CHECK(pt.ends_here[i] == c);
        }
        // suffix array
        SuffixArray sa(s);
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        CHECK(sa.sa == order);
        for (int i = 0; i + 1 < n; i++) {
            int L = 0;
            while (order[i] + L < n && order[i + 1] + L < n && s[order[i] + L] == s[order[i + 1] + L]) L++;
            CHECK(sa.lcp[i] == L);
        }
        set<string> subs;
        for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) subs.insert(s.substr(l, r - l));
        CHECK(sa.distinct_substrings() == (long long)subs.size());
        SuffixLCP slcp(sa);
        for (int q = 0; q < 20; q++) {
            int i = rnd(0, n - 1), j = rnd(0, n - 1), L = 0;
            while (i + L < n && j + L < n && s[i + L] == s[j + L]) L++;
            CHECK(slcp.query(i, j) == L);
        }
        // suffix automaton
        SuffixAutomaton<26, 'a'> sam(s);
        CHECK(sam.distinct_substrings() == (long long)subs.size());
        CHECK(sam.contains(p) == !occ.empty());
        CHECK(sam.occurrences(p) == (long long)occ.size());
        string t;
        for (int i = 0, m = rnd(1, 10); i < m; i++) t += char('a' + rnd(0, alpha - 1));
        int lcs = 0;
        for (int l = 0; l < (int)t.size(); l++) for (int r = l + 1; r <= (int)t.size(); r++) if (subs.count(t.substr(l, r - l))) lcs = max(lcs, r - l);
        auto [len, end] = sam.longest_common_substring(t);
        CHECK(len == lcs);
        if (len) CHECK(subs.count(t.substr(end - len, len)));
        // aho-corasick
        AhoCorasick<26, 'a'> ac;
        vector<string> pats;
        for (int k = 0, cnt = rnd(1, 5); k < cnt; k++) {
            string q;
            for (int i = 0, m = rnd(1, 3); i < m; i++) q += char('a' + rnd(0, alpha - 1));
            pats.push_back(q);
            ac.add(q);
        }
        ac.build();
        auto ce = ac.count_each(s);
        long long total = 0;
        for (size_t k = 0; k < pats.size(); k++) {
            long long c = 0;
            for (int i = 0; i + (int)pats[k].size() <= n; i++) c += s.compare(i, pats[k].size(), pats[k]) == 0;
            CHECK(ce[k] == c);
            total += c;
        }
        CHECK(ac.count_total(s) == total);
        // vector<int> versions
        vector<int> vs(s.begin(), s.end());
        CHECK(prefix_function(vs) == pi && z_function(vs) == z && SuffixArray(vs).sa == order);
    }
}

void test_dp() {
    for (int it = 0; it < 200; it++) {
        int n = rnd(0, 12);
        vector<int> a(n);
        for (auto& v : a) v = rnd(0, 6);
        int bs = 0, bn = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> sub;
            for (int i = 0; i < n; i++) if (mask >> i & 1) sub.push_back(a[i]);
            bool st = true, ns = true;
            for (size_t i = 1; i < sub.size(); i++) st &= sub[i - 1] < sub[i], ns &= sub[i - 1] <= sub[i];
            if (st) bs = max(bs, (int)sub.size());
            if (ns) bn = max(bn, (int)sub.size());
        }
        CHECK(lis_length(a) == bs && lis_length(a, false) == bn);
        for (bool strict : {true, false}) {
            auto idx = lis_indices(a, strict);
            CHECK((int)idx.size() == (strict ? bs : bn));
            for (size_t i = 1; i < idx.size(); i++) CHECK(idx[i - 1] < idx[i] && (strict ? a[idx[i - 1]] < a[idx[i]] : a[idx[i - 1]] <= a[idx[i]]));
            auto end = lis_ending_at(a, strict);
            for (int i = 0; i < n; i++) {
                int best = 1;
                for (int j = 0; j < i; j++)
                    if (strict ? a[j] < a[i] : a[j] <= a[i]) {
                        vector<int> pre(a.begin(), a.begin() + j + 1);
                        best = max(best, lis_ending_at(pre, strict)[j] + 1);
                    }
                CHECK(end[i] == best);
            }
        }
        // knapsack brute
        int k = rnd(0, 8), W = rnd(0, 20);
        vector<pair<int, long long>> items(k);
        vector<int> cnt(k);
        for (auto& [w, v] : items) w = rnd(1, 8), v = rnd(0, 20);
        for (auto& c : cnt) c = rnd(0, 3);
        long long b01 = 0;
        for (int mask = 0; mask < (1 << k); mask++) {
            long long w = 0, v = 0;
            for (int i = 0; i < k; i++) if (mask >> i & 1) w += items[i].first, v += items[i].second;
            if (w <= W) b01 = max(b01, v);
        }
        CHECK(knapsack_01(items, W) == b01);
        vector<long long> unb(W + 1, 0);
        for (int c = 1; c <= W; c++) for (auto [w, v] : items) if (w <= c) unb[c] = max(unb[c], unb[c - w] + v);
        CHECK(knapsack_unbounded(items, W) == *max_element(unb.begin(), unb.end()));
        long long bb = 0;
        function<void(int, long long, long long)> rec = [&](int i, long long w, long long v) {
            if (w > W) return;
            if (i == k) { bb = max(bb, v); return; }
            for (int c = 0; c <= cnt[i]; c++) rec(i + 1, w + c * items[i].first, v + c * items[i].second);
        };
        rec(0, 0, 0);
        CHECK(knapsack_bounded(items, cnt, W) == bb);
        vector<int> ws;
        for (auto [w, v] : items) ws.push_back(w);
        auto ss = subset_sum<64>(ws);
        auto cs = count_subsets<long long>(ws, 63);
        for (int s = 0; s < 64; s++) {
            int ways = 0;
            for (int mask = 0; mask < (1 << k); mask++) { int t = 0; for (int i = 0; i < k; i++) if (mask >> i & 1) t += ws[i]; ways += t == s; }
            CHECK(ss[s] == (ways > 0) && cs[s] == ways);
        }
    }
    // digit dp: digit sum divisible by k, and "no two equal adjacent digits"
    for (int it = 0; it < 200; it++) {
        long long N = rndll(0, 5000);
        int k = rnd(1, 9);
        long long expect = 0, expect2 = 0;
        for (long long x = 0; x <= N; x++) {
            string d = to_string(x);
            int s = 0;
            bool ok = true;
            for (size_t i = 0; i < d.size(); i++) s += d[i] - '0', ok &= i == 0 || d[i] != d[i - 1];
            expect += s % k == 0, expect2 += ok;
        }
        CHECK(digit_dp<long long>(to_string(N), k, 0, [&](int s, int d, bool) { return (s + d) % k; },
                                  [&](int s, bool) { return s == 0; }) == expect);
        // state = last digit + 1 (0 = nothing yet)
        CHECK(digit_dp<long long>(to_string(N), 11, 0, [&](int s, int d, bool) { return s == d + 1 ? -1 : d + 1; },
                                  [&](int, bool) { return true; }) == expect2);
    }
    CHECK(decrement_string("1000") == "999" && decrement_string("1") == "0" && decrement_string("0") == "-1");
    // bitmask dp
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 7);
        const long long INF = numeric_limits<long long>::max() / 2;
        vector<vector<long long>> c(n, vector<long long>(n, INF));
        vector<vector<int>> am(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && rnd(0, 3)) c[i][j] = rnd(1, 20), am[i][j] = 1;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        long long bp = INF, bc = INF, cntp = 0;
        do {
            long long s = 0;
            bool ok = true;
            for (int i = 0; i + 1 < n; i++) { if (c[p[i]][p[i + 1]] >= INF) ok = false; else s += c[p[i]][p[i + 1]]; }
            if (ok) bp = min(bp, s), cntp++;
            if (ok && p[0] == 0 && (n == 1 || c[p[n - 1]][0] < INF)) bc = min(bc, n == 1 ? 0 : s + c[p[n - 1]][0]);
        } while (next_permutation(p.begin(), p.end()));
        CHECK(tsp_path(c) == bp && tsp_cycle(c) == bc && count_hamiltonian_paths<long long>(am) == cntp);
        // partition items with weights into groups of total <= 10
        vector<int> w(n);
        for (auto& x : w) x = rnd(1, 10);
        int got = min_partition_into_groups(n, [&](int mask) { int s = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) s += w[i]; return s <= 10; });
        int brute = n;
        vector<int> grp(n, 0);
        function<void(int, int)> go = [&](int i, int used) {
            if (used >= brute) return;
            if (i == n) { brute = used; return; }
            for (int g = 0; g <= used; g++) {
                int s = w[i];
                for (int j = 0; j < i; j++) if (grp[j] == g) s += w[j];
                if (s <= 10) { grp[i] = g; go(i + 1, max(used, g + 1)); }
            }
        };
        go(0, 0);
        CHECK(got == brute);
    }
    // SOS
    for (int it = 0; it < 50; it++) {
        int n = rnd(0, 6);
        vector<long long> f(1 << n), sub(1 << n, 0), sup(1 << n, 0), mx(1 << n, LLONG_MIN);
        for (auto& v : f) v = rnd(-10, 10);
        for (int m = 0; m < (1 << n); m++)
            for (int s = 0; s < (1 << n); s++) {
                if ((s & m) == s) sub[m] += f[s], mx[m] = max(mx[m], f[s]);
                if ((s & m) == m) sup[m] += f[s];
            }
        auto g = f;
        subset_sum_transform(g);
        CHECK(g == sub);
        subset_sum_inverse(g);
        CHECK(g == f);
        g = f;
        superset_sum_transform(g);
        CHECK(g == sup);
        superset_sum_inverse(g);
        CHECK(g == f);
        g = f;
        sos_combine(g, [](long long a, long long b) { return max(a, b); });
        CHECK(g == mx);
    }
    // D&C opt + Knuth + CHT + aliens: partition array into k segments minimising sum of (segment sum)^2
    for (int it = 0; it < 60; it++) {
        int n = rnd(1, 15), k = rnd(1, n);
        vector<long long> a(n), pre(n + 1, 0);
        for (auto& v : a) v = rnd(1, 10);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        auto cost = [&](int l, int r) { return (pre[r] - pre[l]) * (pre[r] - pre[l]); };
        vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, LLONG_MAX / 4));
        dp[0][0] = 0;
        for (int j = 1; j <= k; j++)
            for (int i = 1; i <= n; i++)
                for (int p = 0; p < i; p++) dp[j][i] = min(dp[j][i], dp[j - 1][p] + cost(p, i));
        CHECK(divide_conquer_dp<long long>(n, k, cost) == dp[k][n]);
        auto solve = [&](long long lambda) {  // unlimited segments with reward lambda each
            vector<long long> best(n + 1, LLONG_MAX / 4);
            vector<int> used(n + 1, 0);
            best[0] = 0;
            for (int i = 1; i <= n; i++)
                for (int p = 0; p < i; p++) {
                    long long v = best[p] + cost(p, i) - lambda;
                    if (v < best[i] || (v == best[i] && used[p] + 1 > used[i])) best[i] = v, used[i] = used[p] + 1;
                }
            return make_pair(best[n], used[n]);
        };
        CHECK(aliens(k, -1000000, 1000000, solve) == dp[k][n]);
        // CHT on the same unlimited-segment DP (each segment costs C + sum^2)
        long long C = rnd(0, 50);
        vector<long long> f(n + 1, LLONG_MAX / 4);
        f[0] = 0;
        for (int i = 1; i <= n; i++) for (int p = 0; p < i; p++) f[i] = min(f[i], f[p] + cost(p, i) + C);
        MonotoneCHT<long long> cht;
        vector<long long> g(n + 1);
        g[0] = 0;
        // f[i] = pre_i^2 + C + min_p ( -2 pre_p * pre_i + f[p] + pre_p^2 )
        cht.add(-2 * pre[0], g[0] + pre[0] * pre[0]);
        for (int i = 1; i <= n; i++) {
            g[i] = cht.query(pre[i]) + pre[i] * pre[i] + C;
            cht.add(-2 * pre[i], g[i] + pre[i] * pre[i]);
        }
        CHECK(g[n] == f[n]);
        // Knuth: optimal merge of adjacent piles
        vector<vector<long long>> md(n + 1, vector<long long>(n + 1, 0));
        for (int len = 2; len <= n; len++)
            for (int l = 0; l + len <= n; l++) {
                int r = l + len;
                md[l][r] = LLONG_MAX;
                for (int m = l + 1; m < r; m++) md[l][r] = min(md[l][r], md[l][m] + md[m][r] + pre[r] - pre[l]);
            }
        CHECK(knuth_dp<long long>(n, [&](int l, int r) { return pre[r] - pre[l]; }) == md[0][n]);
    }
}

void test_geometry() {
    using P = Point<long long>;
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 15);
        vector<P> pts(n);
        for (auto& p : pts) p = P(rnd(-5, 5), rnd(-5, 5));
        auto hull = convex_hull(pts);
        // every point inside or on hull; hull is strictly convex & ccw
        int h = hull.size();
        if (h >= 3) {
            for (int i = 0; i < h; i++) CHECK(orientation(hull[i], hull[(i + 1) % h], hull[(i + 2) % h]) > 0);
            for (auto& p : pts) CHECK(in_convex_polygon(p, hull) >= 0 && point_in_polygon(p, hull) >= 0);
            CHECK(polygon_area2(hull) > 0);
        }
        long long d2 = 0;
        for (auto& a : pts) for (auto& b : pts) d2 = max(d2, (a - b).norm2());
        if (h) CHECK(diameter2(hull) == d2);
        // hull with collinear: contains every point of pts that lies on the boundary
        auto hc = convex_hull(pts, true);
        if (h >= 3) {
            int onb = 0;
            set<P> uniq(pts.begin(), pts.end());
            for (auto& p : uniq) onb += in_convex_polygon(p, hull) == 0;
            CHECK((int)hc.size() == onb);
        }
        // random queries: convex vs general point-in-polygon
        if (h >= 3)
            for (int q = 0; q < 10; q++) {
                P p(rnd(-6, 6), rnd(-6, 6));
                CHECK(in_convex_polygon(p, hull) == point_in_polygon(p, hull));
            }
        // segment intersection vs brute (sampling lattice points is not exact, use parametric with rationals)
        P a(rnd(-5, 5), rnd(-5, 5)), b(rnd(-5, 5), rnd(-5, 5)), c(rnd(-5, 5), rnd(-5, 5)), d(rnd(-5, 5), rnd(-5, 5));
        bool brute = false;
        // check intersection with exact arithmetic: sample t = i/120 on ab (dense enough for small coords), plus endpoints
        for (int i = 0; i <= 240 && !brute; i++) {
            // point a + (b-a) * i/240 lies on cd ?
            long long X = a.x * 240 + (b.x - a.x) * i, Y = a.y * 240 + (b.y - a.y) * i;
            P q(X, Y), c2 = c * 240, d2p = d * 240;
            brute = on_segment(q, c2, d2p);
        }
        if (segments_intersect(a, b, c, d) != brute) {
            // non-lattice crossing: confirm with proper-crossing test
            int o1 = orientation(a, b, c), o2 = orientation(a, b, d), o3 = orientation(c, d, a), o4 = orientation(c, d, b);
            CHECK(o1 * o2 < 0 && o3 * o4 < 0);
        }
    }
    {
        Point<long double> a(0, 0), b(2, 2), c(0, 2), d(2, 0);
        auto x = line_intersection(a, b, c, d);
        CHECK(fabsl(x.x - 1) < 1e-12 && fabsl(x.y - 1) < 1e-12);
        CHECK(fabsl(dist_point_segment(Point<long double>(0, 3), a, b) - sqrtl(4.5)) < 1e-12);
        vector<P> v = {P(1, 0), P(0, 1), P(-1, 0), P(0, -1), P(1, 1), P(-1, -1)};
        sort(v.begin(), v.end(), angle_less<long long>);
        CHECK(v[0] == P(1, 0) && v[1] == P(1, 1) && v[2] == P(0, 1) && v[5] == P(0, -1));
    }
}

void test_fast_io_compiles() {
    // fast I/O is exercised in tools/run_tests.sh with real input; here we only format a few values.
    (void)&fio::read<int>;
}

int main() {
    test_basics();
    test_data_structures();
    test_trees();
    test_graphs();
    test_math();
    test_strings();
    test_dp();
    test_geometry();
    test_fast_io_compiles();
    cerr << checks << " checks, " << failures << " failures\n";
    return failures ? 1 : 0;
}
