#ifndef OVERFLOW_H
#define OVERFLOW_H

#include <stddef.h>
#include <stdint.h>

#define overflow_add(a, b, d) \
    __builtin_add_overflow(a, b, d)

#define overflow_mul(a, b, d) \
    __builtin_mul_overflow(a, b, d)

static inline size_t sat_add(size_t addend1, size_t addend2)
{
    size_t bytes;

    if (overflow_add(addend1, addend2, &bytes)) {
        return SIZE_MAX;
    }

    return bytes;
}

static inline size_t sat_mul(size_t factor1, size_t factor2)
{
    size_t bytes;

    if (overflow_mul(factor1, factor2, &bytes)) {
        return SIZE_MAX;
    }

    return bytes;
}

#endif /* OVERFLOW_H */
