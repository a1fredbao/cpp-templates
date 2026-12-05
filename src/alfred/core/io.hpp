#pragma once

#include "types.hpp"
#include <iostream>
#include <vector>

inline void optimizeIO(void) {
	std::ios::sync_with_stdio(false);
	std::cin.tie(NULL), std::cout.tie(NULL);
}

template <class T>
inline void write_vec(std::vector<T> vec, bool in_line = false) {
	std::cout << vec.size() << "\n "[in_line];
	for (T &x : vec) {
		std::cout << x << ' ';
	}
	std::cout << '\n';
}

std::istream &operator>>(std::istream &in, i128 &x) {
	std::string s;
	in >> s, x = 0;
	for (int i = (s[0] == '-'); i < s.size(); i++) {
		x = x * 10 + (s[i] - '0');
	}
	if (!s.empty() && s[0] == '-') x = -x;
	return in;
}

std::istream &operator>>(std::istream &in, u128 &x) {
	std::string s;
	in >> s, x = 0;
	for (auto &c : s) {
		x = x * 10 + (c - '0');
	}
	return in;
}

std::ostream &operator<<(std::ostream &out, i128 x) {
	if (x < 0) {
		out << '-', x = -x;
	}
	uint8_t i = 0;
	static char c[64];
	do {
		c[i++] = (x % 10) ^ 48;
		x /= 10;
	} while (x > 0);
	for (; i > 0; out << c[--i]);
	return out;
}

std::ostream &operator<<(std::ostream &out, u128 x) {
	uint8_t i = 0;
	static char c[64];
	do {
		c[i++] = (x % 10) ^ 48;
		x /= 10;
	} while (x > 0);
	for (; i > 0; out << c[--i]);
	return out;
}
