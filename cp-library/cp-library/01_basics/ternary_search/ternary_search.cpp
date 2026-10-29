// Ternary search: find the minimum of a unimodal function (decreases, then increases).
// For a maximum, pass a function returning -f(x).

// Integer domain [lo, hi] (inclusive). f must be strictly decreasing then strictly increasing
// (plateaus only allowed at the minimum). Returns {argmin, f(argmin)}.
template <class T, class F>
auto ternary_search_int(T lo, T hi, F f) {
    while (hi - lo > 2) {
        T m1 = lo + (hi - lo) / 3;
        T m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2 - 1;
        else lo = m1 + 1;
    }
    T best = lo;
    auto best_val = f(lo);
    for (T x = lo + 1; x <= hi; x++) {
        auto v = f(x);
        if (v < best_val) best_val = v, best = x;
    }
    return std::make_pair(best, best_val);
}

// Real domain [lo, hi]. Returns the argmin (approximately).
template <class T, class F>
T ternary_search_real(T lo, T hi, F f, int iterations = 200) {
    for (int it = 0; it < iterations; it++) {
        T m1 = lo + (hi - lo) / 3;
        T m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2;
}
