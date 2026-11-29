// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/NTL_1_D

#include "../../../src/alfred/math/prime.hpp"
#include <iostream>

int main() {
	long long n;
	std::cin >> n;
	std::cout << phi(n) << '\n';
}
