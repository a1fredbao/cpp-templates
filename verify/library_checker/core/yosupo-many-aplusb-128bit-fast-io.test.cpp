// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/many_aplusb_128bit

#include "../../../src/alfred/core/fast_io.hpp"

int main() {
	int tests;
	fast_read(tests);
	while (tests--) {
		i128 a, b;
		fast_read(a, b);
		fio.writeln(a + b);
	}
	fio.flush();
}
