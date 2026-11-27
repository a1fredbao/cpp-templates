// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=2804
// competitive-verifier: ERROR 1e-5

#include "../../../src/alfred/geometry/convex.hpp"
#include <iomanip>
#include <iostream>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int n;
	std::cin >> n;
	Polygon<long long> pos(n), ps;
	const Point<long long> dv[] = {
	    {-1,  0},
        { 0, -1},
        { 1,  0},
        { 0,  1}
	};
	for (int i = 1; i < n; ++i) {
		int fa, d;
		std::cin >> fa >> d;
		pos[i] = pos[fa] + dv[d];
	}
	for (auto p : pos) {
		ps.push_back(p);
		ps.push_back(p + Point<long long>(1, 0));
		ps.push_back(p + Point<long long>(1, 1));
		ps.push_back(p + Point<long long>(0, 1));
	}
	auto res = min_bounding_rectangle(convex_hull(ps));
	std::cout << std::fixed << std::setprecision(12) << res.area << '\n';
}
