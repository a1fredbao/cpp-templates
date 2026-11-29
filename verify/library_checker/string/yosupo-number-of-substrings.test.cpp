// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/number_of_substrings

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/string/suffix_array.hpp"
#include <string>

int main() {
	std::string s;
	fast_read(s);
	SuffixArray suffixes(s);
	const auto &rank = suffixes.get_rnk();
	const auto &height = suffixes.get_h();
	long long answer = 0;
	for (int i = 0; i < int(s.size()); ++i) {
		answer += s.size() - i - height[rank[i]];
	}
	writeln(answer);
}
