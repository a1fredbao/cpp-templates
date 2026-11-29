// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/poly.hpp"
#include <cstdint>
#include <iostream>

int main() {
	optimizeIO();
	int d;
	int64_t k;
	std::cin >> d >> k;
	Poly<m998> a(d), q(d + 1);
	for (auto &x : a) std::cin >> x;
	q[0] = 1;
	for (int i = 1; i <= d; i++) {
		std::cin >> q[i];
		q[i] = -q[i];
	}
	auto p = (a * q).trunc(d);
	std::cout << Poly<m998>::linear_recurrence(p, q, k) << '\n';
}
