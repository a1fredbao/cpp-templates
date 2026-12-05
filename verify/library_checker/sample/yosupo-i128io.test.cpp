// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/many_aplusb_128bit

#include "../../../src/alfred/core/io.hpp"

int main() {
	int T;
	optimizeIO(), std::cin >> T;
	while (T--) {
		i128 a, b;
		std::cin >> a >> b;
		std::cout << a + b << '\n';
	}
	return 0;
}
