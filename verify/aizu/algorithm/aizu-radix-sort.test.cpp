// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_6_A

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/algorithm/radix_sort.hpp"
#include <cstdint>
#include <vector>

int main() {
	int n;
	fast_read(n);
	std::vector<uint32_t> a(n);
	for (auto &x : a) fast_read(x);
	radix_sort(a.data(), a.size());
	for (int i = 0; i < n; ++i) write(a[i]), fio.pc(i + 1 == n ? '\n' : ' ');
}
