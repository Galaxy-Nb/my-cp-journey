// Manacher's algorithm: all palindromic substrings in O(n).
//   Manacher m(s);
//   m.odd[i]   -> number of odd palindromes centred at i  (longest has length 2*odd[i]-1)
//   m.even[i]  -> number of even palindromes centred between i-1 and i (longest has length 2*even[i])
//   m.is_palindrome(l, r)   -> is s[l..r) a palindrome? O(1)
//   m.longest()             -> {start, length} of a longest palindromic substring
//   m.count()               -> total number of palindromic substrings
template <class Seq>
struct Manacher {
    int n;
    std::vector<int> odd, even;

    explicit Manacher(const Seq& s) : n((int)s.size()), odd(n), even(n) {
        for (int i = 0, l = 0, r = -1; i < n; i++) {  // [l, r] = rightmost known odd palindrome
            int k = (i > r) ? 1 : std::min(odd[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            odd[i] = k;
            if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
        }
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : std::min(even[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            even[i] = k;
            if (i + k - 1 > r) l = i - k, r = i + k - 1;
        }
    }

    bool is_palindrome(int l, int r) const {
        int len = r - l;
        if (len <= 1) return true;
        if (len % 2) return 2 * odd[(l + r) / 2] - 1 >= len;
        return 2 * even[(l + r) / 2] >= len;
    }
    std::pair<int, int> longest() const {
        int start = 0, best = n ? 1 : 0;
        for (int i = 0; i < n; i++) {
            if (2 * odd[i] - 1 > best) best = 2 * odd[i] - 1, start = i - odd[i] + 1;
            if (2 * even[i] > best) best = 2 * even[i], start = i - even[i];
        }
        return {start, best};
    }
    long long count() const {
        long long c = 0;
        for (int i = 0; i < n; i++) c += odd[i] + even[i];
        return c;
    }
};
template <class Seq> Manacher(const Seq&) -> Manacher<Seq>;
