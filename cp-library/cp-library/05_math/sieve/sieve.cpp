// Linear sieve up to N in O(N): primes, smallest prime factor, Euler phi, Mobius.
//
//   Sieve sv(10000000);
//   sv.is_prime(x)  sv.primes  sv.spf[x]  sv.phi[x]  sv.mu[x]
//   sv.factorize(x) -> {(p, e)} in O(log x)     sv.divisors(x)
//   segmented_sieve(L, R) -> primes in [L, R] (R up to ~1e12, R - L up to ~1e7)
struct Sieve {
    int n;
    std::vector<int> spf, primes, phi, mu;

    explicit Sieve(int n_) : n(n_), spf(n_ + 1, 0), phi(n_ + 1, 0), mu(n_ + 1, 0) {
        if (n >= 1) phi[1] = 1, mu[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) spf[i] = i, primes.push_back(i), phi[i] = i - 1, mu[i] = -1;
            for (int p : primes) {
                long long x = 1LL * i * p;
                if (p > spf[i] || x > n) break;  // every composite is crossed exactly once, by its smallest prime
                spf[x] = p;
                if (p == spf[i]) {
                    phi[x] = phi[i] * p;
                    mu[x] = 0;
                } else {
                    phi[x] = phi[i] * (p - 1);
                    mu[x] = -mu[i];
                }
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }

    std::vector<std::pair<int, int>> factorize(int x) const {
        std::vector<std::pair<int, int>> f;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            f.push_back({p, e});
        }
        return f;
    }

    std::vector<int> divisors(int x) const {
        std::vector<int> d = {1};
        for (auto [p, e] : factorize(x)) {
            int sz = (int)d.size();
            long long pw = 1;
            for (int k = 1; k <= e; k++) {
                pw *= p;
                for (int i = 0; i < sz; i++) d.push_back(int(d[i] * pw));
            }
        }
        std::sort(d.begin(), d.end());
        return d;
    }
};

inline std::vector<long long> segmented_sieve(long long L, long long R) {
    if (R < 2) return {};
    L = std::max(L, 2LL);
    long long lim = (long long)std::sqrt((long double)R) + 1;
    std::vector<bool> small(lim + 1, true), mark(R - L + 1, true);
    for (long long i = 2; i <= lim; i++) {
        if (!small[i]) continue;
        for (long long j = i * i; j <= lim; j += i) small[j] = false;
        for (long long j = std::max(i * i, (L + i - 1) / i * i); j <= R; j += i) mark[j - L] = false;
    }
    std::vector<long long> res;
    for (long long x = L; x <= R; x++) if (mark[x - L]) res.push_back(x);
    return res;
}
