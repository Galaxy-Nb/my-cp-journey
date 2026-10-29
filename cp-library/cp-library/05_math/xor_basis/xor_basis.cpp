// XOR linear basis ("Gaussian elimination over GF(2)"): stores up to BITS numbers that span the same
// set of XORs as everything inserted.
//
//   XorBasis<long long, 60> xb;
//   xb.insert(x)            -> true if x was independent (basis grew)
//   xb.can_make(x)          -> can x be written as the XOR of a subset of inserted numbers?
//   xb.max_xor(start = 0)   -> max of start ^ (subset xor)
//   xb.min_xor_nonzero()    -> smallest positive subset xor (0 if the basis is empty)
//   xb.kth(k)               -> k-th smallest (0-indexed) distinct subset xor (k = 0 -> 0), -1 if k >= 2^rank
//   xb.rank                 -> number of independent values; there are 2^rank distinct subset xors
//   merge(other)            -> union of two bases
template <class T = long long, int BITS = 60>
struct XorBasis {
    std::array<T, BITS> b{};  // b[i] has highest bit i, or 0
    int rank = 0;

    bool insert(T x) {
        for (int i = BITS - 1; i >= 0 && x; i--) {
            if (!((x >> i) & 1)) continue;
            if (!b[i]) {
                b[i] = x;
                rank++;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }
    bool can_make(T x) const {
        for (int i = BITS - 1; i >= 0 && x; i--)
            if ((x >> i) & 1) x ^= b[i];
        return x == 0;
    }
    T max_xor(T start = 0) const {
        T r = start;
        for (int i = BITS - 1; i >= 0; i--)
            if ((r ^ b[i]) > r) r ^= b[i];
        return r;
    }
    T min_xor_nonzero() const {
        for (int i = 0; i < BITS; i++)
            if (b[i]) return b[i];
        return 0;
    }
    T kth(long long k) const {
        if (rank < 63 && k >= (1LL << rank)) return -1;
        std::array<T, BITS> r = b;  // reduce to row-echelon form where each pivot bit appears once
        for (int i = BITS - 1; i >= 0; i--)
            for (int j = i - 1; j >= 0; j--)
                if (r[i] && ((r[i] >> j) & 1)) r[i] ^= r[j];
        T res = 0;
        int bit = 0;
        for (int i = 0; i < BITS; i++)
            if (r[i]) {
                if ((k >> bit) & 1) res ^= r[i];
                bit++;
            }
        return res;
    }
    void merge(const XorBasis& o) {
        for (int i = 0; i < BITS; i++)
            if (o.b[i]) insert(o.b[i]);
    }
};
