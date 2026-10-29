// Fast Walsh-Hadamard transform: XOR / AND / OR convolutions in O(n log n), n = power of two.
//   xor_convolution(a, b)[k] = sum over i ^ j == k of a[i] * b[j]
//   and_convolution(a, b)[k] = sum over i & j == k of a[i] * b[j]
//   or_convolution(a, b)[k]  = sum over i | j == k of a[i] * b[j]
// T: long long (watch overflow) or ModInt. Inputs are padded to the same power-of-two size.
template <class T>
void fwht_xor(std::vector<T>& a, bool invert) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                T u = a[j], v = a[j + len];
                a[j] = u + v, a[j + len] = u - v;
            }
    if (invert) {
        if constexpr (std::is_integral_v<T>) {
            for (auto& x : a) x /= T(n);  // exact for integer results
        } else {
            T inv_n = T(1) / T(n);
            for (auto& x : a) x = x * inv_n;
        }
    }
}
template <class T>
void fwht_and(std::vector<T>& a, bool invert) {  // superset sums
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) a[j] = invert ? a[j] - a[j + len] : a[j] + a[j + len];
}
template <class T>
void fwht_or(std::vector<T>& a, bool invert) {  // subset sums
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) a[j + len] = invert ? a[j + len] - a[j] : a[j + len] + a[j];
}

template <class T, class Transform>
std::vector<T> bitwise_convolution(std::vector<T> a, std::vector<T> b, Transform tf) {
    size_t n = 1;
    while (n < std::max(a.size(), b.size())) n <<= 1;
    a.resize(n, T(0)), b.resize(n, T(0));
    tf(a, false), tf(b, false);
    for (size_t i = 0; i < n; i++) a[i] = a[i] * b[i];
    tf(a, true);
    return a;
}

template <class T>
std::vector<T> xor_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    return bitwise_convolution(a, b, [](std::vector<T>& v, bool inv) { fwht_xor(v, inv); });
}
template <class T>
std::vector<T> and_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    return bitwise_convolution(a, b, [](std::vector<T>& v, bool inv) { fwht_and(v, inv); });
}
template <class T>
std::vector<T> or_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    return bitwise_convolution(a, b, [](std::vector<T>& v, bool inv) { fwht_or(v, inv); });
}
