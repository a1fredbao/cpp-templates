// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_H
// competitive-verifier: ERROR 1e-8

#include "../../../src/alfred/geometry/circle.hpp"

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
	Real r;
	std::cin >> n >> r;
	Polygon<Real> p(n);
	for (auto &x : p) std::cin >> x;
	std::cout << circle_polygon_intersection_area(Circle<Real>({}, r), p)
	          << '\n';
}
