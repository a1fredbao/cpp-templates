// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/math/linear_algebra.hpp"
#include <cstdint>
#include <vector>

int main() {
	int t;
	fast_read(t);
	while (t--) {
		int n, m;
		fast_read(n);
		std::vector<uint32_t> u(n);
		for (auto &x : u) fast_read(x);
		fast_read(m);
		XORBasis<uint32_t> y, answer;
		for (int i = 0; i < m; i++) {
			uint32_t x;
			fast_read(x);
			y.insert(x);
		}
		XORBasis<uint64_t> lifted;
		for (uint32_t x : u) {
			// The high half is x modulo Y; the low half retains x.
			uint64_t z = (uint64_t(y.min(x)) << 30) | x;
			z = lifted.min(z);
			lifted.insert(z);
			// Zero high half means the represented vector belongs to X and Y.
			if ((z >> 30) == 0) answer.insert(uint32_t(z));
		}
		fio.write(answer.size());
		for (uint32_t x : answer.rebuild()) {
			fio.pc(' ');
			fio.write(x);
		}
		fio.pc('\n');
	}
}
