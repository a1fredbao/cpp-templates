// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/find_linear_recurrence

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/poly.hpp"
#include <iostream>

int main() {
	optimizeIO();
	int n;
	std::cin >> n;
	Poly<m998> a(n);
	for (auto &x : a) std::cin >> x;
	auto q = Poly<m998>::berlekamp_massey(a);
	std::cout << q.n() - 1 << '\n';
	for (int i = 1; i < q.n(); i++) std::cout << -q[i] << ' ';
	std::cout << '\n';
}
