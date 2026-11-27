#pragma once

#include "polygon.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <optional>
#include <random>
#include <vector>

// A circle's boundary and its closed disk share this representation. r >= 0.
template <class T>
struct Circle {
	Point<T> p{};
	T r{};
	Circle() = default;
	Circle(Point<T> p_, T r_) : p(p_), r(r_) { assert(r >= T(0)); }
};

// Closed disk containment. Integer input uses exact widened products.
template <class T>
bool inside_circle(const Point<T> &p, const Circle<T> &c) {
	if constexpr (geometry_detail::integer<T>) {
		using R = scalar_t<T>;
		return square(Point<R>(p) - Point<R>(c.p)) <= R(c.r) * R(c.r);
	} else {
		return sgn(dist(p, c.p) - c.r) <= 0;
	}
}

// -1 coincident, 0 strictly contained, 1 internally tangent, 2 intersecting,
// 3 externally tangent, 4 separate. For positive radii, 0..4 also counts
// common tangents. Coincident zero-radius circles are the same single point.
template <class T>
int circle_relation(const Circle<T> &a, const Circle<T> &b) {
	if constexpr (geometry_detail::integer<T>) {
		using R = scalar_t<T>;
		R d = dist2(a.p, b.p), x = a.r, y = b.r;
		if (d == 0 && x == y) return -1;
		R inner = (x - y) * (x - y), outer = (x + y) * (x + y);
		return d < inner    ? 0
		       : d == inner ? 1
		       : d < outer  ? 2
		       : d == outer ? 3
		                    : 4;
	}
	using U = calc_t<T>;
	U d = dist(Point<U>(a.p), Point<U>(b.p));
	U x = a.r, y = b.r;
	// Coincidence is an exact degeneracy, matching the intersection routine.
	if (d == 0) return x == y ? -1 : 0;
	int inner = sgn(d - std::abs(x - y));
	if (inner < 0) return 0;
	if (inner == 0) return 1;
	int outer = sgn(d - (x + y));
	return outer < 0 ? 2 : outer == 0 ? 3 : 4;
}

// Boundary intersections, ordered along l.a -> l.b. A zero-length line
// means its single point. No epsilon is used to discard a nonzero direction.
template <class T>
std::vector<Point<calc_t<T>>>
circle_line_intersection(const Circle<T> &c, const Line<T> &l) {
	using U = calc_t<T>;
	Point<U> a(l.a), b(l.b), o(c.p), v = b - a;
	U r = c.r, len = length(v);
	if (a == b)
		return sgn(dist(a, o) - r) == 0 ? std::vector<Point<U>>{a}
		                                : std::vector<Point<U>>{};
	Point<U> e = v / len, q = a + e * dot(o - a, e);
	U d = std::abs(cross(e, o - a));
	int side = sgn(d - r);
	if (side > 0) return {};
	if (side == 0) return {q};
	U h = std::sqrt(std::max(U(0), (r - d) * (r + d)));
	return {q - e * h, q + e * h};
}

// Boundary intersections with a closed segment, in segment direction.
template <class T>
std::vector<Point<calc_t<T>>>
circle_segment_intersection(const Circle<T> &c, const Line<T> &l) {
	using U = calc_t<T>;
	Point<U> a(l.a), b(l.b);
	if (a == b) return circle_line_intersection(c, l);
	Point<U> e = (b - a) / length(b - a);
	U len = length(b - a);
	std::vector<Point<U>> ans;
	for (auto p : circle_line_intersection(c, l)) {
		U x = dot(p - a, e);
		if (sgn(x) >= 0 && sgn(x - len) <= 0) ans.push_back(p);
	}
	return ans;
}

// 0, 1, or 2 boundary intersections. Coincident positive-radius circles
// return {}; call circle_relation to distinguish infinitely many solutions.
// Coincident zero-radius circles return their one shared point.
template <class T>
std::vector<Point<calc_t<T>>>
circle_circle_intersection(const Circle<T> &a, const Circle<T> &b) {
	using U = calc_t<T>;
	Point<U> o(a.p), v = Point<U>(b.p) - o;
	U r = a.r, s = b.r, d = length(v);
	if (d == U(0)) {
		if (r == U(0) && s == U(0)) return {o};
		return {};
	}
	int outer = sgn(d - (r + s));
	int inner = sgn(d - std::abs(r - s));
	if (outer > 0 || inner < 0) return {};
	U x = (d + (r - s) * (r + s) / d) / U(2);
	Point<U> q = o + v * (x / d);
	if (outer == 0 || inner == 0) return {q};
	U h = std::sqrt(std::max(U(0), (r - x) * (r + x)));
	Point<U> n = rotate_90(v) * (h / d);
	return {q - n, q + n};
}

// Tangency points from p: 0 inside, 1 on boundary, 2 outside.
// A point-circle returns its center unless p equals that center (infinitely
// many tangent directions, represented by {}).
template <class T>
std::vector<Point<calc_t<T>>>
tangent_points(const Point<T> &p, const Circle<T> &c) {
	using U = calc_t<T>;
	Point<U> o(c.p), v = Point<U>(p) - o;
	U r = c.r, d = length(v);
	if (r == U(0)) {
		if (d == U(0)) return {};
		return {o};
	}
	if (d == U(0)) return {};
	int side = sgn(d - r);
	if (side < 0) return {};
	Point<U> e = v / d;
	if (side == 0) return {o + e * r};
	U x = r * (r / d);
	U y = (r / d) * std::sqrt((d - r) * (d + r));
	Point<U> q = o + e * x, n = rotate_90(e) * y;
	return {q - n, q + n};
}

// All distinct common supporting lines (0..4). Each a is a tangency point
// on the first circle; b = a + a unit tangent direction, NOT necessarily a
// tangency point on the second circle. This also represents touching circles
// correctly when their two contact points coincide. Coincident circles: {}.
// Point-circles are supported; two distinct point-circles give their line.
template <class T>
std::vector<Line<calc_t<T>>>
common_tangents(const Circle<T> &a, const Circle<T> &b) {
	using U = calc_t<T>;
	Point<U> o(a.p), v = Point<U>(b.p) - o;
	U r = a.r, s = b.r, d = length(v);
	if (d == U(0)) return {};
	if (r == U(0) && s == U(0))
		return {
		    {o, Point<U>(b.p)}
		};
	Point<U> e = v / d;
	std::vector<Line<U>> ans;
	for (int sign : {1, -1}) {
		if (sign < 0 && (r == U(0) || s == U(0))) break;
		U delta = r - U(sign) * s;
		int side = sgn(d - std::abs(delta));
		if (side < 0) continue;
		U x = std::clamp(delta / d, U(-1), U(1));
		U y = side == 0 ? U(0) : std::sqrt(std::max(U(0), U(1) - x * x));
		for (int turn : {-1, 1}) {
			Point<U> n = e * x + rotate_90(e) * (U(turn) * y);
			Point<U> q = o + n * r;
			ans.emplace_back(q, q + rotate_90(n));
			if (side == 0) break;
		}
	}
	return ans;
}

// Exact collinearity test, then floating construction. nullopt for a
// degenerate triangle; near-collinear triangles may have a very large center.
template <class T>
std::optional<Point<calc_t<T>>>
circumcenter(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	using U = calc_t<T>;
	auto det = cross(a, b, c);
	if (det == 0) return std::nullopt;
	Point<U> o(a), u = Point<U>(b) - o, v = Point<U>(c) - o;
	return o + (rotate_90(u) * square(v) - rotate_90(v) * square(u)) /
	               (U(2) * U(det));
}

template <class T>
std::optional<Circle<calc_t<T>>>
circumcircle(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	auto o = circumcenter(a, b, c);
	if (!o) return std::nullopt;
	return Circle<calc_t<T>>(*o, dist(*o, Point<calc_t<T>>(a)));
}

// Nondegenerate triangle required. Translation-relative weighted average.
template <class T>
Point<calc_t<T>>
incenter(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	using U = calc_t<T>;
	Point<U> o(a), u = Point<U>(b) - o, v = Point<U>(c) - o;
	U x = length(u - v), y = length(v), z = length(u);
	assert(cross(a, b, c) != 0);
	return o + (u * y + v * z) / (x + y + z);
}

// nullopt for a degenerate triangle. r = twice_area / perimeter.
template <class T>
std::optional<Circle<calc_t<T>>>
incircle(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	using U = calc_t<T>;
	auto det = cross(a, b, c);
	if (det == 0) return std::nullopt;
	U r = std::abs(U(det)) / (dist(a, b) + dist(b, c) + dist(c, a));
	return Circle<U>(incenter(a, b, c), r);
}

// Intersection area of two closed disks. Always nonnegative. O(1).
template <class T>
calc_t<T> circle_intersection_area(const Circle<T> &a, const Circle<T> &b) {
	using U = calc_t<T>;
	U r = a.r, s = b.r, d = dist(Point<U>(a.p), Point<U>(b.p));
	U pi = std::acos(U(-1));
	if (d >= r + s) return 0;
	if (d <= std::abs(r - s)) return pi * std::min(r, s) * std::min(r, s);
	U x = (d + (r - s) * (r + s) / d) / U(2);
	U h = std::sqrt(std::max(U(0), (r - x) * (r + x)));
	return std::max(
	    U(0), r * r * std::atan2(h, x) + s * s * std::atan2(h, d - x) - d * h
	);
}

// Signed area of disk intersected with a simple polygon: CCW positive,
// CW negative. Split each edge at circle crossings, then integrate triangles
// inside the disk and circular sectors outside. Concave polygons supported.
// O(n), no repeated closing vertex required.
template <class T>
calc_t<T>
circle_polygon_intersection_area(const Circle<T> &c, const Polygon<T> &p) {
	using U = calc_t<T>;
	U ans = 0, r = c.r;
	if (r == U(0)) return ans;
	for (int i = 0, n = int(p.size()); i < n; ++i) {
		Point<U> a = Point<U>(p[i]) - Point<U>(c.p);
		Point<U> b = Point<U>(p[(i + 1) % n]) - Point<U>(c.p), v = b - a;
		if (a == b) continue;
		U len = length(v);
		Point<U> e = v / len;
		U x = -dot(a, e), h = std::abs(cross(e, a));
		std::vector<U> ts{0, 1};
		// Split at a tangent too: its midpoint must not classify an entire
		// outside edge as inside merely because the midpoint is on the disk.
		if (h <= r) {
			U d = std::sqrt(std::max(U(0), (r - h) * (r + h)));
			for (U t : {(x - d) / len, (x + d) / len}) {
				if (t > 0 && t < 1) ts.push_back(t);
			}
		}
		std::sort(ts.begin(), ts.end());
		for (int j = 1; j < int(ts.size()); ++j) {
			Point<U> u = a + v * ts[j - 1], w = a + v * ts[j];
			if (h < r && length(a + v * ((ts[j - 1] + ts[j]) / U(2))) <= r) {
				ans += cross(u, w) / U(2);
			} else {
				ans += r * r * std::atan2(cross(u, w), dot(u, w)) / U(2);
			}
		}
	}
	return ans;
}

// Randomized incremental minimum enclosing circle. Expected O(n), worst
// O(n^3). Empty input gives ({0,0},0). Seed is customizable; no global RNG.
// A final pass expands the radius only enough to cover rounding error.
template <class T>
Circle<calc_t<T>>
minimum_enclosing_circle(Polygon<T> ps, std::uint64_t seed = 712367821) {
	using U = calc_t<T>;
	std::mt19937_64 rng(seed);
	std::shuffle(ps.begin(), ps.end(), rng);
	Polygon<U> p(ps.begin(), ps.end());
	Circle<U> c;
	auto diam = [](const Point<U> &a, const Point<U> &b) {
		return Circle<U>(a + (b - a) / U(2), dist(a, b) / U(2));
	};
	for (int i = 0; i < int(p.size()); ++i) {
		if (inside_circle(p[i], c)) continue;
		c = Circle<U>(p[i], U(0));
		for (int j = 0; j < i; ++j) {
			if (inside_circle(p[j], c)) continue;
			c = diam(p[i], p[j]);
			for (int k = 0; k < j; ++k) {
				if (inside_circle(p[k], c)) continue;
				auto cc = circumcircle(p[i], p[j], p[k]);
				if (cc) {
					c = *cc;
				} else {
					c = diam(p[i], p[j]);
					for (auto q : {diam(p[i], p[k]), diam(p[j], p[k])}) {
						if (q.r > c.r) c = q;
					}
				}
			}
		}
	}
	for (const auto &q : p) c.r = std::max(c.r, dist(q, c.p));
	return c;
}
