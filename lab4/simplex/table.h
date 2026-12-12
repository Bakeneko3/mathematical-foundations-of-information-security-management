#ifndef SIMPLEX_TABLE_H
#define SIMPLEX_TABLE_H

#include <stddef.h>

#include "types.h"

simplex_table_t simplex_table_create(size_t rows, size_t columns);
simplex_table_t simplex_table_clone(simplex_table_t table);
void simplex_table_destroy(simplex_table_t table);

size_t simplex_table_rows(simplex_table_t table);
size_t simplex_table_columns(simplex_table_t table);
simplex_value_t *simplex_table_at(simplex_table_t table,
                                  size_t row, size_t column);

#endif /* SIMPLEX_TABLE_H */
