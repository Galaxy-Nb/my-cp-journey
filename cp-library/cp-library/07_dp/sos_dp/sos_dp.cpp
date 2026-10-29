// Sum over Subsets (SOS) DP / zeta and Möbius transforms on bitmasks. O(n 2^n).
// f has size 2^n.
//   subset_sum_transform(f)     f[mask] <- sum of f[sub] over all sub ⊆ mask
//   subset_sum_inverse(f)       undo the above (Möbius)
//   superset_sum_transform(f)   f[mask] <- sum of f[sup] over all sup ⊇ mask
//   superset_sum_inverse(f)
// Replace + with max / min / gcd ... via the generic version: sos_combine(f, op, over_subsets).
template <class T>
void subset_sum_transform(std::vector<T>& f) {
    int n = 0;
    while ((1 << n) < (int)f.size()) n++;
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask >> b & 1) f[mask] = f[mask] + f[mask ^ (1 << b)];
}
template <class T>
void subset_sum_inverse(std::vector<T>& f) {
    int n = 0;
    while ((1 << n) < (int)f.size()) n++;
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask >> b & 1) f[mask] = f[mask] - f[mask ^ (1 << b)];
}
template <class T>
void superset_sum_transform(std::vector<T>& f) {
    int n = 0;
    while ((1 << n) < (int)f.size()) n++;
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (!(mask >> b & 1)) f[mask] = f[mask] + f[mask | (1 << b)];
}
template <class T>
void superset_sum_inverse(std::vector<T>& f) {
    int n = 0;
    while ((1 << n) < (int)f.size()) n++;
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (!(mask >> b & 1)) f[mask] = f[mask] - f[mask | (1 << b)];
}
template <class T, class Op>
void sos_combine(std::vector<T>& f, Op op, bool over_subsets = true) {
    int n = 0;
    while ((1 << n) < (int)f.size()) n++;
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < (1 << n); mask++) {
            bool has = mask >> b & 1;
            if (over_subsets && has) f[mask] = op(f[mask], f[mask ^ (1 << b)]);
            if (!over_subsets && !has) f[mask] = op(f[mask], f[mask | (1 << b)]);
        }
}
