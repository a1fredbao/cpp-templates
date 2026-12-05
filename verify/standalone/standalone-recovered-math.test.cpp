// competitive-verifier: STANDALONE

#include "../../src/alfred/math/lagrange.hpp"
#include "../../src/alfred/math/modint.hpp"
#include <cassert>
#include <vector>

using mint = m998;

int main() {
	std::vector<mint> cy{0};
	mint sum = 0;
	for (int i = 1; i <= 8; i++) {
		sum += mint(i).pow(3);
		cy.push_back(sum);
	}
	for (int i = 0; i <= 20; i++) {
		mint want = 0;
		for (int j = 1; j <= i; j++) want += mint(j).pow(3);
		assert(cont_lagrange(cy, i) == want);
	}
	for (int k = 0; k <= 8; k++) {
		for (int i = 0; i <= 20; i++) {
			mint want = 0;
			for (int j = 1; j <= i; j++) want += mint(j).pow(k);
			assert(sum_of_kth_powers(mint(i), k) == want);
		}
	}

	return 0;
}
