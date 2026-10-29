// Prefix function (KMP). O(n).
//   prefix_function(s)[i] = length of the longest proper prefix of s[0..i] that is also a suffix of it
//   kmp_find(text, pattern) -> all starting positions of pattern in text, O(|text| + |pattern|)
//   prefix_occurrences(s)   -> cnt[k] = how many times the prefix of length k occurs in s (k = 1..n)
//   smallest_period(s)      -> smallest p such that s[i] == s[i + p] for all valid i
// Works with std::string or std::vector<T>.
template <class Seq>
std::vector<int> prefix_function(const Seq& s) {
    int n = (int)s.size();
    std::vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];  // fall back to the next shorter border
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

template <class Seq>
std::vector<int> kmp_find(const Seq& text, const Seq& pattern) {
    std::vector<int> res;
    int m = (int)pattern.size();
    if (m == 0) return res;
    std::vector<int> pi = prefix_function(pattern);
    for (int i = 0, k = 0; i < (int)text.size(); i++) {
        while (k > 0 && text[i] != pattern[k]) k = pi[k - 1];
        if (text[i] == pattern[k]) k++;
        if (k == m) res.push_back(i - m + 1), k = pi[k - 1];
    }
    return res;
}

template <class Seq>
std::vector<int> prefix_occurrences(const Seq& s) {
    int n = (int)s.size();
    std::vector<int> pi = prefix_function(s), cnt(n + 1, 0);
    for (int i = 0; i < n; i++) cnt[pi[i]]++;
    for (int k = n - 1; k > 0; k--) cnt[pi[k - 1]] += cnt[k];
    for (int k = 0; k <= n; k++) cnt[k]++;
    cnt[0] = 0;
    return cnt;
}

template <class Seq>
int smallest_period(const Seq& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    return n - prefix_function(s).back();
}
