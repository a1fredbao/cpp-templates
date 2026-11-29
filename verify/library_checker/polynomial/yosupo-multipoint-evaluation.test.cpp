// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/multipoint_evaluation

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/poly.hpp"
#include "../../../src/alfred/math/lagrange.hpp"
#include <iostream>

int main() {
	int n, m;
	optimizeIO(), std::cin >> n >> m;
	Poly<m998> f(n);
	std::vector<m998> x(m);
	for (auto &value : f) std::cin >> value;
	for (auto &value : x) std::cin >> value;
	std::vector<m998> result;
	if (n <= 64 && m <= 256) {
		// Interpolate small polynomials from consecutive samples, then query
		// the requested points through the incremental Lagrange interface.
		Lagrange<m998> lagrange;
		for (int i = 0; i < n; i++) {
			m998 value = 0;
			for (int j = n - 1; j >= 0; j--) value = value * i + f[j];
			lagrange.insert(i, value);
		}
		for (auto point : x) result.push_back(lagrange.query(point));
	} else result = f.eval(x);
	for (auto value : result) std::cout << value << ' ';
	return 0;
}
