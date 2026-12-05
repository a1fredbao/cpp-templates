// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_convex_hull

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/geometry/convex.hpp"
#include <iostream>

int main() {
	int T;
	optimizeIO(), std::cin >> T;
	while (T--) {
		int n;
		std::cin >> n;
		std::vector<Point<long long>> p(n);
		for (auto &[x, y] : p) std::cin >> x >> y;
		auto hull = convex_hull(p);
		write_vec(hull);
	}
	return 0;
}
