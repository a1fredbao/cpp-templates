// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/associative_array

#include "../../../src/alfred/core/fast_io.hpp"
#include "../../../src/alfred/data_structure/hashmap.hpp"

int main() {
	int q;
	fast_read(q);
	HashMap<unsigned long long, unsigned long long> map(q);
	while (q--) {
		int type;
		unsigned long long key, value;
		fast_read(type, key);
		if (type == 0) {
			fast_read(value);
			map[key] = value;
		} else {
			writeln(map.contains(key) ? map[key] : 0);
		}
	}
}
