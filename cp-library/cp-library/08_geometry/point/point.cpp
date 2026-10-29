// 2D geometry basics. Use T = long long for exact integer geometry, long double for real coordinates.
//   Point<T> p(x, y);  p + q, p - q, p * k, dot(p, q), cross(p, q), p.norm2(), p.len()
//   orientation(a, b, c)        -> +1 counter-clockwise, -1 clockwise, 0 collinear
//   on_segment(p, a, b)         -> is p on segment ab (endpoints included)?
//   segments_intersect(a, b, c, d)
//   line_intersection(a, b, c, d) -> intersection of infinite lines ab and cd (floating T, lines not parallel)
//   dist_point_segment(p, a, b)
//   polygon_area2(poly)         -> twice the signed area (positive if counter-clockwise)
//   point_in_polygon(p, poly)   -> 1 inside, 0 on boundary, -1 outside
//   angle_less(a, b)            -> sort vectors by polar angle in [0, 2pi) exactly (integers OK)
template <class T>
struct Point {
    T x = 0, y = 0;
    Point() = default;
    Point(T x_, T y_) : x(x_), y(y_) {}
    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(T k) const { return {x * k, y * k}; }
    Point operator/(T k) const { return {x / k, y / k}; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Point& o) const { return !(*this == o); }
    bool operator<(const Point& o) const { return x < o.x || (x == o.x && y < o.y); }
    T norm2() const { return x * x + y * y; }
    long double len() const { return std::sqrt((long double)norm2()); }
    Point perp() const { return {-y, x}; }  // rotate 90 degrees counter-clockwise
    friend std::ostream& operator<<(std::ostream& os, const Point& p) { return os << p.x << ' ' << p.y; }
    friend std::istream& operator>>(std::istream& is, Point& p) { return is >> p.x >> p.y; }
};

template <class T> T dot(const Point<T>& a, const Point<T>& b) { return a.x * b.x + a.y * b.y; }
template <class T> T cross(const Point<T>& a, const Point<T>& b) { return a.x * b.y - a.y * b.x; }
template <class T> T cross(const Point<T>& o, const Point<T>& a, const Point<T>& b) { return cross(a - o, b - o); }

template <class T>
int sign_of(T v) {
    if constexpr (std::is_floating_point_v<T>) {
        const T EPS = 1e-9;
        return v > EPS ? 1 : (v < -EPS ? -1 : 0);
    } else {
        return v > 0 ? 1 : (v < 0 ? -1 : 0);
    }
}

template <class T> int orientation(const Point<T>& a, const Point<T>& b, const Point<T>& c) { return sign_of(cross(a, b, c)); }

template <class T>
bool on_segment(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    return orientation(a, b, p) == 0 && sign_of(dot(a - p, b - p)) <= 0;
}

template <class T>
bool segments_intersect(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    int o1 = orientation(a, b, c), o2 = orientation(a, b, d), o3 = orientation(c, d, a), o4 = orientation(c, d, b);
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;  // proper crossing
    return on_segment(c, a, b) || on_segment(d, a, b) || on_segment(a, c, d) || on_segment(b, c, d);
}

template <class T>
Point<T> line_intersection(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    T t = cross(c - a, d - c) / cross(b - a, d - c);
    return a + (b - a) * t;
}

template <class T>
long double dist_point_segment(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    if (a == b) return (p - a).len();
    if (sign_of(dot(p - a, b - a)) < 0) return (p - a).len();
    if (sign_of(dot(p - b, a - b)) < 0) return (p - b).len();
    return std::abs((long double)cross(a, b, p)) / (b - a).len();
}

template <class T>
T polygon_area2(const std::vector<Point<T>>& poly) {
    T s = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
    return s;
}

template <class T>
int point_in_polygon(const Point<T>& p, const std::vector<Point<T>>& poly) {
    int n = (int)poly.size(), winding = 0;
    for (int i = 0; i < n; i++) {
        const Point<T>& a = poly[i];
        const Point<T>& b = poly[(i + 1) % n];
        if (on_segment(p, a, b)) return 0;
        // ray casting to the right, counting upward/downward crossings
        if (a.y <= p.y) {
            if (b.y > p.y && orientation(a, b, p) > 0) winding++;
        } else if (b.y <= p.y && orientation(a, b, p) < 0) {
            winding--;
        }
    }
    return winding != 0 ? 1 : -1;
}

template <class T>
bool angle_less(const Point<T>& a, const Point<T>& b) {
    auto half = [](const Point<T>& p) { return p.y < 0 || (p.y == 0 && p.x < 0); };  // 0: [0, pi), 1: [pi, 2pi)
    if (half(a) != half(b)) return half(a) < half(b);
    return cross(a, b) > 0;
}
