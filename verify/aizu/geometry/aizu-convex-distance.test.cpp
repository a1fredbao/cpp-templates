// competitive-verifier: PROBLEM https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=2827
// competitive-verifier: ERROR 1e-3

#include "../../../src/alfred/geometry/convex.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using F = long double;
	int n;
	while (std::cin >> n && n) {
		std::vector<Polygon<F>> ps(n + 2);
		std::vector<F> hs(n);
		for (int i = 0; i < n; ++i) {
			int m;
			std::cin >> m >> hs[i];
			ps[i].resize(m);
			for (auto &v : ps[i]) std::cin >> v;
			ps[i] = convex_hull(ps[i]);
		}
		F theta, phi;
		std::cin >> theta >> phi;
		F pi = std::acos(F(-1)), ang = theta * pi / 180;
		for (int i = 0; i < n; ++i) {
			if (hs[i] == 0 || phi == 90) continue;
			F len = hs[i] / std::tan(phi * pi / 180);
			Point<F> v(-len * std::cos(ang), -len * std::sin(ang));
			ps[i] = minkowski_sum(
			    ps[i], Polygon<F>{
			               {0, 0},
                           v
			}
			);
		}
		Point<F> s, t;
		std::cin >> s >> t;
		ps[n] = {s};
		ps[n + 1] = {t};
		std::vector<F> dis(n + 2, std::numeric_limits<F>::infinity());
		std::vector<bool> used(n + 2);
		dis[n] = 0;
		for (int k = 0; k < n + 2; ++k) {
			int v = -1;
			for (int i = 0; i < n + 2; ++i)
				if (!used[i] && (v == -1 || dis[i] < dis[v])) v = i;
			used[v] = true;
			for (int i = 0; i < n + 2; ++i)
				if (!used[i])
					dis[i] = std::min(
					    dis[i], dis[v] + min_dist_convex(ps[v], ps[i])
					);
		}
		std::cout << std::fixed << std::setprecision(10) << dis[n + 1] << '\n';
	}
}
