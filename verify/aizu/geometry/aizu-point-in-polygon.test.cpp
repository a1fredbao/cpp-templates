// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_C
// competitive-verifier: ERROR 1e-8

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
	Polygon<long long> p(n);
	for (auto &x : p) std::cin >> x;
	std::cin >> q;
	while (q--) {
		Point<long long> x;
		std::cin >> x;
		int s = point_in_polygon(x, p);
		std::cout << (s == 2 ? 1 : s == 1 ? 2 : 0) << '\n';
	}
}
