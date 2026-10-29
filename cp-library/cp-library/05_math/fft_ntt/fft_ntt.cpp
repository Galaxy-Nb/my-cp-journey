// Fast polynomial multiplication (convolution).
//   convolution(a, b)       a, b are vector<ModInt<P>> with an NTT-friendly prime P (998244353, ...)  O(n log n)
//   convolution_fft(a, b)   integer vectors via complex FFT; exact while results stay below ~1e15
//   convolution_mod(a, b, m) any modulus m (e.g. 1e9+7) using 3 NTT primes + CRT
// result[k] = sum over i + j = k of a[i] * b[j], size = |a| + |b| - 1.
// Requires: ModInt (05_math/modint/modint.cpp)
namespace ntt_detail {
template <class Mint>
constexpr Mint primitive_root() {
    // works for 998244353, 167772161, 469762049, 754974721 (all have primitive root 3, except 754974721 -> 11)
    return Mint::mod() == 754974721 ? Mint(11) : Mint(3);
}
template <class Mint>
void ntt(std::vector<Mint>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {  // bit-reversal permutation
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        Mint w = primitive_root<Mint>().pow((Mint::mod() - 1) / len);
        if (invert) w = w.inv();
        int half = len / 2;
        std::vector<Mint> ws(half);
        ws[0] = 1;
        for (int i = 1; i < half; i++) ws[i] = ws[i - 1] * w;
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < half; j++) {
                Mint u = a[i + j], v = a[i + j + half] * ws[j];
                a[i + j] = u + v;
                a[i + j + half] = u - v;
            }
    }
    if (invert) {
        Mint inv_n = Mint(n).inv();
        for (auto& x : a) x *= inv_n;
    }
}
}  // namespace ntt_detail

template <class Mint>
std::vector<Mint> convolution(std::vector<Mint> a, std::vector<Mint> b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)(a.size() + b.size() - 1);
    if (std::min(a.size(), b.size()) <= 32) {  // naive is faster for tiny inputs
        std::vector<Mint> c(need);
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
        return c;
    }
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n), b.resize(n);
    ntt_detail::ntt(a, false);
    ntt_detail::ntt(b, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    ntt_detail::ntt(a, true);
    a.resize(need);
    return a;
}

inline std::vector<long long> convolution_fft(const std::vector<long long>& a, const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    using cd = std::complex<double>;
    int need = (int)(a.size() + b.size() - 1), n = 1;
    while (n < need) n <<= 1;
    std::vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n), fb.resize(n);
    auto fft = [&](std::vector<cd>& f, bool invert) {
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(f[i], f[j]);
        }
        const double PI = std::acos(-1.0);
        for (int len = 2; len <= n; len <<= 1) {
            double ang = 2 * PI / len * (invert ? -1 : 1);
            for (int i = 0; i < n; i += len)
                for (int j = 0; j < len / 2; j++) {
                    cd w = std::polar(1.0, ang * j);
                    cd u = f[i + j], v = f[i + j + len / 2] * w;
                    f[i + j] = u + v;
                    f[i + j + len / 2] = u - v;
                }
        }
        if (invert) for (auto& x : f) x /= n;
    };
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa, true);
    std::vector<long long> res(need);
    for (int i = 0; i < need; i++) res[i] = std::llround(fa[i].real());
    return res;
}

inline std::vector<long long> convolution_mod(const std::vector<long long>& a, const std::vector<long long>& b, long long mod) {
    using M1 = ModInt<167772161>;
    using M2 = ModInt<469762049>;
    using M3 = ModInt<754974721>;
    auto run = [&](auto tag) {
        using M = decltype(tag);
        std::vector<M> x(a.begin(), a.end()), y(b.begin(), b.end());
        std::vector<long long> out;
        for (auto v : convolution(x, y)) out.push_back(v.val());
        return out;
    };
    auto c1 = run(M1()), c2 = run(M2()), c3 = run(M3());
    const long long m1 = M1::mod(), m2 = M2::mod();
    const long long r12 = M2(m1).inv().val();             // m1^-1 mod m2
    const long long r123 = M3((long long)m1 * m2 % M3::mod()).inv().val();  // (m1 m2)^-1 mod m3
    std::vector<long long> res(c1.size());
    for (size_t i = 0; i < c1.size(); i++) {
        // Garner: x = x1 + m1 * (t2 + m2 * t3)
        long long x1 = c1[i];
        long long t2 = (long long)((c2[i] - x1 % m2 + m2) % m2 * r12 % m2);
        long long x12 = x1 + m1 * t2;  // < m1 * m2 < 2^63
        long long t3 = (long long)((c3[i] - x12 % M3::mod() + M3::mod()) % M3::mod() * r123 % M3::mod());
        res[i] = (long long)(((__int128)x12 + (__int128)m1 * m2 % mod * t3) % mod);
    }
    return res;
}
