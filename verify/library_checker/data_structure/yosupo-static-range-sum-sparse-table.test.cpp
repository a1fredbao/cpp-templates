// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_sum

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/data_structure/sparse_table.hpp"
#include <iostream>
#include <vector>

int main() {
	optimizeIO();
	int n, q;
	std::cin >> n >> q;
	std::vector<long long> a(n);
	for (auto &x : a) std::cin >> x;
	SparseTable<long long> table;
	table.init(a);
	while (q--) {
		int l, r;
		std::cin >> l >> r;
		std::cout << table.disjoint_query(l, r - 1) << '\n';
	}
}
