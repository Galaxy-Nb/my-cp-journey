// Number theory toolkit (all 64-bit safe through __int128 where needed).
//   mul_mod(a, b, m), pow_mod(a, e, m)
//   ext_gcd(a, b) -> {g, x, y} with a*x + b*y = g
//   inv_mod(a, m) -> inverse of a mod m (any m, needs gcd(a, m) = 1), -1 if none
//   crt(remainders, moduli) -> {x, lcm} with x ≡ r_i (mod m_i), or {-1, -1} if impossible (moduli may share factors)
//   phi(n)                 -> Euler's totient, O(sqrt n)
//   divisors(n)            -> all divisors sorted, O(sqrt n)
//   factorize(n)           -> {(prime, exponent)}, O(sqrt n)
//   discrete_log(a, b, m)  -> smallest x >= 0 with a^x ≡ b (mod m), or -1   (baby-step giant-step, O(sqrt m))
//   floor_div / ceil_div   -> correct for negative numbers too
inline long long mul_mod(long long a, long long b, long long m) { return (long long)((__int128)a * b % m); }

inline long long pow_mod(long long a, long long e, long long m) {
    long long r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    for (; e > 0; e >>= 1, a = mul_mod(a, a, m))
        if (e & 1) r = mul_mod(r, a, m);
    return r;
}

inline std::tuple<long long, long long, long long> ext_gcd(long long a, long long b) {
    long long x0 = 1, y0 = 0, x1 = 0, y1 = 1;
    while (b) {
        long long q = a / b;
        std::tie(a, b) = std::make_pair(b, a - q * b);
        std::tie(x0, x1) = std::make_pair(x1, x0 - q * x1);
        std::tie(y0, y1) = std::make_pair(y1, y0 - q * y1);
    }
    return {a, x0, y0};
}

inline long long inv_mod(long long a, long long m) {
    auto [g, x, y] = ext_gcd(((a % m) + m) % m, m);
    (void)y;
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

inline std::pair<long long, long long> crt(const std::vector<long long>& r, const std::vector<long long>& m) {
    long long x = 0, M = 1;  // current solution: x mod M
    for (size_t i = 0; i < r.size(); i++) {
        long long ri = ((r[i] % m[i]) + m[i]) % m[i];
        auto [g, p, q] = ext_gcd(M, m[i]);
        (void)q;
        if ((ri - x) % g != 0) return {-1, -1};
        long long step = m[i] / g;
        long long k = (long long)((__int128)((ri - x) / g) * p % step);  // x + M*k ≡ ri (mod m_i)
        if (k < 0) k += step;
        long long newM = M * step;
        x = (long long)(((__int128)x + (__int128)M * k) % newM);
        M = newM;
    }
    return {x, M};
}

inline long long phi(long long n) {
    long long res = n;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            res -= res / p;
        }
    if (n > 1) res -= res / n;
    return res;
}

inline std::vector<long long> divisors(long long n) {
    std::vector<long long> small, big;
    for (long long d = 1; d * d <= n; d++)
        if (n % d == 0) {
            small.push_back(d);
            if (d != n / d) big.push_back(n / d);
        }
    small.insert(small.end(), big.rbegin(), big.rend());
    return small;
}

inline std::vector<std::pair<long long, int>> factorize(long long n) {
    std::vector<std::pair<long long, int>> f;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) n /= p, e++;
            f.push_back({p, e});
        }
    if (n > 1) f.push_back({n, 1});
    return f;
}

inline long long discrete_log(long long a, long long b, long long m) {
    a %= m, b %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;
    if (m == 1) return 0;
    // reduce to the coprime case
    long long k = 1, add = 0;
    for (long long g; (g = std::gcd(a, m)) > 1;) {
        if (b == k) return add;
        if (b % g) return -1;
        b /= g, m /= g, add++;
        k = mul_mod(k, a / g, m);
    }
    long long n = (long long)std::sqrt((long double)m) + 1;
    std::unordered_map<long long, long long> giant;
    long long an = pow_mod(a, n, m), cur = k;
    for (long long p = 1; p <= n; p++) {
        cur = mul_mod(cur, an, m);
        if (!giant.count(cur)) giant[cur] = p;
    }
    long long best = -1;
    cur = b;
    for (long long q = 0; q <= n; q++) {
        auto it = giant.find(cur);
        if (it != giant.end()) {
            long long cand = it->second * n - q + add;
            if (best == -1 || cand < best) best = cand;
        }
        cur = mul_mod(cur, a, m);
    }
    return best;
}

inline long long floor_div(long long a, long long b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }
inline long long ceil_div(long long a, long long b) { return a / b + ((a % b != 0) && ((a < 0) == (b < 0))); }
