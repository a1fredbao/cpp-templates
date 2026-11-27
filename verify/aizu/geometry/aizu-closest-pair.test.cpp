// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_5_A
// competitive-verifier: ERROR 1e-8

#include "../../../src/alfred/geometry/closest_pair.hpp"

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
	int n;
	std::cin >> n;
	Polygon<Real> p(n);
	for (auto &x : p) std::cin >> x;
	std::cout << std::sqrt(closest_pair(p).dis2) << '\n';
}
