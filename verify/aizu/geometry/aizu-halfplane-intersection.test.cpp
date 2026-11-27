// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C
// competitive-verifier: ERROR 1e-5

#include "../../../src/alfred/geometry/halfplane.hpp"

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
	int n, q;
	std::cin >> n;
	Polygon<Real> p(n);
	for (auto &x : p) std::cin >> x;
	std::cin >> q;
	while (q--) {
		L l;
		std::cin >> l.a >> l.b;
		std::vector<Halfplane<Real>> hs;
		for (int i = 0; i < n; ++i) hs.emplace_back(p[i], p[(i + 1) % n]);
		hs.emplace_back(l.a, l.b);
		std::cout << area(halfplane_intersection(hs)) / 2 << '\n';
	}
}
