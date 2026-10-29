// Bit tricks that show up constantly. All functions work for 32- and 64-bit integers.

template <class T> constexpr int bit_popcount(T x) { return __builtin_popcountll((unsigned long long)x); }
// Index of highest set bit (floor(log2 x)); -1 for x == 0.
template <class T> constexpr int top_bit(T x) { return x == 0 ? -1 : 63 - __builtin_clzll((unsigned long long)x); }
// Index of lowest set bit; -1 for x == 0.
template <class T> constexpr int low_bit(T x) { return x == 0 ? -1 : __builtin_ctzll((unsigned long long)x); }
template <class T> constexpr bool has_bit(T x, int i) { return (x >> i) & 1; }
template <class T> constexpr T set_bit(T x, int i) { return x | (T(1) << i); }
template <class T> constexpr T clear_bit(T x, int i) { return x & ~(T(1) << i); }
template <class T> constexpr T flip_bit(T x, int i) { return x ^ (T(1) << i); }
template <class T> constexpr T lowest_one(T x) { return x & -x; }
template <class T> constexpr bool is_pow2(T x) { return x > 0 && (x & (x - 1)) == 0; }
// Smallest power of two >= x (x >= 1).
template <class T> constexpr T ceil_pow2(T x) { T p = 1; while (p < x) p <<= 1; return p; }

// All submasks of mask, from mask down to 0 (inclusive). Over all masks of n bits: O(3^n) total.
inline std::vector<int> submasks(int mask) {
    std::vector<int> res;
    for (int s = mask;; s = (s - 1) & mask) {
        res.push_back(s);
        if (s == 0) break;
    }
    return res;
}

// Next integer with the same number of set bits (Gosper's hack). x > 0.
template <class T> constexpr T next_same_popcount(T x) {
    T c = x & -x, r = x + c;
    return (((r ^ x) >> 2) / c) | r;
}

// XOR of 0..n in O(1).
template <class T> constexpr T xor_upto(T n) {
    switch (n & 3) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}
