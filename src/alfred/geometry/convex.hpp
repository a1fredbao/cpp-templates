#pragma once

#include "polygon.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <tuple>
#include <vector>

// O(n log n). Unique CCW vertices, starting at the lexicographic minimum.
// keep retains boundary points; an entirely collinear set is sorted.
template <class T>
Polygon<T> convex_hull(Polygon<T> p, bool keep = false) {
	std::sort(p.begin(), p.end());
	p.erase(std::unique(p.begin(), p.end()), p.end());
	int n = p.size();
	if (n <= 2) return p;
	bool col = true;
	for (int i = 2; i < n; ++i)
		if (orient(p[0], p[1], p[i]) != 0) col = false;
	if (col) return keep ? p : Polygon<T>{p.front(), p.back()};
	Polygon<T> h;
	for (int pass = 0; pass < 2; ++pass) {
		int start = h.size();
		for (const auto &v : p) {
			while (int(h.size()) >= start + 2) {
				int turn = orient(h[h.size() - 2], h.back(), v);
				if (turn > 0 || (keep && turn == 0)) break;
				h.pop_back();
			}
			h.push_back(v);
		}
		h.pop_back();
		std::reverse(p.begin(), p.end());
	}
	return h;
}

// O(n). Input must be a simple polygon in cyclic order. Allows flat corners.
template <class T>
bool is_convex(const Polygon<T> &p) {
	int n = p.size(), turns = 0;
	if (n < 3) return false;
	for (int i = 0; i < n; ++i) {
		int s = orient(p[i], p[(i + 1) % n], p[(i + 2) % n]);
		if (s < 0) turns |= 1;
		if (s > 0) turns |= 2;
	}
	return turns != 3;
}

// O(log n). Requires a STRICT CCW convex polygon (convex_hull's default).
// No repeated closing vertex. Empty / point / segment inputs are supported.
// 0 outside, 1 strictly inside, 2 boundary, matching point_in_polygon.
template <class T>
int point_in_convex(const Point<T> &p, const Polygon<T> &h) {
	int n = h.size();
	if (!n) return 0;
	if (n == 1) return point_on_segment(p, Line<T>(h[0], h[0])) ? 2 : 0;
	if (n == 2) return point_on_segment(p, Line<T>(h[0], h[1])) ? 2 : 0;
	int left = orient(h[0], h[1], p), right = orient(h[0], h[n - 1], p);
	if (left == 0) return point_on_segment(p, Line<T>(h[0], h[1])) ? 2 : 0;
	if (right == 0) return point_on_segment(p, Line<T>(h[0], h[n - 1])) ? 2 : 0;
	if (left < 0 || right > 0) return 0;
	int lo = 1, hi = n - 1;
	while (hi - lo > 1) {
		int mid = (lo + hi) / 2;
		if (orient(h[0], h[mid], p) >= 0) lo = mid;
		else hi = mid;
	}
	int s = orient(h[lo], h[hi], p);
	return s < 0 ? 0 : (s == 0 ? 2 : 1);
}

// O(n), strict CCW convex input. Returns {distance, endpoint, endpoint}.
// Empty input returns {0, {}, {}}. Integer comparisons use squared distances.
template <class T>
std::tuple<calc_t<T>, Point<T>, Point<T>> convex_diameter(const Polygon<T> &p) {
	int n = p.size();
	if (!n) return {0, {}, {}};
	int a = 0, b = 0, j = n > 1 ? 1 : 0;
	scalar_t<T> best = 0;
	auto upd = [&](int i, int k) {
		auto d = dist2(p[i], p[k]);
		if (d > best) best = d, a = i, b = k;
	};
	for (int i = 0; i < n; ++i) {
		int ni = (i + 1) % n;
		auto ht = [&](int k) { return cross(p[i], p[ni], p[k]); };
		while (ht((j + 1) % n) > ht(j)) j = (j + 1) % n;
		upd(i, j);
		upd(ni, j);
		if (ht((j + 1) % n) == ht(j)) {
			upd(i, (j + 1) % n);
			upd(ni, (j + 1) % n);
		}
	}
	return {std::sqrt(calc_t<T>(best)), p[a], p[b]};
}

// O(n^2), strict CCW convex input. Returns actual (not doubled) area.
template <class T>
calc_t<T> max_triangle_area(const Polygon<T> &p) {
	int n = p.size();
	scalar_t<T> best = 0;
	for (int i = 0; i + 2 < n; ++i) {
		int k = i + 2;
		for (int j = i + 1; j + 1 < n; ++j) {
			k = std::max(k, j + 1);
			while (k + 1 < n &&
			       cross(p[i], p[j], p[k + 1]) >= cross(p[i], p[j], p[k]))
				++k;
			best = std::max(best, cross(p[i], p[j], p[k]));
		}
	}
	return calc_t<T>(best) / 2;
}

template <class T>
struct BoundingRectangleResult {
	calc_t<T> area = 0, per = 0;
	Polygon<calc_t<T>> area_rect, per_rect;
};

// O(n), strict CCW convex input. Area/perimeter optima are independent.
// Rectangles have four CCW vertices. A segment has area 0 and perimeter 2d.
template <class T>
BoundingRectangleResult<T> min_bounding_rectangle(const Polygon<T> &p) {
	using U = calc_t<T>;
	using R = scalar_t<T>;
	BoundingRectangleResult<T> res;
	int n = p.size();
	if (!n) return res;
	if (n <= 2) {
		res.per = 2 * dist(p.front(), p.back());
		res.area_rect = res.per_rect = {
		    Point<U>(p.front()), Point<U>(p.back()), Point<U>(p.back()),
		    Point<U>(p.front())
		};
		return res;
	}
	int top = 0, right = 0, left = 0;
	for (int i = 0; i < n; ++i) {
		Point<R> e = Point<R>(p[(i + 1) % n]) - Point<R>(p[i]);
		auto h = [&](int k) { return cross(p[i], p[(i + 1) % n], p[k]); };
		auto x = [&](int k) { return dot(e, Point<R>(p[k]) - Point<R>(p[i])); };
		if (i == 0) {
			for (int k = 1; k < n; ++k) {
				if (h(k) > h(top)) top = k;
				if (x(k) > x(right)) right = k;
				if (x(k) < x(left)) left = k;
			}
		}
		while (h((top + 1) % n) > h(top)) top = (top + 1) % n;
		while (x((right + 1) % n) > x(right)) right = (right + 1) % n;
		while (x((left + 1) % n) < x(left)) left = (left + 1) % n;
		U len = std::sqrt(U(square(e)));
		U ht = U(h(top)) / len, w = U(x(right) - x(left)) / len;
		U ar = w * ht, pe = 2 * (w + ht);
		Point<U> u = Point<U>(e) / len, v = rotate_90(u);
		Point<U> o = Point<U>(p[i]) + u * (U(x(left)) / len);
		Polygon<U> r{o, o + u * w, o + u * w + v * ht, o + v * ht};
		if (i == 0 || ar < res.area) res.area = ar, res.area_rect = r;
		if (i == 0 || pe < res.per) res.per = pe, res.per_rect = r;
	}
	return res;
}

// O(n+m), strict CCW convex inputs; points and segments are also supported.
// Result starts at the lowest (then leftmost) vertex and has no flat corners.
// All coordinate sums/differences must fit T; predicates must fit scalar_t<T>.
template <class T>
Polygon<T> minkowski_sum(Polygon<T> a, Polygon<T> b) {
	if (a.empty() || b.empty()) return {};
	auto prep = [](Polygon<T> &p) {
		auto it = std::min_element(p.begin(), p.end(), [](auto a, auto b) {
			return a.y < b.y || (a.y == b.y && a.x < b.x);
		});
		std::rotate(p.begin(), it, p.end());
	};
	prep(a);
	prep(b);
	if (a.size() == 1) {
		for (auto &v : b) v += a[0];
		return b;
	}
	if (b.size() == 1) {
		for (auto &v : a) v += b[0];
		return a;
	}
	auto half = [](const Point<T> &v) {
		return v.y < 0 || (v.y == 0 && v.x < 0);
	};
	int n = a.size(), m = b.size(), i = 0, j = 0;
	Polygon<T> res;
	while (i < n || j < m) {
		res.push_back(a[i % n] + b[j % m]);
		if (i == n) {
			++j;
			continue;
		}
		if (j == m) {
			++i;
			continue;
		}
		Point<T> u = a[(i + 1) % n] - a[i], v = b[(j + 1) % m] - b[j];
		auto c = cross(u, v);
		if (half(u) == half(v) && c == 0) ++i, ++j;
		else if (half(u) < half(v) || (half(u) == half(v) && c > 0)) ++i;
		else ++j;
	}
	return res;
}

// O(n+m), strict CCW convex inputs, including points and segments.
// Empty-set distance is +infinity.
template <class T>
calc_t<T> min_dist_convex(const Polygon<T> &a, const Polygon<T> &b) {
	using U = calc_t<T>;
	if (a.empty() || b.empty()) return std::numeric_limits<U>::infinity();
	Polygon<T> neg;
	for (const auto &p : b) neg.push_back(-p);
	auto d = minkowski_sum(a, neg);
	if (point_in_convex(Point<T>(), d)) return 0;
	U ans = std::numeric_limits<U>::infinity();
	for (int i = 0, n = d.size(); i < n; ++i)
		ans = std::min(
		    ans, dist_point_segment(Point<T>(), Line<T>(d[i], d[(i + 1) % n]))
		);
	return ans;
}
