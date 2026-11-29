// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/ALDS1_1_B

#include "../../../src/alfred/math/number_theory.hpp"
#include <iostream>

int main() {
	int x, y;
	std::cin >> x >> y;
	std::cout << gcd(x, y) << '\n';
}
