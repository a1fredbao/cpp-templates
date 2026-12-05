// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/ALDS1_10_A

#include "../../../src/alfred/math/linear_algebra.hpp"
#include <iostream>

int main() {
	int n;
	std::cin >> n;
	Matrix<long long> transition{{1, 1}, {1, 0}};
	std::cout << power(transition, n)[0][0] << '\n';
}
