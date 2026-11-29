// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/ITP1_6_D

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/linear_algebra.hpp"
#include <iostream>

int main() {
	optimizeIO();
	int n, m;
	std::cin >> n >> m;
	Matrix<long long> a(n, m);
	std::vector<long long> b(m);
	for (auto &row : a) for (auto &x : row) std::cin >> x;
	for (auto &x : b) std::cin >> x;
	for (auto x : a * b) std::cout << x << '\n';
}
