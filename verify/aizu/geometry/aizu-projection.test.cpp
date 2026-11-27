// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_1_A
// competitive-verifier: ERROR 1e-8

#include "../../../src/alfred/geometry/line.hpp"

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
	L l;
	int q;
	std::cin >> l.a >> l.b >> q;
	while (q--) {
		P p;
		std::cin >> p;
		auto x = projection(p, l);
		std::cout << x.x << ' ' << x.y << '\n';
	}
}
