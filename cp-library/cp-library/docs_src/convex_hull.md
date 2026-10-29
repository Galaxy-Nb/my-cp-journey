---
title: Convex hull & rotating calipers
level: Expert
summary: Smallest convex polygon containing all points (O(n log n)), farthest pair (O(n)), point-in-convex-polygon (O(log n)).
---
## Part 1 — Using it (black box)

**In one line:** the smallest convex polygon containing a set of points (O(n log n)), plus the farthest pair of points and fast "is this point inside the hull?" queries.

### When to use it

- **Convex hull**: the outline of a point set — "the shortest fence around all trees", "which points are on the boundary", and a preprocessing step for many problems (only hull points can be extreme in any direction);
- **diameter** (farthest pair of points) in O(n) after the hull — rotating calipers;
- **point in convex polygon** in O(log n) per query (many queries);
- upper/lower hull tricks in DP and in problems like "parabolas through two points with no point above" (transform, then count hull edges).

**Signals in the statement:** "smallest convex polygon", "fence", "farthest pair of points", "all points inside", "the set of points is in convex position", n up to 10⁵–10⁶ points.

### Interface

Points are `Point<long long>` (or `long double`) from the geometry basics file.

| Call | Returns | Time |
|---|---|---|
| `convex_hull(pts)` | hull vertices in **counter-clockwise** order, starting from the lowest-leftmost point; no collinear points; duplicates removed; ≤ 2 points returned as they are | O(n log n) |
| `convex_hull(pts, true)` | same but **keeps** points lying on hull edges | O(n log n) |
| `diameter2(hull)` | squared distance of the farthest pair (pass the hull, not the raw points) | O(h) |
| `in_convex_polygon(p, hull)` | 1 inside, 0 on the boundary, −1 outside (hull must be CCW, no collinear points) | O(log h) |
| `polygon_area2(hull)` (from `point.cpp`) | twice the area | O(h) |

**Requires:** `Point` (`08_geometry/point/point.cpp`).

### How to use it, step by step

1. Read the points into `vector<Point<long long>>`.
2. `auto hull = convex_hull(pts);`
3. Use the hull with `diameter2`, `in_convex_polygon`, `polygon_area2`, or iterate over its edges.

### Worked example

*Problem:* print the hull vertices, the hull's area, the squared diameter, and for each query point whether it is inside the hull.

```example
// paste: point, convex_hull
int main() {
    int n;
    cin >> n;
    vector<Point<long long>> pts(n);
    for (auto& p : pts) cin >> p;
    auto hull = convex_hull(pts);
    for (auto& p : hull) cout << '(' << p.x << ',' << p.y << ") ";
    cout << '\n';
    long long a2 = polygon_area2(hull);
    cout << a2 / 2 << (a2 % 2 ? ".5" : "") << ' ' << diameter2(hull) << '\n';
    int q;
    cin >> q;
    while (q--) {
        Point<long long> p;
        cin >> p;
        int r = in_convex_polygon(p, hull);
        cout << (r == 1 ? "inside" : r == 0 ? "boundary" : "outside") << '\n';
    }
}
```

```input
7
0 0
2 0
4 0
4 4
0 4
1 2
2 3
3
2 2
4 1
5 1
```

```output
(0,0) (4,0) (4,4) (0,4)
16 32
inside
boundary
outside
```

((2, 0) is on an edge and (1, 2), (2, 3) are inside, so only the 4 corners remain. The diameter is the diagonal: 4² + 4² = 32.)

### Gotchas

- Duplicate points are removed; collinear boundary points are dropped unless `keep_collinear` is true.
- `in_convex_polygon` expects the hull *without* collinear points (the default output).
- With all points on one line, the hull is just its two endpoints (area 0).

## Part 2 — How it works inside

**Picture.** Hammer nails at the points and stretch a rubber band around them; when released, it snaps to the convex hull.

**Andrew's monotone chain.** Sort points by x (then y). Build the **lower hull** left to right: keep a stack; before pushing a new point, pop while the last two points and the new one make a **non-left turn** (cross ≤ 0) — the middle point is "dented in" and can't be on the hull. Then build the **upper hull** right to left the same way. Glue them. Each point is pushed and popped at most once per pass, so after sorting it's O(n).

**Rotating calipers (diameter).** The farthest pair of points are always both hull vertices, and they are *antipodal* — there are parallel supporting lines through them. Walk edge i around the hull and keep a pointer j at the vertex farthest from edge i; as i advances, j only moves forward (the farthest point rotates with the edge). Two pointers → O(h) after the hull.

**Point in convex polygon in O(log n).** Fan the polygon into triangles from vertex 0. A binary search on orientation finds the wedge (h0, h[i], h[i+1]) containing the direction of p, then one orientation test against the edge h[i]h[i+1] says inside, on boundary or outside.

## Practice problems

- [CF 166B — Polygons](https://codeforces.com/problemset/problem/166/B) — B inside A ⇔ hull of A ∪ B equals A (or point-in-convex tests).
- [CF 1142C — U2](https://codeforces.com/problemset/problem/1142/C) — transform y → y − x², count upper-hull edges.
- [CF 1299C — Water Balance](https://codeforces.com/problemset/problem/1299/C) — lower convex hull of prefix-sum points.
