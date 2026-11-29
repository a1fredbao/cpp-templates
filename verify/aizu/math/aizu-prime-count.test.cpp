// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/problems/0009

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/math/prime.hpp"
#include <algorithm>
#include <iostream>

int main() {
	optimizeIO();
	std::vector<int> queries;
	for (int n; std::cin >> n;) queries.push_back(n);
	if (queries.empty()) return 0;
	auto [primes, least] = euler_sieve(*std::max_element(queries.begin(), queries.end()));
	for (int n : queries) {
		std::cout << std::upper_bound(primes.begin(), primes.end(), n) - primes.begin() << '\n';
	}
}
