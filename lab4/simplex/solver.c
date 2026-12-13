#include "solver.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#include "../log.h"

#include "epsilon.h"
#include "table.h"
#include "types.h"

struct simplex_pivot {
    size_t row;
    size_t column;
};

static simplex_value_t simplex_table_get(simplex_table_t table,
                                         size_t row, size_t column)
{
    return *simplex_table_at(table, row, column);
}

static void simplex_table_set(simplex_table_t table,
                              size_t row, size_t column,
                              simplex_value_t value)
{
    *simplex_table_at(table, row, column) = value;
}

static bool simplex_table_is_feasible(simplex_table_t table)
{
    size_t rows, columns;
    size_t j, i;
    simplex_value_t b, a;
    
    rows = simplex_table_rows(table);
    columns = simplex_table_columns(table);

    for (j = 1; j < rows; j++) {
        b = simplex_table_get(table, j, columns-1);

        if (!simplex_is_negative(b)) {
            continue;
        }

        for (i = 0; i < columns - 1; i++) {
            a = simplex_table_get(table, j, i);

            if (simplex_is_negative(a)) {
                break;
            }
        }

        if (i == columns - 1) {
            return false;
        }
    }

    return true;
}

static bool simplex_table_is_bounded(simplex_table_t table)
{
    size_t columns, rows;
    size_t i, j;
    simplex_value_t a;

    columns = simplex_table_columns(table);
    rows = simplex_table_rows(table);

    for (i = 0; i < columns - 1; i++) {
        a = simplex_table_get(table, 0, i);

        if (!simplex_is_negative(a)) {
            continue;
        }

        for (j = 1; j < rows; j++) {
            a = simplex_table_get(table, j, i);

            if (simplex_is_positive(a)) {
                break;
            }
        }

        if (j == rows) {
            return false;
        }
    }

    return true;
}

static bool simplex_solution_is_feasible(simplex_table_t table)
{
    size_t rows, columns;
    size_t j;
    simplex_value_t b;

    rows = simplex_table_rows(table);
    columns = simplex_table_columns(table);

    for (j = 1; j < rows; j++) {
        b = simplex_table_get(table, j, columns - 1);

        if (simplex_is_negative(b)) {
            return false;
        }
    }

    return true;
}

static bool simplex_solution_is_optimal(simplex_table_t table)
{
    size_t columns;
    size_t i;
    simplex_value_t a;

    columns = simplex_table_columns(table);

    for (i = 0; i < columns - 1; i++) {
        a = simplex_table_get(table, 0, i);

        if (simplex_is_negative(a)) {
            return false;
        }
    }

    return true;
}

static struct simplex_pivot simplex_find_pivot_step3(simplex_table_t table)
{
    struct simplex_pivot pivot;
    size_t k, l;

    size_t rows, columns;
    simplex_value_t min;
    size_t pool;
    size_t j, i;
    simplex_value_t b, a;
    
    rows = simplex_table_rows(table);
    columns = simplex_table_columns(table);

    for (j = 1; j < rows; j++) {
        b = simplex_table_get(table, j, columns - 1);

        if (j == 1 || simplex_less(b, min)) {
            min = b;
            pool = 1;

            k = j;
        } else if (simplex_equal(b, min)) {
            pool++;

            if (rand() % pool == 0) {
                k = j;
            }
        }
    }

    for (i = 0; i < columns - 1; i++) {
        a = simplex_table_get(table, k, i);

        if (i == 0 || simplex_less(a, min)) {
            min = a;
            pool = 1;

            l = i;
        } else if (simplex_equal(a, min)) {
            pool++;

            if (rand() % pool == 0) {
                l = i;
            }
        }
    }

    pivot.row = k;
    pivot.column = l;

    return pivot;
}

static struct simplex_pivot simplex_find_pivot_step8(simplex_table_t table)
{
    struct simplex_pivot pivot;
    size_t l, k;

    size_t columns, rows;
    simplex_value_t min;
    size_t pool;
    size_t i, j;
    simplex_value_t a, b;
    simplex_value_t ratio;

    columns = simplex_table_columns(table);
    rows = simplex_table_rows(table);

    for (i = 0; i < columns - 1; i++) {
        a = simplex_table_get(table, 0, i);

        if (i == 0 || simplex_less(a, min)) {
            min = a;
            pool = 1;

            l = i;
        } else if (simplex_equal(a, min)) {
            pool++;

            if (rand() % pool == 0) {
                l = i;
            }
        }
    }

    pool = 0;

    for (j = 1; j < rows; j++) {
        a = simplex_table_get(table, j, l);

        if (simplex_is_zero(a)) {
            continue;
        }

        b = simplex_table_get(table, j, columns - 1);
        ratio = b / a;

        if (!simplex_is_positive(ratio)) {
            continue;
        }

        if (pool == 0 || simplex_less(ratio, min)) {
            min = ratio;
            pool = 1;

            k = j;
        } else if (simplex_equal(ratio, min)) {
            pool++;

            if (rand() % pool == 0) {
                k = j;
            }
        }

        /* может ли подобного элемента не найтись? */
    }

    pivot.column = l;
    pivot.row = k;

    return pivot;
}

static void simplex_apply_pivot_step9(simplex_table_t table, struct simplex_pivot pivot)
{
    size_t rows, columns;
    size_t j, i, k, l;
    simplex_value_t aji, aki, ajl, akl;

    rows = simplex_table_rows(table);
    columns = simplex_table_columns(table);

    k = pivot.row;
    l = pivot.column;

    akl = simplex_table_get(table, k, l);

    for (j = 0; j < rows; j++) {
        if (j == k) {
            continue;
        }
        
        for (i = 0; i < columns; i++) {
            if (i == l) {
                continue;
            }

            aji = simplex_table_get(table, j, i);
            aki = simplex_table_get(table, k, i);
            ajl = simplex_table_get(table, j, l);
            simplex_table_set(table, j, i, aji - (aki * ajl) / akl);
        }
    }

    for (j = 0; j < rows; j++) {
        if (j == k) {
            continue;
        }

        ajl = simplex_table_get(table, j, l);
        simplex_table_set(table, j, l, -(ajl / akl));
        /* по методичке -(1 / akl) */
    }

    for (i = 0; i < columns; i++) {
        if (i == l) {
            continue;
        }

        aki = simplex_table_get(table, k, i);
        simplex_table_set(table, k, i, aki / akl);
    }

    simplex_table_set(table, k, l, 1.0 / akl);
}

enum simplex_status simplex_solve(simplex_table_t table)
{
    size_t iteration;
    struct simplex_pivot pivot;

    if (!table) {
        log_err("null pointer\n");
        return SIMPLEX_ERROR;
    }

    iteration = 0;    
iter:
    if (iteration >= SIMPLEX_MAX_ITERATIONS) {
        return SIMPLEX_ITERATION_LIMIT;
    }

    iteration++;

/* step3: */
    if (!simplex_table_is_feasible(table)) {
        pivot = simplex_find_pivot_step3(table);
        goto step9;
    }

/* step4: */
    if (!simplex_table_is_bounded(table)) {
        return SIMPLEX_UNBOUNDED;
    }

/* step5: */
    if (!simplex_solution_is_feasible(table)) {
        goto step8;
    }

/* step6: */
    if (simplex_solution_is_optimal(table)) {
        return SIMPLEX_OPTIMAL;
    }

step8:
    pivot = simplex_find_pivot_step8(table);

step9:
    simplex_apply_pivot_step9(table, pivot);
    goto iter;
}
