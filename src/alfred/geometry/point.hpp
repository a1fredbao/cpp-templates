#pragma once

#include "config.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

// Point and vector share one type. Arithmetic itself follows T; only
// dot/cross/square/dist2 widen integers. Coordinates must be finite.
template <class T>
struct Point {
	T x{}, y{};
	Point() = default;
	Point(T x, T y) : x(x), y(y) {}
	template <class U>
	Point(const Point<U> &p) : x(T(p.x)), y(T(p.y)) {}

	Point &operator+=(const Point &p) {
		x += p.x;
		y += p.y;
		return *this;
	}
	Point &operator-=(const Point &p) {
		x -= p.x;
		y -= p.y;
		return *this;
	}
	Point &operator*=(T k) {
		x *= k;
		y *= k;
		return *this;
	}
	Point &operator/=(T k) {
		x /= k;
		y /= k;
		return *this;
	}
	friend Point operator+(Point a, const Point &b) { return a += b; }
	friend Point operator-(Point a, const Point &b) { return a -= b; }
	friend Point operator-(Point a) { return {-a.x, -a.y}; }
	friend Point operator*(Point a, T k) { return a *= k; }
	friend Point operator*(T k, Point a) { return a *= k; }
	friend Point operator/(Point a, T k) { return a /= k; }
	// Exact equality and lexicographic order, including floating coordinates.
	friend bool operator==(const Point &a, const Point &b) {
		return a.x == b.x && a.y == b.y;
	}
	friend bool operator!=(const Point &a, const Point &b) { return !(a == b); }
	friend bool operator<(const Point &a, const Point &b) {
		return a.x < b.x || (a.x == b.x && a.y < b.y);
	}
	friend std::istream &operator>>(std::istream &is, Point &p) {
		return is >> p.x >> p.y;
	}
	friend std::ostream &operator<<(std::ostream &os, const Point &p) {
		return os << p.x << ' ' << p.y;
	}
};

template <class T>
using Vec = Point<T>;

template <class T>
scalar_t<T> dot(const Point<T> &a, const Point<T> &b) {
	using R = scalar_t<T>;
	return R(a.x) * R(b.x) + R(a.y) * R(b.y);
}

template <class T>
scalar_t<T> cross(const Point<T> &a, const Point<T> &b) {
	using R = scalar_t<T>;
	return R(a.x) * R(b.y) - R(a.y) * R(b.x);
}

// Widen BEFORE subtracting, so int input near +/-1e9 is safe too.
template <class T>
scalar_t<T> cross(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
	using R = scalar_t<T>;
	return cross(Point<R>(b) - Point<R>(a), Point<R>(c) - Point<R>(a));
}

template <class T>
scalar_t<T> square(const Point<T> &p) {
	return dot(p, p);
}

template <class T>
scalar_t<T> dist2(const Point<T> &a, const Point<T> &b) {
	using R = scalar_t<T>;
	return square(Point<R>(a) - Point<R>(b));
}

template <class T>
calc_t<T> length(const Point<T> &p) {
	using U = calc_t<T>;
	return std::hypot(U(p.x), U(p.y));
}

template <class T>
calc_t<T> dist(const Point<T> &a, const Point<T> &b) {
	using R = scalar_t<T>;
	return length(Point<R>(a) - Point<R>(b));
}

template <class T>
bool same_point(const Point<T> &a, const Point<T> &b) {
	if constexpr (geometry_detail::integer<T>) return a == b;
	else return dist(a, b) <= eps<T>;
}

// Zero has no direction; a zero input violates the precondition.
template <class T>
Point<calc_t<T>> normalize(const Point<T> &p) {
	auto d = length(p);
	assert(d > 0);
	return Point<calc_t<T>>(p) / d;
}

template <class T>
Point<T> rotate_90(const Point<T> &p) {
	return {-p.y, p.x};
}

template <class T>
Point<calc_t<T>> rotate(const Point<T> &p, long double rad) {
	using U = calc_t<T>;
	U c = std::cos(U(rad)), s = std::sin(U(rad));
	return {U(p.x) * c - U(p.y) * s, U(p.x) * s + U(p.y) * c};
}

// atan2 order (-pi, pi], with the zero vector grouped with the +x axis.
// Raw comparisons are essential to preserve a strict weak order.
template <class T>
int quad(const Point<T> &p) {
	if (p.y < 0) return -1;
	return p.y == 0 && p.x >= 0 ? 0 : 1;
}

template <class T>
bool polar_cmp(const Point<T> &a, const Point<T> &b) {
	int x = quad(a), y = quad(b);
	return x != y ? x < y : cross(a, b) > 0;
}
