#ifndef SIMPLEX_EPSILON_H
#define SIMPLEX_EPSILON_H

#include <stdbool.h>

#include "types.h"

#ifndef SIMPLEX_EPSILON
#define SIMPLEX_EPSILON 1e-9
#endif

static inline bool simplex_is_zero(simplex_value_t x)
{
	return x > -SIMPLEX_EPSILON && x < SIMPLEX_EPSILON;
}

static inline bool simplex_is_positive(simplex_value_t x)
{
	return x > SIMPLEX_EPSILON;
}

static inline bool simplex_is_negative(simplex_value_t x)
{
	return x < -SIMPLEX_EPSILON;
}

static inline bool simplex_equal(simplex_value_t a, simplex_value_t b)
{
	if (a == b)
		return true;
	return simplex_is_zero(a - b);
}

static inline bool simplex_less(simplex_value_t a, simplex_value_t b)
{
	return (a - b) < -SIMPLEX_EPSILON;
}

static inline bool simplex_greater(simplex_value_t a, simplex_value_t b)
{
	return (a - b) > SIMPLEX_EPSILON;
}

static inline bool simplex_less_equal(simplex_value_t a, simplex_value_t b)
{
	return !simplex_greater(a, b);
}

static inline bool simplex_greater_equal(simplex_value_t a, simplex_value_t b)
{
	return !simplex_less(a, b);
}

#endif /* SIMPLEX_EPSILON_H */