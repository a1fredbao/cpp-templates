// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0008

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/core/utils.hpp"
#include <array>
#include <iostream>
#include <numeric>

int main() {
	optimizeIO();
	std::array<int, 51> count{};
	for (const auto &digits : range_traverse(4, 0, 9)) {
		++count[std::accumulate(digits.begin(), digits.end(), 0)];
	}
	for (int n; std::cin >> n;) std::cout << count[n] << '\n';
}
