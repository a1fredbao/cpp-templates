// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B

#include "../../../src/alfred/core/io.hpp"
#include "../../../src/alfred/graph/min_cost_flow.hpp"
#include <iostream>

int main() {
	optimizeIO();
	int n, m;
	long long required;
	std::cin >> n >> m >> required;
	MCMF_Dijkstra<long long, long long> flow;
	flow.init(n + 1, m + 1);
	flow.add(n, 0, required, 0);
	while (m--) {
		int u, v;
		long long c, w;
		std::cin >> u >> v >> c >> w;
		flow.add(u, v, c, w);
	}
	if (flow.maxflow(n, n - 1).first != required) {
		std::cout << -1 << '\n';
		return 0;
	}
	long long cost = 0;
	for (auto edge : flow.edges()) cost += edge.flow * edge.cost;
	std::cout << cost << '\n';
}
