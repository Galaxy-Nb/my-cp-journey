// Primality test and factorization for 64-bit numbers.
//   is_prime_u64(n)   deterministic Miller-Rabin, ~O(7 * log n) multiplications
//   factor_u64(n)     sorted list of prime factors with repetition (Pollard's rho, Brent), ~O(n^(1/4))
//   factor_pairs(n)   {(prime, exponent)}
namespace pollard {
using u64 = unsigned long long;
using u128 = unsigned __int128;

inline u64 mul(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
inline u64 power(u64 a, u64 e, u64 m) {
    u64 r = 1;
    for (a %= m; e; e >>= 1, a = mul(a, a, m))
        if (e & 1) r = mul(r, a, m);
    return r;
}

inline bool is_prime_u64(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, s++;
    // These 7 bases are proven to be enough for every n < 2^64.
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        u64 x = power(a % n, d, n);
        if (a % n == 0 || x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mul(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

inline u64 rho(u64 n) {
    if (n % 2 == 0) return 2;
    static std::mt19937_64 rng(712367);
    while (true) {
        u64 c = rng() % (n - 1) + 1, y = rng() % n, g = 1, q = 1, x = 0, ys = 0;
        auto f = [&](u64 v) { return (mul(v, v, n) + c) % n; };
        const int M = 128;
        for (u64 r = 1; g == 1; r <<= 1) {  // Brent's cycle detection with batched gcds
            x = y;
            for (u64 i = 0; i < r; i++) y = f(y);
            for (u64 k = 0; k < r && g == 1; k += M) {
                ys = y;
                for (u64 i = 0; i < M && i < r - k; i++) y = f(y), q = mul(q, x > y ? x - y : y - x, n);
                g = std::gcd(q, n);
            }
        }
        if (g == n) {
            do ys = f(ys), g = std::gcd(x > ys ? x - ys : ys - x, n);
            while (g == 1);
        }
        if (g != n) return g;
    }
}

inline void factor_rec(u64 n, std::vector<u64>& out) {
    if (n == 1) return;
    if (is_prime_u64(n)) { out.push_back(n); return; }
    u64 d = rho(n);
    factor_rec(d, out);
    factor_rec(n / d, out);
}
}  // namespace pollard

inline bool is_prime_u64(unsigned long long n) { return pollard::is_prime_u64(n); }

inline std::vector<unsigned long long> factor_u64(unsigned long long n) {
    std::vector<unsigned long long> res;
    res.reserve(64);  // a 64-bit number has at most 63 prime factors
    for (unsigned long long p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL})
        while (n % p == 0) res.push_back(p), n /= p;
    pollard::factor_rec(n, res);
    std::sort(res.begin(), res.end());
    return res;
}

inline std::vector<std::pair<unsigned long long, int>> factor_pairs(unsigned long long n) {
    const std::vector<unsigned long long> f = factor_u64(n);
    std::vector<std::pair<unsigned long long, int>> res;
    for (size_t i = 0; i < f.size(); i++) {
        if (!res.empty() && res.back().first == f[i]) res.back().second++;
        else res.push_back({f[i], 1});
    }
    return res;
}
