// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/bitwise_and_convolution

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/fast_walsh_hadamard.hpp"
#include <algorithm>
#include <iostream>

int main() {
	optimizeIO();
	int n;
	std::cin >> n;
	std::vector<m998> a(1 << n), b(1 << n);
	for (auto &x : a) std::cin >> x;
	for (auto &x : b) std::cin >> x;
	// Complementing every index exchanges bitwise OR and bitwise AND.
	std::reverse(a.begin(), a.end());
	std::reverse(b.begin(), b.end());
	auto c = or_conv(a, b);
	std::reverse(c.begin(), c.end());
	for (auto x : c) std::cout << x << ' ';
	std::cout << '\n';
}
