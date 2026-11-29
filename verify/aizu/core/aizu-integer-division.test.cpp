// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_4_A
// competitive-verifier: ERROR 1e-8

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/core/utils.hpp"
#include <iomanip>
#include <iostream>

int main() {
	optimizeIO();
	long long a, b;
	std::cin >> a >> b;
	long long quotient = floor_div(a, b);
	long long remainder = a - (ceil_div(a, b) - 1) * b;
	if (remainder == b) remainder = 0;
	std::cout << quotient << ' ' << remainder << ' '
	          << std::fixed << std::setprecision(12) << double(a) / b << '\n';
}
