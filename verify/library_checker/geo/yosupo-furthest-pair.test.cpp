// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/furthest_pair

#include "../../../src/alfred/geometry/convex.hpp"
#include <algorithm>
#include <iostream>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int t;
	std::cin >> t;
	while (t--) {
		int n;
		std::cin >> n;
		std::vector<Point<long long>> p(n);
		for (auto &x : p) std::cin >> x;
		auto [d, a, b] = convex_diameter(convex_hull(p));
		int i = std::find(p.begin(), p.end(), a) - p.begin();
		int j = std::find(p.begin(), p.end(), b) - p.begin();
		if (i == j) j = i == 0 ? 1 : 0;
		std::cout << i << ' ' << j << '\n';
	}
}
