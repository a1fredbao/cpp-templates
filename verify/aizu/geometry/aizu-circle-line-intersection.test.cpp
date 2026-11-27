// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_D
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
	Circle<Real> c;
	int q;
	std::cin >> c.p >> c.r >> q;
	while (q--) {
		L l;
		std::cin >> l.a >> l.b;
		auto p = circle_line_intersection(c, l);
		if (p.size() == 1) p.push_back(p[0]);
		std::sort(p.begin(), p.end());
		std::cout << p[0].x << ' ' << p[0].y << ' ' << p[1].x << ' ' << p[1].y
		          << '\n';
	}
}
