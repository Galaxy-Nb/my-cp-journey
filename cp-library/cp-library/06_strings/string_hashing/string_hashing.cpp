// Polynomial rolling hash modulo 2^61 - 1 with a random base (practically collision-free, anti-hack).
// Compare any two substrings in O(1) after O(n) preprocessing.
//
//   StringHash h(s);                 // s: std::string or std::vector<int/long long>
//   h.get(l, r)                      // hash of s[l..r)
//   h.get(l1, r1) == h.get(l2, r2)   // substring equality
//   StringHash::combine(hash_a, hash_b, len_b)   // hash of a + b
//   lcp(h1, i, h2, j)                // longest common prefix of s1[i..] and s2[j..] in O(log n)
struct StringHash {
    using u64 = unsigned long long;
    static constexpr u64 MOD = (1ULL << 61) - 1;
    static u64 base() {
        static const u64 b = std::mt19937_64(std::chrono::steady_clock::now().time_since_epoch().count())() % (MOD - 1000) + 500;
        return b;
    }
    static u64 mul(u64 a, u64 b) {
        unsigned __int128 c = (unsigned __int128)a * b;
        u64 r = (u64)(c & MOD) + (u64)(c >> 61);
        return r >= MOD ? r - MOD : r;
    }
    static u64 add(u64 a, u64 b) { a += b; return a >= MOD ? a - MOD : a; }
    static u64 sub(u64 a, u64 b) { return a >= b ? a - b : a + MOD - b; }

    std::vector<u64> pre, pw;

    template <class Seq>
    explicit StringHash(const Seq& s) : pre(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); i++) {
            u64 c = (u64)((long long)s[i] % (long long)MOD + (long long)MOD) % MOD + 1;  // +1: never map to 0
            pre[i + 1] = add(mul(pre[i], base()), c);
            pw[i + 1] = mul(pw[i], base());
        }
    }
    int size() const { return (int)pre.size() - 1; }
    u64 get(int l, int r) const { return sub(pre[r], mul(pre[l], pw[r - l])); }

    static u64 power(int k) {
        u64 r = 1, b = base();
        for (; k; k >>= 1, b = mul(b, b))
            if (k & 1) r = mul(r, b);
        return r;
    }
    static u64 combine(u64 a, u64 b, int len_b) { return add(mul(a, power(len_b)), b); }
};

inline int lcp(const StringHash& a, int i, const StringHash& b, int j) {
    int lo = 0, hi = std::min(a.size() - i, b.size() - j);
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (a.get(i, i + mid) == b.get(j, j + mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}
