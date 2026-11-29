// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_D

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/data_structure/chtholly.hpp"
#include <iostream>
#include <limits>

int main() {
	optimizeIO();
	int n, q;
	std::cin >> n >> q;
	ChthollyTree<int> tr;
	tr.init(n, std::numeric_limits<int>::max());
	while (q--) {
		int type, l, r, x;
		std::cin >> type >> l;
		if (type == 0) {
			std::cin >> r >> x;
			tr.assign(l, r + 1, x);
		} else {
			std::cout << tr.query(l, l + 1, [](int &value, auto it) {
				value = it->v;
			}) << '\n';
		}
	}
}
