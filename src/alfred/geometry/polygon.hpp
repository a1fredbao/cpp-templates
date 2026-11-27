#pragma once

#include "line.hpp"
#include <algorithm>
#include <vector>

// Cyclic vertices, without repeating the first vertex at the end.
template <class T>
using Polygon = std::vector<Point<T>>;

// TWICE the signed area: CCW positive. Integer result is exact if it fits.
template <class T>
scalar_t<T> area(const Polygon<T> &p) {
	scalar_t<T> s = 0;
	for (int i = 1; i + 1 < int(p.size()); ++i)
		s += cross(p[0], p[i], p[i + 1]);
	return s;
}

// Simple polygon centroid. A zero-area input falls back to the vertex mean;
// empty input returns the origin. Translate first to reduce cancellation.
template <class T>
Point<calc_t<T>> centroid(const Polygon<T> &p) {
	using U = calc_t<T>;
	if (p.empty()) return {};
	Point<U> o(p[0]), sum;
	U s = 0;
	for (int i = 0, n = p.size(); i < n; ++i) {
		Point<U> a = Point<U>(p[i]) - o;
		Point<U> b = Point<U>(p[(i + 1) % n]) - o;
		U w = cross(a, b);
		s += w;
		sum += (a + b) * w;
	}
	if (s != 0) return o + sum / (U(3) * s);
	sum = {};
	for (const auto &q : p) sum += Point<U>(q) - o;
	return o + sum / U(p.size());
}

// 0 outside, 1 strictly inside, 2 boundary. Simple polygon, either winding.
// Empty/point/segment inputs are allowed. O(n), exact for integer input.
template <class T>
int point_in_polygon(const Point<T> &p, const Polygon<T> &poly) {
	int wn = 0, n = poly.size();
	for (int i = 0; i < n; ++i) {
		const auto &a = poly[i], &b = poly[(i + 1) % n];
		if (point_on_segment(p, Line<T>(a, b))) return 2;
		int x = cmp(a.y, p.y), y = cmp(b.y, p.y), z = orient(a, b, p);
		if (x <= 0 && y > 0 && z > 0) ++wn;
		if (y <= 0 && x > 0 && z < 0) --wn;
	}
	return wn != 0 ? 1 : 0;
}

// Clip a CONVEX polygon by the closed left half-plane of a->b. O(n).
// A zero-length clipping line is invalid and returns {}. Constructed
// vertices are floating point; empty/point/segment results are allowed.
template <class T>
Polygon<calc_t<T>> cut_polygon(const Polygon<T> &poly, const Line<T> &l) {
	using U = calc_t<T>;
	if (l.a == l.b) return {};
	Polygon<U> res;
	auto add = [&](const Point<U> &q) {
		if (res.empty() || !same_point(res.back(), q)) res.push_back(q);
	};
	for (int i = 0, n = poly.size(); i < n; ++i) {
		const auto &a = poly[i], &b = poly[(i + 1) % n];
		int x = orient(l.a, l.b, a), y = orient(l.a, l.b, b);
		if (x >= 0) add(Point<U>(a));
		if (x * y < 0) add(*line_intersection(Line<T>(a, b), l));
	}
	if (res.size() > 1 && same_point(res.front(), res.back())) res.pop_back();
	return res;
}

// Closed segment contained in a simple polygon, including its boundary.
// Split at edge intersections, then classify each open interval. O(n^2).
// Constructions use floating point even for integer input.
template <class T>
bool segment_in_polygon(const Line<T> &l, const Polygon<T> &poly) {
	using U = calc_t<T>;
	if (!point_in_polygon(l.a, poly) || !point_in_polygon(l.b, poly))
		return false;
	if (l.a == l.b) return true;
	Point<U> a(l.a), d = Point<U>(l.b) - a;
	auto par = [&](const Point<U> &q) {
		return std::abs(d.x) >= std::abs(d.y) ? (q.x - a.x) / d.x
		                                      : (q.y - a.y) / d.y;
	};
	std::vector<U> t{0, 1};
	for (int i = 0, n = poly.size(); i < n; ++i) {
		auto [type, p, q] =
		    segment_intersection(l, Line<T>(poly[i], poly[(i + 1) % n]));
		if (!type) continue;
		t.push_back(std::clamp(par(p), U(0), U(1)));
		if (type == 2) t.push_back(std::clamp(par(q), U(0), U(1)));
	}
	std::sort(t.begin(), t.end());
	Polygon<U> p(poly.begin(), poly.end());
	for (int i = 1; i < int(t.size()); ++i) {
		if (!point_in_polygon(a + d * ((t[i - 1] + t[i]) / 2), p)) return false;
	}
	return true;
}
