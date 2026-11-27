#pragma once

#include "polygon.hpp"

#include <algorithm>
#include <vector>

template <class T>
struct ClosestPairResult {
	scalar_t<T> dis2 = 0;
	int first = -1, second = -1;
};

// O(n log n) time, O(n) memory. Returns ORIGINAL indices and squared distance.
// Repeated points are allowed; n < 2 returns {0, -1, -1}. No epsilon or sqrt.
// Integer squared differences and their sum must fit scalar_t<T>.
template <class T>
ClosestPairResult<T> closest_pair(const Polygon<T> &ps) {
	using R = scalar_t<T>;
	int n = ps.size();
	if (n < 2) return {};
	struct Node {
		Point<T> p;
		int id;
	};
	std::vector<Node> p(n), buf(n);
	for (int i = 0; i < n; ++i) p[i] = {ps[i], i};
	std::sort(p.begin(), p.end(), [](const Node &a, const Node &b) {
		return a.p < b.p;
	});
	for (int i = 1; i < n; ++i)
		if (p[i].p == p[i - 1].p) return {0, p[i - 1].id, p[i].id};
	ClosestPairResult<T> best{dist2(p[0].p, p[1].p), p[0].id, p[1].id};
	auto upd = [&](const Node &a, const Node &b) {
		R d = dist2(a.p, b.p);
		if (d < best.dis2) best = {d, a.id, b.id};
	};
	auto by_y = [](const Node &a, const Node &b) {
		return a.p.y < b.p.y || (a.p.y == b.p.y && a.p.x < b.p.x);
	};
	auto solve = [&](auto &&self, int l, int r) -> void {
		if (r - l <= 3) {
			for (int i = l; i < r; ++i)
				for (int j = l; j < i; ++j) upd(p[i], p[j]);
			std::sort(p.begin() + l, p.begin() + r, by_y);
			return;
		}
		int mid = (l + r) / 2;
		R x = p[mid].p.x;
		self(self, l, mid);
		self(self, mid, r);
		std::merge(
		    p.begin() + l, p.begin() + mid, p.begin() + mid, p.begin() + r,
		    buf.begin() + l, by_y
		);
		std::copy(buf.begin() + l, buf.begin() + r, p.begin() + l);
		int siz = 0;
		for (int i = l; i < r; ++i) {
			R dx = R(p[i].p.x) - x;
			if (dx * dx >= best.dis2) continue;
			for (int j = siz - 1; j >= 0; --j) {
				R dy = R(p[i].p.y) - R(buf[l + j].p.y);
				if (dy * dy >= best.dis2) break;
				upd(p[i], buf[l + j]);
			}
			buf[l + siz++] = p[i];
		}
	};
	solve(solve, 0, n);
	return best;
}
