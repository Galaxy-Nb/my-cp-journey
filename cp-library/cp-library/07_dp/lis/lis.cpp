// Longest Increasing Subsequence in O(n log n), with reconstruction.
//   lis_length(a)               -> length of the longest STRICTLY increasing subsequence
//   lis_length(a, false)        -> longest NON-DECREASING subsequence
//   lis_indices(a, strict)      -> indices of one optimal subsequence
//   lis_ending_at(a, strict)    -> best[i] = longest such subsequence ending exactly at i
template <class T>
int lis_length(const std::vector<T>& a, bool strict = true) {
    std::vector<T> tails;  // tails[k] = smallest possible last value of an increasing subsequence of length k+1
    for (const T& x : a) {
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), x) : std::upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return (int)tails.size();
}

template <class T>
std::vector<int> lis_ending_at(const std::vector<T>& a, bool strict = true) {
    std::vector<T> tails;
    std::vector<int> best(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), a[i]) : std::upper_bound(tails.begin(), tails.end(), a[i]);
        best[i] = int(it - tails.begin()) + 1;
        if (it == tails.end()) tails.push_back(a[i]);
        else *it = a[i];
    }
    return best;
}

template <class T>
std::vector<int> lis_indices(const std::vector<T>& a, bool strict = true) {
    int n = (int)a.size();
    std::vector<int> tail_idx, parent(n, -1);
    auto less = [&](const T& x, const T& y) { return strict ? x < y : !(y < x); };  // may x come before y?
    for (int i = 0; i < n; i++) {
        // first position whose tail cannot precede a[i]
        int lo = 0, hi = (int)tail_idx.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (less(a[tail_idx[mid]], a[i])) lo = mid + 1;
            else hi = mid;
        }
        if (lo > 0) parent[i] = tail_idx[lo - 1];
        if (lo == (int)tail_idx.size()) tail_idx.push_back(i);
        else tail_idx[lo] = i;
    }
    std::vector<int> res;
    for (int v = tail_idx.empty() ? -1 : tail_idx.back(); v != -1; v = parent[v]) res.push_back(v);
    std::reverse(res.begin(), res.end());
    return res;
}
