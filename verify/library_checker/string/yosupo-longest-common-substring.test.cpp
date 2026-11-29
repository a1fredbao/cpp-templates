// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/longest_common_substring

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/string/suffix_array.hpp"
#include <string>
#include <utility>

int main() {
	std::string s, t;
	fast_read(s, t);
	const int n = s.size();
	SuffixArray suffixes(s + '#' + t);
	const auto &order = suffixes.get_sa();
	int best = 0, a = 0, c = 0;
	for (int i = 1; i < int(order.size()); ++i) {
		int x = order[i - 1], y = order[i];
		if (x > y) std::swap(x, y);
		if (x >= n || y <= n) continue;
		int length = suffixes.lcp(x, y);
		if (length > best) best = length, a = x, c = y - n - 1;
	}
	writeln(a, a + best, c, c + best);
}
