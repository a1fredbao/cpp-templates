// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_8_A

#include "../../../src/alfred/core/fast_io.hpp"

int main() {
	for (int c; (c = fio.nc()) != EOF && c != '\n';) {
		if ('a' <= c && c <= 'z') c += 'A' - 'a';
		else if ('A' <= c && c <= 'Z') c += 'a' - 'A';
		fio.pc(char(c));
	}
	fio.pc('\n');
}
