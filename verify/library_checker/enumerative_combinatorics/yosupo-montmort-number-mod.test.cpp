// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/montmort_number_mod

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/math/modint.hpp"

template <class mint>
void solve(int n) {
	mint value = 1;
	for (int i = 1; i <= n; i++) {
		// D_i = i * D_{i-1} + (-1)^i.
		value *= i;
		if (i & 1) value -= 1;
		else value += 1;
		fio.write(value);
		fio.pc(i == n ? '\n' : ' ');
	}
}

int main() {
	int n, mod;
	fast_read(n, mod);
	if (mod == 1) {
		for (int i = 1; i <= n; i++) {
			fio.write(0);
			fio.pc(i == n ? '\n' : ' ');
		}
	} else if (mod == 2) solve<ModInt<2>>(n);
	else if (mod == 100) solve<ModInt<100>>(n);
	else if (mod == 1000000000) solve<ModInt<1000000000>>(n);
	else {
		DynamicModInt::set_mod(mod);
		solve<dint>(n);
	}
}
