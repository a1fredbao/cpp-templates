// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_D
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
	int q;
	std::cin >> q;
	while (q--) {
		L a, b;
		std::cin >> a.a >> a.b >> b.a >> b.b;
		std::cout << min_dist_convex(
		                 convex_hull(Polygon<Real>{a.a, a.b}),
		                 convex_hull(Polygon<Real>{b.a, b.b})
		             )
		          << '\n';
	}
}
