#include <stdio.h>

#include "simplex/simplex.h"

static const char *simplex_status_name[] = {
    "SIMPLEX_OPTIMAL",
    "SIMPLEX_UNBOUNDED",
    "SIMPLEX_ITERATION_LIMIT",
    "SIMPLEX_ERROR",
};

static void simplex_table_fill(simplex_table_t st, double (*t)[5]) {
    size_t rows, columns;
    size_t row, column;

    rows = simplex_table_rows(st);
    columns = simplex_table_columns(st);

    for (row = 0; row < rows; row++) {
       for (column = 0; column < columns; column++) {
              st[row][column] = t[row][column];
       }
    }
}

int main()
{
    simplex_table_t st;
    enum simplex_status status;

    double t[4][5] = {
       {-14.0, -10.0, -14.0, -11.0, 0.0},
       {4.0,   2.0,   2.0,   3.0,   35.0},
       {1.0,   1.0,   2.0,   3.0,   30.0},
       {3.0,   1.0,   2.0,   1.0,   40.0},
    };

    st = simplex_table_create(4, 5);
    simplex_table_fill(st, t);

    status = simplex_solve(st);
    printf("status: %s\nresult = %f\n", simplex_status_name[status], st[0][4]);

    simplex_table_destroy(st);

    return 0;
}
