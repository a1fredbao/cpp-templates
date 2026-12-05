// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/set_xor_min

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/data_structure/binary_trie.hpp"
#include <iostream>

int main() {
	optimizeIO();
	int q;
	std::cin >> q;
	BinaryTrie trie;
	while (q--) {
		int type;
		unsigned x;
		std::cin >> type >> x;
		if (type == 0) {
			if (trie[x].words_here == 0) trie.insert(x);
		} else if (type == 1) {
			if (trie[x].words_here != 0) {
				int node = trie.build(x, -1);
				--trie.tr[node].words_here;
			}
		} else {
			std::cout << (trie.query_max(x ^ ((1u << BITS) - 1)) ^ x) << '\n';
		}
	}
}
