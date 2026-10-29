// Merge sort that also counts inversions (pairs i < j with cmp(a[j], a[i])).

template <class T, class Cmp = std::less<T>>
long long merge_sort_count(std::vector<T>& a, Cmp cmp = Cmp()) {
    int n = (int)a.size();
    std::vector<T> buf(n);
    long long inversions = 0;
    // Bottom-up: merge runs of width 1, 2, 4, ...
    for (int width = 1; width < n; width *= 2) {
        for (int lo = 0; lo < n - width; lo += 2 * width) {
            int mid = lo + width, hi = std::min(lo + 2 * width, n);
            int i = lo, j = mid, k = lo;
            while (i < mid && j < hi) {
                if (cmp(a[j], a[i])) {
                    inversions += mid - i;  // a[j] jumps over every remaining left element
                    buf[k++] = a[j++];
                } else {
                    buf[k++] = a[i++];
                }
            }
            while (i < mid) buf[k++] = a[i++];
            while (j < hi) buf[k++] = a[j++];
            for (int t = lo; t < hi; t++) a[t] = buf[t];
        }
    }
    return inversions;
}

template <class T, class Cmp = std::less<T>>
long long count_inversions(std::vector<T> a, Cmp cmp = Cmp()) {
    return merge_sort_count(a, cmp);
}
