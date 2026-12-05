// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP2_5_A

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/algorithm/radix_sort.hpp"
#include <cstdint>
#include <vector>

int main() {
	int n;
	fast_read(n);
	std::vector<uint64_t> points(n);
	for (auto &point : points) {
		int x, y;
		fast_read(x, y);
		uint32_t a = uint32_t(x) ^ (1u << 31);
		uint32_t b = uint32_t(y) ^ (1u << 31);
		point = (uint64_t(a) << 32) | b;
	}
	radix_sort<uint64_t, 8>(points.data(), points.size());
	for (uint64_t point : points) {
		writeln(
		    int64_t(point >> 32) - (int64_t(1) << 31),
		    int64_t(uint32_t(point)) - (int64_t(1) << 31)
		);
	}
}
