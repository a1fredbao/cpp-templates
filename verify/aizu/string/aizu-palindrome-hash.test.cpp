// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0063

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/string/hash.hpp"
#include <iostream>
#include <string>

int main() {
	optimizeIO();
	PalindromeCheck palindrome;
	std::string s;
	int answer = 0;
	while (std::cin >> s) {
		palindrome.init(s);
		answer += palindrome.check(0, int(s.size()) - 1);
	}
	std::cout << answer << '\n';
}
