// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_D

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/algorithm/discretization.hpp"
#include "../../../src/alfred/data_structure/fenwick.hpp"
#include <algorithm>
#include <iostream>
#include <vector>

struct Length {
	int value = 0;
	Length &operator+=(Length other) {
		value = std::max(value, other.value);
		return *this;
	}
};

int main() {
	optimizeIO();
	int n;
	std::cin >> n;
	std::vector<int> a(n);
	for (auto &x : a) std::cin >> x;
	Mess<int> coordinates(a);
	Fenwick<Length> lengths;
	lengths.init(coordinates.size());
	for (int x : a) {
		int index = coordinates.query(x) - 1;
		lengths.update(index, Length{lengths.query(index - 1).value + 1});
	}
	std::cout << lengths.query(coordinates.size() - 1).value << '\n';
}
