// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/polynomial_interpolation

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/poly.hpp"
#include "../../../src/alfred/math/lagrange.hpp"
#include <iostream>

int main() {
	int n;
	optimizeIO(), std::cin >> n;
	std::vector<m998> x(n), y(n);
	for (auto &value : x) std::cin >> value;
	for (auto &value : y) std::cin >> value;
	// Quadratic interpolation is useful for small inputs; use the product tree
	// for the large official cases. Both paths produce the judged coefficients.
	std::vector<m998> result;
	if (n <= 64) result = Lagrange<m998>(x, y).coef();
	else result = Poly<m998>::interpolate(x, y);
	for (auto value : result) std::cout << value << ' ';
	return 0;
}
