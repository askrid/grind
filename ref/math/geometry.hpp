// Geometry with integers: everything comes from the cross product.
//
// cross(a, b, c) > 0   a -> b -> c turns left (counterclockwise)
//                < 0   turns right
//                = 0   the three are on one line
// Its absolute value is twice the area of the triangle.
// Avoid slopes and doubles: division by zero and rounding. For slopes as map
// keys (149), use (dy, dx) divided by their gcd.
#pragma once
#include "../../leetcode.h"

using Point = pair<long long, long long>;

long long cross(Point a, Point b, Point c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}

// Do the closed segments ab and cd share a point? They do if each one
// separates the other's endpoints, or if an endpoint lies on the other.
bool segmentsIntersect(Point a, Point b, Point c, Point d) {
    auto sign = [](long long x) { return (x > 0) - (x < 0); };
    auto inBox = [](Point p, Point q, Point r) {  // r in the box around pq
        return min(p.first, q.first) <= r.first &&
               r.first <= max(p.first, q.first) &&
               min(p.second, q.second) <= r.second &&
               r.second <= max(p.second, q.second);
    };
    int d1 = sign(cross(a, b, c)), d2 = sign(cross(a, b, d));
    int d3 = sign(cross(c, d, a)), d4 = sign(cross(c, d, b));
    if (d1 * d2 < 0 && d3 * d4 < 0) return true;
    return (d1 == 0 && inBox(a, b, c)) || (d2 == 0 && inBox(a, b, d)) ||
           (d3 == 0 && inBox(c, d, a)) || (d4 == 0 && inBox(c, d, b));
}

// Convex hull (monotone chain): the corners, counterclockwise from the
// leftmost point. O(n log n) for the sort. 587 also wants the points in the
// middle of an edge: pop only on < 0, then remove duplicates.
// Keep only left turns: once for the lower side, once backwards for the upper.
vector<Point> convexHull(vector<Point> pts) {
    ranges::sort(pts);
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 2) return pts;
    vector<Point> hull;
    for (int side = 0; side < 2; side++) {
        size_t start = hull.size();
        for (auto p : pts) {
            while (hull.size() >= start + 2 &&
                   cross(hull[hull.size() - 2], hull.back(), p) <= 0)
                hull.pop_back();
            hull.push_back(p);
        }
        hull.pop_back();  // the first point of the other side
        ranges::reverse(pts);
    }
    return hull;
}
