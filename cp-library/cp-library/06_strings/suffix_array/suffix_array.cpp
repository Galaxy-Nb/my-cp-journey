// Suffix array (prefix doubling + radix sort, O(n log n)) and LCP array (Kasai, O(n)).
//
//   SuffixArray sa(s);            // s: std::string or std::vector<int>
//   sa.sa[i]    -> start of the i-th smallest suffix
//   sa.rank[p]  -> position of suffix p in sa
//   sa.lcp[i]   -> LCP of suffixes sa[i] and sa[i+1]   (size n-1)
//   sa.distinct_substrings()
//   sa.lcp_query(p, q) -> LCP of suffixes starting at p and q in O(1)  (calls build_lcp_table() once)
// Requires: SparseTable (02_data_structures/sparse_table/sparse_table.cpp) only for lcp_query.
struct SuffixArray {
    int n;
    std::vector<int> sa, rank, lcp;

    template <class Seq>
    explicit SuffixArray(const Seq& s) : n((int)s.size()), sa(n), rank(n) {
        if (n == 0) return;
        std::vector<int> vals(s.begin(), s.end()), sorted_vals = vals;
        std::sort(sorted_vals.begin(), sorted_vals.end());
        sorted_vals.erase(std::unique(sorted_vals.begin(), sorted_vals.end()), sorted_vals.end());
        for (int i = 0; i < n; i++) rank[i] = int(std::lower_bound(sorted_vals.begin(), sorted_vals.end(), vals[i]) - sorted_vals.begin());
        std::iota(sa.begin(), sa.end(), 0);
        std::sort(sa.begin(), sa.end(), [&](int a, int b) { return rank[a] < rank[b]; });
        std::vector<int> tmp(n), cnt(std::max(n, (int)sorted_vals.size()) + 1), sa2(n);
        for (int k = 1;; k <<= 1) {
            // sort by (rank[i], rank[i+k]) : second key first via shifting, then stable counting sort by first key
            int p = 0;
            for (int i = n - k; i < n; i++) sa2[p++] = i;  // suffixes with empty second half come first
            for (int i = 0; i < n; i++) if (sa[i] >= k) sa2[p++] = sa[i] - k;
            std::fill(cnt.begin(), cnt.end(), 0);
            for (int i = 0; i < n; i++) cnt[rank[i]]++;
            for (size_t i = 1; i < cnt.size(); i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rank[sa2[i]]]] = sa2[i];
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                int a = sa[i - 1], b = sa[i];
                bool same = rank[a] == rank[b] && (a + k < n ? rank[a + k] : -1) == (b + k < n ? rank[b + k] : -1);
                tmp[b] = tmp[a] + (same ? 0 : 1);
            }
            rank.swap(tmp);
            if (rank[sa[n - 1]] == n - 1) break;  // all ranks distinct: done
        }
        // Kasai
        lcp.assign(std::max(0, n - 1), 0);
        for (int i = 0, h = 0; i < n; i++) {
            if (rank[i] == n - 1) { h = 0; continue; }
            int j = sa[rank[i] + 1];
            while (i + h < n && j + h < n && vals[i + h] == vals[j + h]) h++;
            lcp[rank[i]] = h;
            if (h) h--;
        }
    }

    long long distinct_substrings() const {
        long long total = 1LL * n * (n + 1) / 2;
        for (int x : lcp) total -= x;
        return total;
    }
};

// O(1) LCP of any two suffixes. Build once: SuffixLCP q(sa);  q.query(p1, p2)
struct SuffixLCP {
    const SuffixArray& sa;
    SparseTable<int, int (*)(int, int)> st;
    static int min_int(int a, int b) { return a < b ? a : b; }
    explicit SuffixLCP(const SuffixArray& s)
        : sa(s), st(s.lcp.empty() ? std::vector<int>{0} : s.lcp, &SuffixLCP::min_int) {}
    int query(int p, int q) const {
        if (p == q) return sa.n - p;
        int a = sa.rank[p], b = sa.rank[q];
        if (a > b) std::swap(a, b);
        return st.query(a, b);
    }
};
