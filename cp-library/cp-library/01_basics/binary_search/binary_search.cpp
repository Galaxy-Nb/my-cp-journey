// Binary search on a monotone predicate ("binary search on the answer").

// Predicate looks like F F F ... F T T T ... T on [lo, hi).
// Returns the first x in [lo, hi) with pred(x) == true, or hi if there is none.
template <class T, class Pred>
T first_true(T lo, T hi, Pred pred) {
    static_assert(std::is_integral_v<T>, "first_true needs an integer type");
    while (lo < hi) {
        T mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Predicate looks like T T T ... T F F F ... F on [lo, hi).
// Returns the last x in [lo, hi) with pred(x) == true, or lo - 1 if there is none.
template <class T, class Pred>
T last_true(T lo, T hi, Pred pred) {
    return first_true(lo, hi, [&](T x) { return !pred(x); }) - 1;
}

// Real-valued version: predicate is false on the left part and true on the right part of [lo, hi].
// Returns (approximately) the boundary point. 100 iterations shrink the range by 2^100.
template <class T, class Pred>
T first_true_real(T lo, T hi, Pred pred, int iterations = 100) {
    static_assert(std::is_floating_point_v<T>, "first_true_real needs a floating type");
    for (int it = 0; it < iterations; it++) {
        T mid = (lo + hi) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid;
    }
    return hi;
}
