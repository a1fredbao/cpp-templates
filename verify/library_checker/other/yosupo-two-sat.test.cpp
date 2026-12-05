// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/two_sat

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/graph/two_sat.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

int main() {
	std::string s;
	int n, m;
	optimizeIO(), std::cin >> s >> s >> n >> m;

	TwoSAT TS(n);

	std::vector<std::pair<int, int>> clauses(m);
	for (auto &[x, y] : clauses) {
		int zero;
		std::cin >> x >> y >> zero;
		if (x > y) std::swap(x, y);
	}
	std::sort(clauses.begin(), clauses.end());
	clauses.erase(std::unique(clauses.begin(), clauses.end()), clauses.end());
	for (auto [x, y] : clauses) {
		if (x == y) {
			TS.set(std::abs(x) - 1, x > 0);
		} else if (x != -y) {
			// (a or b) and (!a or !b) require exactly one literal true.
			std::pair<int, int> opposite{-y, -x};
			if (std::binary_search(clauses.begin(), clauses.end(), opposite)) {
				if (std::pair{x, y} < opposite) {
					if ((x > 0) == (y > 0)) {
						TS.diff(std::abs(x) - 1, std::abs(y) - 1);
					} else {
						TS.same(std::abs(x) - 1, std::abs(y) - 1);
					}
				}
			} else {
				TS.add(std::abs(x) - 1, x > 0, std::abs(y) - 1, y > 0);
			}
		}
	}

	TS.init();

	if (TS.has_solution()) {
		std::cout << "s SATISFIABLE\nv ";
		std::vector<int> res = TS.solve();
		for (int i = 0; i < n; i++) {
			if (res[i] == 0) {
				std::cout << -(i + 1) << ' ';
			} else {
				std::cout << i + 1 << ' ';
			}
		}
		std::cout << "0\n";
	} else {
		std::cout << "s UNSATISFIABLE\n";
	}

	return 0;
}
