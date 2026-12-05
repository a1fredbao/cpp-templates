// competitive-verifier: STANDALONE

#include "../../src/alfred/math/modint.hpp"
#include <cassert>
#include <cstdint>
#include <random>

template <class mint>
void check_modint(uint32_t mod) {
	std::mt19937_64 rng(123456789);
	for (int iteration = 0; iteration < 20000; iteration++) {
		int64_t a = int64_t(rng() % mod);
		mint x = a;
		if (x.val() != 0) {
			assert(x.pow(-1) == x.inv());
		}
	}
}

int main() {
	check_modint<m998>(998244353);
	check_modint<m107>(1000000007);
	check_modint<ModInt<1004535809u>>(1004535809);

	DynamicModInt::set_mod(998244353);
	check_modint<dint>(998244353);
	DynamicModInt::set_mod(1000000007);
	check_modint<dint>(1000000007);
	return 0;
}
