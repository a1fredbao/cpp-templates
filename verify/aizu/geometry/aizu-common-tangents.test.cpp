// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G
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
	Circle<Real> a, b;
	std::cin >> a.p >> a.r >> b.p >> b.r;
	std::vector<P> p;
	for (auto l : common_tangents(a, b)) p.push_back(l.a);
	std::sort(p.begin(), p.end());
	for (auto x : p) std::cout << x.x << ' ' << x.y << '\n';
}
