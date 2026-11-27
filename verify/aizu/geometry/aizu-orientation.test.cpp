// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_1_C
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
	P a, b;
	int q;
	std::cin >> a >> b >> q;
	while (q--) {
		P p;
		std::cin >> p;
		int s = orient(a, b, p);
		std::cout << (s > 0                           ? "COUNTER_CLOCKWISE"
		              : s < 0                         ? "CLOCKWISE"
		              : dot(b - a, p - a) < 0         ? "ONLINE_BACK"
		              : square(b - a) < square(p - a) ? "ONLINE_FRONT"
		                                              : "ON_SEGMENT")
		          << '\n';
	}
}
