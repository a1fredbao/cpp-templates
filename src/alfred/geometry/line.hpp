#pragma once

#include "point.hpp"
#include <algorithm>
#include <optional>
#include <tuple>
#include <vector>

// A directed line a->b; algorithms explicitly interpret it as line/segment.
template <class T>
struct Line {
	Point<T> a{}, b{};
	Line() = default;
	Line(Point<T> a, Point<T> b) : a(a), b(b) {}
};
template <class T>
using Segment = Line<T>;
template <class T>
using Ray = Line<T>;

// +1 left, 0 on boundary, -1 right. Floating tolerance is a distance,
// independent of the length of a->b. Degenerate a==b has orientation zero.
template <class T>
int orient(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	if constexpr (geometry_detail::integer<T>) return sgn(cross(a, b, c));
	else return sgn(cross(a, b, c), dist(a, b));
}

template <class T>
bool to_left(const Point<T> &p, const Line<T> &l) {
	return orient(l.a, l.b, p) > 0;
}

template <class T>
bool point_on_line(const Point<T> &p, const Line<T> &l) {
	return l.a == l.b ? same_point(p, l.a) : orient(l.a, l.b, p) == 0;
}

template <class T>
bool point_on_segment(const Point<T> &p, const Line<T> &l) {
	return point_on_line(p, l) && cmp(std::min(l.a.x, l.b.x), p.x) <= 0 &&
	       cmp(p.x, std::max(l.a.x, l.b.x)) <= 0 &&
	       cmp(std::min(l.a.y, l.b.y), p.y) <= 0 &&
	       cmp(p.y, std::max(l.a.y, l.b.y)) <= 0;
}

// Angular tolerance for floating inputs. A zero direction is parallel.
template <class T>
bool parallel(const Line<T> &a, const Line<T> &b) {
	using R = scalar_t<T>;
	Point<R> u = Point<R>(a.b) - Point<R>(a.a);
	Point<R> v = Point<R>(b.b) - Point<R>(b.a);
	if constexpr (geometry_detail::integer<T>) return cross(u, v) == 0;
	else return sgn(cross(u, v), length(u) * length(v)) == 0;
}

template <class T>
bool orthogonal(const Line<T> &a, const Line<T> &b) {
	using R = scalar_t<T>;
	Point<R> u = Point<R>(a.b) - Point<R>(a.a);
	Point<R> v = Point<R>(b.b) - Point<R>(b.a);
	if constexpr (geometry_detail::integer<T>) return dot(u, v) == 0;
	else return sgn(dot(u, v), length(u) * length(v)) == 0;
}

// nullopt means parallel/coincident/degenerate; origin is a valid answer.
// Do NOT call parallel() first: a tiny nonzero determinant still defines
// an intersection, potentially very far away. Near-parallel is ill-conditioned.
template <class T>
std::optional<Point<calc_t<T>>>
line_intersection(const Line<T> &a, const Line<T> &b) {
	using R = scalar_t<T>;
	using U = calc_t<T>;
	Point<R> u = Point<R>(a.b) - Point<R>(a.a);
	Point<R> v = Point<R>(b.b) - Point<R>(b.a);
	Point<R> w = Point<R>(b.a) - Point<R>(a.a);
	R den = cross(u, v);
	if (den == 0) return std::nullopt;
	return Point<U>(a.a) + Point<U>(u) * (U(cross(w, v)) / U(den));
}

// Zero-length lines act as points in metric operations.
template <class T>
Point<calc_t<T>> projection(const Point<T> &p, const Line<T> &l) {
	using R = scalar_t<T>;
	using U = calc_t<T>;
	Point<U> a(l.a), v(Point<R>(l.b) - Point<R>(l.a));
	if (l.a == l.b) return a;
	Point<U> e = v / length(v), w(Point<R>(p) - Point<R>(l.a));
	return a + e * dot(w, e);
}

template <class T>
Point<calc_t<T>> reflection(const Point<T> &p, const Line<T> &l) {
	return projection(p, l) * calc_t<T>(2) - Point<calc_t<T>>(p);
}

template <class T>
calc_t<T> dist_point_line(const Point<T> &p, const Line<T> &l) {
	using R = scalar_t<T>;
	using U = calc_t<T>;
	if (l.a == l.b) return dist(p, l.a);
	Point<R> v = Point<R>(l.b) - Point<R>(l.a);
	Point<R> w = Point<R>(p) - Point<R>(l.a);
	return std::abs(U(cross(v, w))) / length(v);
}

template <class T>
calc_t<T> dist_point_segment(const Point<T> &p, const Line<T> &l) {
	using R = scalar_t<T>;
	using U = calc_t<T>;
	Point<R> v = Point<R>(l.b) - Point<R>(l.a);
	Point<R> w = Point<R>(p) - Point<R>(l.a);
	if (l.a == l.b || dot(w, v) <= 0) return dist(p, l.a);
	if (dot(Point<R>(p) - Point<R>(l.b), v) >= 0) return dist(p, l.b);
	return std::abs(U(cross(v, w))) / length(v);
}

// 0 disjoint, 1 proper crossing, 2 positive-length overlap, 3 endpoint touch.
template <class T>
int segment_intersection_check(const Line<T> &a, const Line<T> &b) {
	if (a.a == a.b) return point_on_segment(a.a, b) ? 3 : 0;
	if (b.a == b.b) return point_on_segment(b.a, a) ? 3 : 0;
	int x = orient(a.a, a.b, b.a), y = orient(a.a, a.b, b.b);
	int z = orient(b.a, b.b, a.a), w = orient(b.a, b.b, a.b);
	if (x * y < 0 && z * w < 0) return 1;
	if (x == 0 && y == 0 && z == 0 && w == 0) {
		T lx = std::max(std::min(a.a.x, a.b.x), std::min(b.a.x, b.b.x));
		T rx = std::min(std::max(a.a.x, a.b.x), std::max(b.a.x, b.b.x));
		T ly = std::max(std::min(a.a.y, a.b.y), std::min(b.a.y, b.b.y));
		T ry = std::min(std::max(a.a.y, a.b.y), std::max(b.a.y, b.b.y));
		if (cmp(lx, rx) > 0 || cmp(ly, ry) > 0) return 0;
		return cmp(lx, rx) == 0 && cmp(ly, ry) == 0 ? 3 : 2;
	}
	return (x == 0 && point_on_segment(b.a, a)) ||
	               (y == 0 && point_on_segment(b.b, a)) ||
	               (z == 0 && point_on_segment(a.a, b)) ||
	               (w == 0 && point_on_segment(a.b, b))
	           ? 3
			   : 0;
}

// {type, first, second}; for a point intersection first==second.
// Overlap endpoints are lexicographically ordered; type 0 points are unused.
template <class T>
std::tuple<int, Point<calc_t<T>>, Point<calc_t<T>>>
segment_intersection(const Line<T> &a, const Line<T> &b) {
	using U = calc_t<T>;
	int type = segment_intersection_check(a, b);
	if (type == 0) return {0, {}, {}};
	if (type == 1) {
		auto p = *line_intersection(a, b);
		return {1, p, p};
	}
	std::vector<Point<T>> p;
	for (auto q : {a.a, a.b, b.a, b.b}) {
		if (point_on_segment(q, a) && point_on_segment(q, b)) p.push_back(q);
	}
	std::sort(p.begin(), p.end());
	if (type == 3) return {3, Point<U>(p.front()), Point<U>(p.front())};
	return {2, Point<U>(p.front()), Point<U>(p.back())};
}

template <class T>
calc_t<T> dist_segment_segment(const Line<T> &a, const Line<T> &b) {
	if (segment_intersection_check(a, b)) return 0;
	return std::min(
	    {dist_point_segment(a.a, b), dist_point_segment(a.b, b),
		 dist_point_segment(b.a, a), dist_point_segment(b.b, a)}
	);
}
