// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_2_B

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/core/utils.hpp"

int main() {
	int a, b, c;
	fast_read(a, b, c);
	write(in_range(b, a + 1, c - 1) ? "Yes\n" : "No\n");
}
