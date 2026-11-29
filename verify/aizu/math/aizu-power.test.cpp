// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/NTL_1_B

#include "../../../src/alfred/math/speed_of_light_power.hpp"
#include <iostream>

int main() {
	int base;
	long long exponent;
	std::cin >> base >> exponent;
	if (base == 2) {
		SOLPower<2, m107> powers;
		std::cout << powers.power(exponent) << '\n';
	} else {
		std::cout << m107(base).pow(exponent) << '\n';
	}
}
