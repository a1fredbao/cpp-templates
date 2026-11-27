// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/closest_pair

#include "../../../src/alfred/geometry/closest_pair.hpp"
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
		auto ans = closest_pair(p);
		std::cout << ans.first << ' ' << ans.second << '\n';
	}
}
