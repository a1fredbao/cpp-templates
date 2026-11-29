// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/string/hash.hpp"
#include <string>

int main() {
	std::string text, pattern;
	fast_read(text, pattern);
	HashedString hash;
	hash.init(pattern + text);
	const int n = text.size(), m = pattern.size();
	for (int i = 0; i + m <= n; ++i) {
		// A period of m+i equates the pattern with this text window.
		if (hash.check_period(0, 2 * m + i - 1, m + i)) writeln(i);
	}
}
