// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_A

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/data_structure/appear_statistics.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
	optimizeIO();
	std::string text, pattern;
	std::cin >> text >> pattern;
	int n = text.size(), start = 1;
	AppearStats<char> occurrences(std::vector<char>(text.begin(), text.end()));
	while (start <= n) {
		int position = occurrences.first(start, n, pattern[0], 1);
		if (position == -1) break;
		if (text.compare(position - 1, pattern.size(), pattern) == 0) {
			std::cout << position - 1 << '\n';
		}
		start = position + 1;
	}
}
