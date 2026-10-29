// Modular integer: write normal arithmetic and every result is automatically taken mod MOD.
//
//   using mint = ModInt<998244353>;        // or ModInt<1000000007>
//   mint a = 5, b = 3;  mint c = a * b + a / b - 7;   c.pow(10);  c.inv();  c.val()
//   cin >> a;  cout << c;
// Division requires MOD to be prime (uses Fermat: a^(MOD-2)).
//
// Runtime modulus (read from input):  DynamicModInt::set_mod(m);  DynamicModInt x = 5;
template <unsigned MOD>
struct ModInt {
    unsigned v = 0;

    constexpr ModInt() = default;
    template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
    constexpr ModInt(T x) {
        long long y = (long long)(x % (long long)MOD);
        if (y < 0) y += MOD;
        v = (unsigned)y;
    }
    static constexpr unsigned mod() { return MOD; }
    constexpr unsigned val() const { return v; }

    constexpr ModInt& operator+=(const ModInt& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    constexpr ModInt& operator-=(const ModInt& o) { v += MOD - o.v; if (v >= MOD) v -= MOD; return *this; }
    constexpr ModInt& operator*=(const ModInt& o) { v = (unsigned)((unsigned long long)v * o.v % MOD); return *this; }
    constexpr ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }
    constexpr ModInt operator-() const { return ModInt() - *this; }
    constexpr ModInt& operator++() { return *this += 1; }
    constexpr ModInt& operator--() { return *this -= 1; }

    friend constexpr ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend constexpr ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend constexpr ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend constexpr ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
    friend constexpr bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
    friend constexpr bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }

    constexpr ModInt pow(long long e) const {
        ModInt base = *this, res = 1;
        if (e < 0) base = base.inv(), e = -e;
        for (; e; e >>= 1, base *= base)
            if (e & 1) res *= base;
        return res;
    }
    constexpr ModInt inv() const { return pow(MOD - 2); }

    friend std::ostream& operator<<(std::ostream& os, const ModInt& a) { return os << a.v; }
    friend std::istream& operator>>(std::istream& is, ModInt& a) {
        long long x;
        is >> x;
        a = ModInt(x);
        return is;
    }
};

struct DynamicModInt {
    unsigned v = 0;
    static unsigned& mod_ref() { static unsigned m = 1000000007; return m; }
    static void set_mod(unsigned m) { mod_ref() = m; }
    static unsigned mod() { return mod_ref(); }

    DynamicModInt() = default;
    template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
    DynamicModInt(T x) {
        long long y = (long long)(x % (long long)mod());
        if (y < 0) y += mod();
        v = (unsigned)y;
    }
    unsigned val() const { return v; }
    DynamicModInt& operator+=(const DynamicModInt& o) { v += o.v; if (v >= mod()) v -= mod(); return *this; }
    DynamicModInt& operator-=(const DynamicModInt& o) { v += mod() - o.v; if (v >= mod()) v -= mod(); return *this; }
    DynamicModInt& operator*=(const DynamicModInt& o) { v = (unsigned)((unsigned long long)v * o.v % mod()); return *this; }
    DynamicModInt& operator/=(const DynamicModInt& o) { return *this *= o.inv(); }
    DynamicModInt operator-() const { return DynamicModInt() - *this; }
    friend DynamicModInt operator+(DynamicModInt a, const DynamicModInt& b) { return a += b; }
    friend DynamicModInt operator-(DynamicModInt a, const DynamicModInt& b) { return a -= b; }
    friend DynamicModInt operator*(DynamicModInt a, const DynamicModInt& b) { return a *= b; }
    friend DynamicModInt operator/(DynamicModInt a, const DynamicModInt& b) { return a /= b; }
    friend bool operator==(const DynamicModInt& a, const DynamicModInt& b) { return a.v == b.v; }
    friend bool operator!=(const DynamicModInt& a, const DynamicModInt& b) { return a.v != b.v; }
    DynamicModInt pow(long long e) const {
        DynamicModInt base = *this, res = 1;
        if (e < 0) base = base.inv(), e = -e;
        for (; e; e >>= 1, base *= base)
            if (e & 1) res *= base;
        return res;
    }
    // Extended Euclid: works for any modulus as long as gcd(v, mod) == 1.
    DynamicModInt inv() const {
        long long a = v, b = mod(), x = 1, y = 0;
        while (b) {
            long long t = a / b;
            a -= t * b, std::swap(a, b);
            x -= t * y, std::swap(x, y);
        }
        return DynamicModInt(x);
    }
    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt& a) { return os << a.v; }
    friend std::istream& operator>>(std::istream& is, DynamicModInt& a) {
        long long x;
        is >> x;
        a = DynamicModInt(x);
        return is;
    }
};
