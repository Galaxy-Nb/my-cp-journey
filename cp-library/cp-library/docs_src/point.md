---
title: Geometry basics (points, vectors, segments, polygons)
level: Specialist
summary: Vector arithmetic, cross product, orientation, segment intersection, polygon area, point-in-polygon — exact with integers.
---
## Part 1 — Using it (black box)

**In one line:** points and vectors with the operations every geometry problem needs — cross/dot products, orientation, segment intersection, polygon area, point-in-polygon, exact angle sorting.

### When to use it

Almost every geometry task reduces to a few questions that the **cross product** answers exactly with integers:

- does the path a → b → c turn left, right, or go straight? (`orientation`);
- do two segments intersect? does a point lie on a segment?
- the area of a polygon (shoelace formula; integer coordinates give an exact *doubled* area);
- is a point inside a polygon?
- sort directions by angle without `atan2` (exact, no precision issues);
- distance from a point to a segment, intersection of two lines (floating point).

**Signals in the statement:** coordinates, "polygon", "segment", "is the point inside", "clockwise", "area", "angle".

**Prefer integers:** with integer input coordinates, use `Point<long long>` and stay exact as long as possible; switch to `Point<long double>` only when the answer itself is a real number (distances, intersection points).

### Interface

| Call | Meaning | Time |
|---|---|---|
| `Point<T> p(x, y)` | point / vector (`T` = `long long` or `long double`); `p.x`, `p.y`; `cin >> p`, `cout << p` | |
| `p + q`, `p − q`, `p * k`, `p / k`, `==`, `<` (by x then y) | vector arithmetic | O(1) |
| `dot(p, q)` | x₁x₂ + y₁y₂ (> 0 same direction, 0 perpendicular) | O(1) |
| `cross(p, q)` | x₁y₂ − y₁x₂ (> 0: q is counter-clockwise from p) | O(1) |
| `cross(o, a, b)` | `cross(a − o, b − o)` = twice the signed area of triangle o, a, b | O(1) |
| `orientation(a, b, c)` | +1 left turn, −1 right turn, 0 collinear | O(1) |
| `p.norm2()`, `p.len()`, `p.perp()` | squared length (exact), length (`long double`), rotated 90° CCW | O(1) |
| `on_segment(p, a, b)` | p lies on segment ab (endpoints included) | O(1) |
| `segments_intersect(a, b, c, d)` | segments ab and cd share at least one point | O(1) |
| `line_intersection(a, b, c, d)` | intersection point of lines ab and cd (floating `T`, lines not parallel) | O(1) |
| `dist_point_segment(p, a, b)` | distance as `long double` | O(1) |
| `polygon_area2(poly)` | twice the signed area (positive if vertices are counter-clockwise) | O(n) |
| `point_in_polygon(p, poly)` | 1 inside, 0 on the boundary, −1 outside (any simple polygon) | O(n) |
| `angle_less(a, b)` | comparator: sort vectors by polar angle in [0, 2π) exactly | O(1) |

### How to use it, step by step

1. Read points as `Point<long long>` (`cin >> p` works).
2. Use `orientation` / `cross` for every "left or right?" decision — never compute angles.
3. Divide by 2 only at the very end (e.g. print `area2 / 2` with `.5` handling), to stay exact.

### Worked example

*Problem:* read a polygon and some query points. Print the polygon's area, whether it is given counter-clockwise, the location of each query point, and whether two given segments intersect.

```example
// paste: point
int main() {
    int n;
    cin >> n;
    vector<Point<long long>> poly(n);
    for (auto& p : poly) cin >> p;
    long long a2 = polygon_area2(poly);
    cout << llabs(a2) / 2 << (llabs(a2) % 2 ? ".5" : "") << ' ' << (a2 > 0 ? "ccw" : "cw") << '\n';
    int q;
    cin >> q;
    while (q--) {
        Point<long long> p;
        cin >> p;
        int r = point_in_polygon(p, poly);
        cout << (r == 1 ? "inside" : r == 0 ? "boundary" : "outside") << '\n';
    }
    Point<long long> a, b, c, d;
    cin >> a >> b >> c >> d;
    cout << (segments_intersect(a, b, c, d) ? "intersect" : "disjoint") << ' ' << orientation(a, b, c) << '\n';
}
```

```input
4
0 0
4 0
4 3
0 3
3
1 1
4 2
5 5
0 0 4 4
0 4 4 0
```

```output
12 ccw
inside
boundary
outside
intersect 1
```

(The 4 × 3 rectangle has area 12; (4, 2) lies on its right edge. The diagonals of the square (0,0)–(4,4) and (0,4)–(4,0) cross at (2, 2); (0, 4) is to the left of the direction (0,0) → (4,4).)

### Gotchas

- With |coordinates| ≤ 10⁹, cross products reach 8·10¹⁸ — still inside `long long` (≈ 9.2·10¹⁸), but only just. Bigger coordinates need `__int128`.
- Floating versions compare with EPS = 1e−9; scale-dependent problems may need a different EPS.
- `line_intersection` divides by `cross(...)` — check for parallel lines (cross = 0) first.

## Part 2 — How it works inside

**Cross product = the turn detector.** For vectors u = (x₁, y₁), v = (x₂, y₂): `cross(u, v) = x₁·y₂ − y₁·x₂`. It equals |u|·|v|·sin(angle from u to v), so its **sign** says whether v is to the left (+) or right (−) of u, and its **size** is the area of the parallelogram they span. `cross(a, b, c) = cross(b − a, c − a)` tells if a → b → c turns left.

**Dot product** = |u|·|v|·cos(angle): positive if they point the same general way, 0 if perpendicular. `on_segment` uses it: p is between a and b iff the vectors p→a and p→b point in opposite directions (dot ≤ 0) and p is collinear.

**Segment intersection.** Segments ab and cd cross properly iff c and d are on opposite sides of line ab **and** a, b are on opposite sides of cd (orientation products negative). Otherwise they touch only if some endpoint lies on the other segment.

**Shoelace formula.** The signed area of a polygon is ½ Σ cross(pᵢ, pᵢ₊₁): each term is the signed area of the triangle (origin, pᵢ, pᵢ₊₁); parts outside the polygon cancel out.

**Point in polygon (winding number).** Cast a ray to the right from p and count edges crossing it — upward crossings with p on their left count +1, downward crossings with p on their right −1. Non-zero ⇒ inside. Checking orientation instead of computing intersection x-coordinates keeps it exact.

**Exact angular sort.** Split the plane into two halves (angle in [0, π) and [π, 2π)); within one half, the cross product orders vectors by angle. No `atan2`, no precision loss.

## Practice problems

- [CF 1C — Ancient Berland Circus](https://codeforces.com/problemset/problem/1/C) — circumcircle + angles (floating point care).
- [CF 598C — Nearest vectors](https://codeforces.com/problemset/problem/598/C) — exact angular sort (precision trap with doubles).
- [CF 1036E — Covered Points](https://codeforces.com/problemset/problem/1036/E) — segment intersections + lattice points on segments (gcd).
