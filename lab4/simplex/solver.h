#ifndef SIMPLEX_SOLVER_H
#define SIMPLEX_SOLVER_H

#include "types.h"

#ifndef SIMPLEX_MAX_ITERATIONS
#define SIMPLEX_MAX_ITERATIONS 10000
#endif

enum simplex_status {
    SIMPLEX_OPTIMAL,
    SIMPLEX_UNBOUNDED,
    SIMPLEX_ITERATION_LIMIT,
    SIMPLEX_ERROR,
};

enum simplex_status simplex_solve(simplex_table_t table);

#endif /* SIMPLEX_SOLVER_H */