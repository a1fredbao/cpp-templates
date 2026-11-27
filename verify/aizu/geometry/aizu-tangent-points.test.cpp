// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_F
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
	P p;
	Circle<Real> c;
	std::cin >> p >> c.p >> c.r;
	auto z = tangent_points(p, c);
	std::sort(z.begin(), z.end());
	for (auto x : z) std::cout << x.x << ' ' << x.y << '\n';
}
