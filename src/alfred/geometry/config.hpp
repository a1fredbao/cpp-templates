#pragma once

#include <cmath>
#include <type_traits>

namespace geometry_detail {
template <class T>
inline constexpr bool integer =
    std::is_integral_v<T> || std::is_same_v<T, __int128_t> ||
    std::is_same_v<T, __uint128_t>;
} // namespace geometry_detail

// Exact products for integers; all intermediate results must fit in i128.
template <class T>
using scalar_t = std::conditional_t<geometry_detail::integer<T>, __int128_t, T>;
// Constructions never truncate integer input or silently force __float128.
template <class T>
using calc_t = std::conditional_t<geometry_detail::integer<T>, long double, T>;

template <class T>
inline T eps = T(1e-9L);
template <>
inline long double eps<long double> = 1e-12L;

// Floating tolerance is eps * scale. Pass a scale with matching units.
// Never use sgn/cmp in a sorting comparator: tolerance is not transitive.
template <class T>
int sgn(T x, T scale = T(1)) {
	if constexpr (!geometry_detail::integer<T>) {
		T e = eps<T> * std::abs(scale);
		return (x > e) - (x < -e);
	} else {
		return (x > 0) - (x < 0);
	}
}

template <class T>
int cmp(T a, T b) {
	if constexpr (geometry_detail::integer<T>) return (a > b) - (a < b);
	else return sgn(a - b);
}

template <class T>
bool equal(T a, T b) {
	return cmp(a, b) == 0;
}
