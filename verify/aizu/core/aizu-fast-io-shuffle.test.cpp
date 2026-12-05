// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_9_B

#include "../../../src/alfred/core/fast_io.hpp"
#include <algorithm>
#include <string>

int main() {
	std::string s;
	while (fast_read(s), s != "-") {
		int count;
		fast_read(count);
		while (count--) {
			int shift;
			fast_read(shift);
			std::rotate(s.begin(), s.begin() + shift, s.end());
		}
		writeln(s);
	}
}
