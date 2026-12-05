// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/graph/dinic.hpp"
#include <iostream>

int main() {
	optimizeIO();
	int n, m;
	std::cin >> n >> m;
	MaxFlow<long long> flow;
	flow.init(n, m);
	while (m--) {
		int u, v;
		long long c;
		std::cin >> u >> v >> c;
		flow.add(u, v, c);
	}
	std::cout << flow.maxflow(0, n - 1) << '\n';
}
