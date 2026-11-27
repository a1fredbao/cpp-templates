// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C
// competitive-verifier: ERROR 1e-5

#include "../../../src/alfred/geometry/polygon.hpp"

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
		std::cout << area(cut_polygon(p, l)) / 2 << '\n';
	}
}
