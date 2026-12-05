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
	AppearStats<char> occurrences;
	occurrences.init(std::vector<char>(text.begin(), text.end()));
	std::vector<int> answer;
	int end = int(text.size()) - 1;
	while (end >= 0) {
		int position = occurrences.last(0, end, pattern[0]);
		if (position == -1) break;
		if (text.compare(position, pattern.size(), pattern) == 0) {
			answer.push_back(position);
		}
		end = position - 1;
	}
	for (auto it = answer.rbegin(); it != answer.rend(); ++it) {
		std::cout << *it << '\n';
	}
}
