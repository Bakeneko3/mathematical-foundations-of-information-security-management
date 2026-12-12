#include <stdio.h>
#include <stdint.h>

#include "simplex/table.h"

int main()
{
    simplex_table_t t1, t2;

    t1 = simplex_table_create(SIZE_MAX, 5);
    t2 = simplex_table_clone(t1);

    printf("t1 (%p): %zu/%zu\n",
           t1, simplex_table_rows(t1), simplex_table_columns(t1));
    printf("t2 (%p): %zu/%zu\n",
           t2, simplex_table_rows(t2), simplex_table_columns(t2));

    simplex_table_destroy(t1);
    simplex_table_destroy(t2);

    return 0;
}
