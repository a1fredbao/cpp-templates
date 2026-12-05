// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/many_aplusb

#include "../../../src/alfred/core/fast_io.hpp"

int main() {
	unsigned tests;
	fast_read(tests);
	while (tests--) {
		unsigned long long a, b;
		fast_read(a, b);
		writeln(a + b);
	}
}
