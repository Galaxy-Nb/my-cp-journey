// Convex hull (Andrew's monotone chain, O(n log n)) and related tools.
//   convex_hull(pts)            -> hull in counter-clockwise order, no collinear points, no duplicates
//   convex_hull(pts, true)      -> keeps collinear points on the boundary
//   diameter2(hull)             -> squared max distance between two points (rotating calipers, O(n))
//   in_convex_polygon(p, hull)  -> 1 inside, 0 boundary, -1 outside, O(log n)
// Requires: Point (08_geometry/point/point.cpp)
template <class T>
std::vector<Point<T>> convex_hull(std::vector<Point<T>> pts, bool keep_collinear = false) {
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    int n = (int)pts.size();
    if (n <= 2) return pts;
    std::vector<Point<T>> hull(2 * n);
    int k = 0;
    auto bad = [&](const Point<T>& a, const Point<T>& b, const Point<T>& c) {
        int o = orientation(a, b, c);
        return keep_collinear ? o < 0 : o <= 0;
    };
    for (int i = 0; i < n; i++) {  // lower hull
        while (k >= 2 && bad(hull[k - 2], hull[k - 1], pts[i])) k--;
        hull[k++] = pts[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {  // upper hull
        while (k >= lower && bad(hull[k - 2], hull[k - 1], pts[i])) k--;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1);  // last point equals the first
    if (keep_collinear && (int)hull.size() == 2 * (n - 1)) {
        // all points collinear: the walk went there and back; keep one copy of each
        hull.resize(n);
        for (int i = 0; i < n; i++) hull[i] = pts[i];
    }
    return hull;
}

template <class T>
T diameter2(const std::vector<Point<T>>& h) {
    int n = (int)h.size();
    if (n == 1) return 0;
    if (n == 2) return (h[0] - h[1]).norm2();
    T best = 0;
    for (int i = 0, j = 1; i < n; i++) {
        // advance j while the triangle (h[i], h[i+1], h[j]) keeps growing
        while (sign_of(cross(h[(i + 1) % n] - h[i], h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
        best = std::max({best, (h[i] - h[j]).norm2(), (h[(i + 1) % n] - h[j]).norm2()});
    }
    return best;
}

template <class T>
int in_convex_polygon(const Point<T>& p, const std::vector<Point<T>>& h) {
    int n = (int)h.size();
    if (n == 0) return -1;
    if (n == 1) return p == h[0] ? 0 : -1;
    if (n == 2) return on_segment(p, h[0], h[1]) ? 0 : -1;
    if (orientation(h[0], h[1], p) < 0 || orientation(h[0], h[n - 1], p) > 0) return -1;
    int lo = 1, hi = n - 1;  // find the fan triangle (h0, h[lo], h[lo+1]) containing p
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (orientation(h[0], h[mid], p) >= 0) lo = mid;
        else hi = mid;
    }
    int o = orientation(h[lo], h[lo + 1], p);
    if (o < 0) return -1;
    if (o == 0) return 0;
    if (lo == 1 && orientation(h[0], h[1], p) == 0) return 0;
    if (lo + 1 == n - 1 && orientation(h[0], h[n - 1], p) == 0) return 0;
    return 1;
}
