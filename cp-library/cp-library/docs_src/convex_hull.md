---
title: Convex hull & rotating calipers
level: Expert
summary: Smallest convex polygon containing all points (O(n log n)), farthest pair (O(n)), point-in-convex-polygon (O(log n)).
---
## Part 1 — Using it (black box)

```cpp
// Requires Point (08_geometry/point/point.cpp)
vector<Point<long long>> pts = ...;
auto hull = convex_hull(pts);              // counter-clockwise, no collinear points
auto hull2 = convex_hull(pts, true);       // keep points lying on the hull's edges
long long d2 = diameter2(hull);            // squared distance of the farthest pair
in_convex_polygon(p, hull);                // 1 inside, 0 boundary, -1 outside, O(log n)
polygon_area2(hull);                       // from point.cpp
```

| Function | Time |
|---|---|
| `convex_hull` | O(n log n) |
| `diameter2` | O(h) |
| `in_convex_polygon` | O(log h) |

> **Gotcha.** Duplicate points are removed. With ≤ 2 distinct points the "hull" is those points (no area).

## Part 2 — How it works inside

**Picture.** Hammer nails at the points and stretch a rubber band around them; when released, it snaps to the convex hull.

**Andrew's monotone chain.** Sort points by x (then y). Build the **lower hull** left to right: keep a stack; before pushing a new point, pop while the last two points and the new one make a **non-left turn** (cross ≤ 0) — the middle point is "dented in" and can't be on the hull. Then build the **upper hull** right to left the same way. Glue them. Each point is pushed and popped at most once per pass, so after sorting it's O(n).

**Rotating calipers (diameter).** The farthest pair of points are always both hull vertices, and they are *antipodal* — there are parallel supporting lines through them. Walk edge i around the hull and keep a pointer j at the vertex farthest from edge i; as i advances, j only moves forward (the farthest point rotates with the edge). Two pointers → O(h) after the hull.

**Point in convex polygon in O(log n).** Fan the polygon into triangles from vertex 0. A binary search on orientation finds the wedge (h0, h[i], h[i+1]) containing the direction of p, then one orientation test against the edge h[i]h[i+1] says inside, on boundary or outside.

## Practice problems

- [CF 166B — Polygons](https://codeforces.com/problemset/problem/166/B) — B inside A ⇔ hull of A ∪ B equals A (or point-in-convex tests).
- [CF 1142C — U2](https://codeforces.com/problemset/problem/1142/C) — transform y → y − x², count upper-hull edges.
- [CF 1299C — Water Balance](https://codeforces.com/problemset/problem/1299/C) — lower convex hull of prefix-sum points.
