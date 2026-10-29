// Factorials, inverse factorials and binomial coefficients modulo a prime. O(N) precompute, O(1) per query.
//
//   using mint = ModInt<998244353>;
//   Combinatorics<mint> comb(1000000);
//   comb.C(n, k)  comb.P(n, k)  comb.fact[n]  comb.inv_fact[n]  comb.inv(n)
//   comb.catalan(n)  comb.stars_and_bars(n, k)   // ways to put n identical balls into k boxes
//   lucas(n, k, p)  -> C(n, k) mod small prime p for HUGE n (n, k up to 1e18)
// Requires: ModInt (05_math/modint/modint.cpp) or any type with +, *, / and construction from int.
template <class Mint>
struct Combinatorics {
    std::vector<Mint> fact, inv_fact;

    explicit Combinatorics(int max_n) : fact(max_n + 1), inv_fact(max_n + 1) {
        fact[0] = 1;
        for (int i = 1; i <= max_n; i++) fact[i] = fact[i - 1] * Mint(i);
        inv_fact[max_n] = Mint(1) / fact[max_n];
        for (int i = max_n; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * Mint(i);  // 1/(i-1)! = i/i!
    }

    Mint C(long long n, long long k) const {
        if (k < 0 || k > n || n < 0) return Mint(0);
        return fact[n] * inv_fact[k] * inv_fact[n - k];
    }
    Mint P(long long n, long long k) const {
        if (k < 0 || k > n || n < 0) return Mint(0);
        return fact[n] * inv_fact[n - k];
    }
    Mint inv(int n) const { return inv_fact[n] * fact[n - 1]; }  // 1/n for n >= 1
    Mint catalan(int n) const { return C(2 * n, n) - C(2 * n, n + 1); }
    Mint stars_and_bars(int n, int k) const { return k == 0 ? Mint(n == 0 ? 1 : 0) : C(n + k - 1, k - 1); }
};

// C(n, k) mod p for prime p (small, e.g. p <= 1e6) and huge n, k.
inline long long lucas(long long n, long long k, long long p) {
    auto small_c = [&](long long a, long long b) -> long long {
        if (b < 0 || b > a) return 0;
        long long num = 1, den = 1;
        for (long long i = 0; i < b; i++) num = num * ((a - i) % p) % p, den = den * ((i + 1) % p) % p;
        long long e = p - 2, inv = 1;
        for (; e; e >>= 1, den = den * den % p) if (e & 1) inv = inv * den % p;
        return num * inv % p;
    };
    long long res = 1;
    while (n || k) {
        res = res * small_c(n % p, k % p) % p;
        if (res == 0) return 0;
        n /= p, k /= p;
    }
    return res;
}
