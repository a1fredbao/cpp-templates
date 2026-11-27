// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_5_B
// competitive-verifier: ERROR 1e-6

#include "../../../src/alfred/geometry/circle.hpp"
#include <iomanip>
#include <iostream>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int n;
	std::cin >> n;
	Polygon<long long> p(n);
	for (auto &x : p) std::cin >> x;
	auto c = minimum_enclosing_circle(p);
	std::cout << std::fixed << std::setprecision(15) << c.p.x << ' ' << c.p.y
	          << ' ' << c.r << '\n';
}
