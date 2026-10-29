// Z-function. O(n).
//   z_function(s)[i] = length of the longest common prefix of s and s[i..]   (z[0] = n by convention)
//   z_find(text, pattern) -> all starting positions of pattern in text
template <class Seq>
std::vector<int> z_function(const Seq& s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    if (n) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {  // [l, r) = rightmost segment matching a prefix
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

template <class Seq>
std::vector<int> z_find(const Seq& text, const Seq& pattern) {
    int m = (int)pattern.size(), n = (int)text.size();
    std::vector<int> res;
    if (m == 0 || m > n) return res;
    std::vector<typename Seq::value_type> joined(pattern.begin(), pattern.end());
    joined.insert(joined.end(), text.begin(), text.end());
    std::vector<int> z = z_function(joined);
    for (int i = 0; i + m <= n; i++)
        if (z[m + i] >= m) res.push_back(i);
    return res;
}
