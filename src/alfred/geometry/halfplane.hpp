#pragma once

#include "polygon.hpp"
#include <algorithm>
#include <cassert>
#include <deque>
#include <vector>

// Closed left half-plane of a->b. Coefficients mean A*x+B*y+C >= 0.
template <class T>
struct Halfplane : Line<T> {
	using Line<T>::Line;
	Halfplane() = default;
	Halfplane(T A, T B, T C) {
		static_assert(
		    !geometry_detail::integer<T>, "Coefficients need floating T"
		);
		assert(A != 0 || B != 0);
		T s = std::max(std::abs(A), std::abs(B));
		this->a = std::abs(A) >= std::abs(B) ? Point<T>(-C / A, 0)
		                                     : Point<T>(0, -C / B);
		// Scale the direction so adding it to a large anchor remains visible.
		T step = std::max({T(1), std::abs(this->a.x), std::abs(this->a.y)});
		this->b = this->a + Point<T>(B / s, -A / s) * step;
	}
};

// O(n log n). Returns a CCW polygon only for a bounded intersection with
// positive area; empty/unbounded/point/segment/invalid all return {}.
// Add a problem-appropriate bounding box yourself if the answer is unbounded.
// Floating point near-parallel constraints are inherently ill-conditioned.
template <class T>
Polygon<calc_t<T>> halfplane_intersection(std::vector<Halfplane<T>> hs) {
	using U = calc_t<T>;
	using HP = Halfplane<U>;
	auto dir = [](const HP &h) { return h.b - h.a; };
	std::vector<HP> a;
	for (const auto &h : hs) {
		if (h.a == h.b) return {};
		a.emplace_back(Point<U>(h.a), Point<U>(h.b));
	}
	// Raw angular order; eps in std::sort would violate strict weak ordering.
	std::sort(a.begin(), a.end(), [&](const HP &x, const HP &y) {
		return polar_cmp(dir(x), dir(y));
	});
	std::vector<HP> ls;
	for (const auto &h : a) {
		if (!ls.empty() && cross(dir(ls.back()), dir(h)) == 0 &&
		    dot(dir(ls.back()), dir(h)) > 0) {
			if (cross(dir(h), h.a - ls.back().a) > 0) ls.back() = h;
		} else ls.push_back(h);
	}
	int n = ls.size();
	if (n < 3) return {};
	// No cyclic gap may reach pi: otherwise the recession cone is nontrivial.
	for (int i = 0; i < n; ++i) {
		if (cross(dir(ls[i]), dir(ls[(i + 1) % n])) <= 0) return {};
	}
	auto out = [](const HP &h, const HP &x, const HP &y) {
		auto p = line_intersection(x, y);
		return !p || orient(h.a, h.b, *p) < 0;
	};
	std::deque<HP> q;
	for (const auto &h : ls) {
		while (q.size() > 1 && out(h, q[q.size() - 2], q.back())) q.pop_back();
		while (q.size() > 1 && out(h, q[0], q[1])) q.pop_front();
		if (!q.empty() && cross(dir(q.back()), dir(h)) == 0) return {};
		q.push_back(h);
	}
	while (q.size() > 2 && out(q.front(), q[q.size() - 2], q.back()))
		q.pop_back();
	while (q.size() > 2 && out(q.back(), q[0], q[1])) q.pop_front();
	if (q.size() < 3) return {};
	Polygon<U> p;
	for (int i = 0, m = q.size(); i < m; ++i) {
		auto x = line_intersection(q[i], q[(i + 1) % m]);
		if (!x) return {};
		if (p.empty() || p.back() != *x) p.push_back(*x);
	}
	if (p.size() > 1 && p.front() == p.back()) p.pop_back();
	if (area(p) <= 0) return {};
	return p;
}
