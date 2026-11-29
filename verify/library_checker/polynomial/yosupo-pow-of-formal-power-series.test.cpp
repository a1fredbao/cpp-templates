// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/pow_of_formal_power_series

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/poly.hpp"
#include <cstdint>
#include <iostream>

int main() {
	optimizeIO();
	int n;
	int64_t k;
	std::cin >> n >> k;
	Poly<m998> f(n);
	for (auto &x : f) std::cin >> x;
	for (auto x : f.pow(k, n)) std::cout << x << ' ';
	std::cout << '\n';
}
