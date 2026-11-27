// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_A
// competitive-verifier: ERROR 1e-8

#include "../../../src/alfred/geometry/convex.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>

using Real = long double;
using P = Point<Real>;
using L = Line<Real>;

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout << std::fixed << std::setprecision(15);
	int n;
	std::cin >> n;
	Polygon<long long> p(n);
	for (auto &x : p) std::cin >> x;
	auto h = convex_hull(p, true);
	auto low = std::min_element(h.begin(), h.end(), [](auto a, auto b) {
		return std::pair(a.y, a.x) < std::pair(b.y, b.x);
	});
	std::rotate(h.begin(), low, h.end());
	std::cout << h.size() << '\n';
	for (auto x : h) std::cout << x.x << ' ' << x.y << '\n';
}
