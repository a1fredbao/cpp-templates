// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/kth_root_integer

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/core/utils.hpp"

int main() {
	int tests;
	fast_read(tests);
	while (tests--) {
		u64 a;
		int k;
		fast_read(a, k);
		if (k == 1) {
			writeln(a);
			continue;
		}
		if (k == 2) {
			writeln(isqrt(a));
			continue;
		}
		if (k == 4) {
			u64 answer = isqrt<i128>(isqrt<u128>(a));
			writeln(answer);
			continue;
		}
		u64 low = 0, high = u64(1) << ((64 + k - 1) / k);
		while (low < high) {
			u64 mid = low + (high - low + 1) / 2;
			u128 power = 1;
			for (int i = 0; i < k && power <= a; ++i) power *= mid;
			if (power <= a) low = mid;
			else high = mid - 1;
		}
		writeln(low);
	}
}
