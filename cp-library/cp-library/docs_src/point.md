---
title: Geometry basics (points, vectors, segments, polygons)
level: Specialist
summary: Vector arithmetic, cross product, orientation, segment intersection, polygon area, point-in-polygon — exact with integers.
---
## Part 1 — Using it (black box)

```cpp
using P = Point<long long>;          // exact. Use Point<long double> for real coordinates.
P a(1, 2), b(4, 6);
a + b;  a - b;  a * 3;  dot(a, b);  cross(a, b);  (b - a).norm2();  (b - a).len();
orientation(a, b, c);                // +1 left turn (counter-clockwise), -1 right turn, 0 collinear
on_segment(p, a, b);                 // p on segment ab (endpoints included)
segments_intersect(a, b, c, d);
line_intersection(a, b, c, d);       // floating T, lines not parallel
dist_point_segment(p, a, b);
polygon_area2(poly);                 // 2 * signed area (positive = counter-clockwise), integer!
point_in_polygon(p, poly);           // 1 inside, 0 on boundary, -1 outside  (any simple polygon)
sort(v.begin(), v.end(), angle_less<long long>);   // sort vectors by polar angle, exactly
```

| Operation | Time |
|---|---|
| point ops, orientation, intersection | O(1) |
| `polygon_area2`, `point_in_polygon` | O(n) |

> **Gotchas.** Prefer integers: with |coordinates| ≤ 10⁹, differences reach 2·10⁹ and cross products 8·10¹⁸ — that still fits in `long long` (max ≈ 9.2·10¹⁸), but only just; anything bigger needs `__int128`. Avoid `sqrt` and angles (`atan2`) unless the answer itself is a real number. Floating versions compare with EPS = 1e−9.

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
