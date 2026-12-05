// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/enumerate_palindromes

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/string/hash.hpp"
#include <algorithm>
#include <string>

int main() {
	std::string s;
	fast_read(s);
	const int n = s.size();
	PalindromeCheck palindrome(s);
	for (int center = 0; center < 2 * n - 1; ++center) {
		const int left = center / 2, right = (center + 1) / 2;
		int low = 0, high = std::min(left + 1, n - right);
		while (low < high) {
			int radius = (low + high + 1) / 2;
			if (palindrome.check(left - radius + 1, right + radius - 1)) {
				low = radius;
			} else {
				high = radius - 1;
			}
		}
		if (center) fio.pc(' ');
		fio.write(low ? 2 * low - (center % 2 == 0) : 0);
	}
	fio.pc('\n');
}
