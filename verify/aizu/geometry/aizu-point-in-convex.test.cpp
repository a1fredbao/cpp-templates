// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0412

#include "../../../src/alfred/geometry/convex.hpp"
#include <iostream>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int n;
	std::cin >> n;
	Polygon<long long> p(n);
	for (auto &v : p) {
		std::cin >> v;
		v *= 10000;
	}
	p = convex_hull(p);
	int q;
	std::cin >> q;
	while (q--) {
		Point<long long> v;
		std::cin >> v;
		std::cout << (point_in_convex(v * 9999LL, p) ? 1 : 0) << '\n';
	}
}
