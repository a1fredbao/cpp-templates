// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_4_D

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/core/utils.hpp"

int main() {
	int n, minimum, maximum;
	fast_read(n, minimum);
	maximum = minimum;
	long long sum = minimum;
	for (int i = 1; i < n; i += 2) {
		int a, b;
		fast_read(a);
		sum += a;
		if (i + 1 < n) {
			fast_read(b);
			sum += b;
			chkmin(minimum, {a, b});
			chkmax(maximum, {a, b});
		} else {
			chkmin(minimum, a);
			chkmax(maximum, a);
		}
	}
	writeln(minimum, maximum, sum);
}
