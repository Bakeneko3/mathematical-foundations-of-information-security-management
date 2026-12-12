#define log_fmt(fmt) "%s: " fmt, __func__

#include "table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../log.h"
#include "../overflow.h"

#include "types.h"

struct simplex_table_header {
    size_t rows;
    size_t columns;
};

static struct simplex_table_header *to_header(simplex_table_t table)
{
    return (struct simplex_table_header *)((char *)table -
                                           sizeof(struct simplex_table_header));
}

static simplex_table_t to_table(struct simplex_table_header *header)
{
    return (simplex_table_t)((char *)header +
                             sizeof(struct simplex_table_header));
}

simplex_table_t simplex_table_create(size_t rows, size_t columns)
{
    struct simplex_table_header *header;
    simplex_table_t data;
    simplex_row_t base;
    size_t size, row;
    
    if (rows < 2 || columns < 2) {
        log_err("invalid argument\n");
        return NULL;
    }

    size = sizeof(struct simplex_table_header);
    size = sat_add(size, sat_mul(rows, sizeof(simplex_row_t)));
    size = sat_add(size, sat_mul(sat_mul(rows, columns),
                                 sizeof(simplex_value_t)));

    if (size == SIZE_MAX) {
        log_err("overflow\n");
        return NULL;
    }

    header = calloc(1, size);
    if (!header) {
        log_err("failed to allocate memory\n");
        return NULL;
    }

    header->rows = rows;
    header->columns = columns;

    data = to_table(header);
    base = (simplex_row_t)(data + rows);

    for (row = 0; row < rows; row++) {
        data[row] = base + row * columns;
    }

    return data;
}

static simplex_table_t simplex_table_copy(simplex_table_t destination,
                                          simplex_table_t source)
{
    struct simplex_table_header *dst_header, *src_header;
    simplex_row_t new_base, old_base;

    if (!destination || !source) {
        log_err("null pointer\n");
        return NULL;
    }

    dst_header = to_header(destination);
    src_header = to_header(source);

    if (dst_header->rows != src_header->rows ||
        dst_header->columns != src_header->columns) {
        log_err("invalid argument\n");
        return NULL;
    }

    new_base = (simplex_row_t)(destination + dst_header->rows);
    old_base = (simplex_row_t)(source + src_header->rows);
    memcpy(new_base, old_base, src_header->rows *
           src_header->columns * sizeof(simplex_value_t));
    
    return destination;
}

simplex_table_t simplex_table_clone(simplex_table_t table)
{
    struct simplex_table_header *header;
    simplex_table_t new_table;

    if (!table) {
        log_err("null pointer\n");
        return NULL;
    }

    header = to_header(table);

    new_table = simplex_table_create(header->rows, header->columns);
    if (!new_table) {
        return NULL;
    }

    return simplex_table_copy(new_table, table);
}

void simplex_table_destroy(simplex_table_t table)
{
    struct simplex_table_header *header;

    if (!table) {
        return;
    }

    header = to_header(table);
    free(header);
}

size_t simplex_table_rows(simplex_table_t table)
{
    struct simplex_table_header *header;
    
    if (!table) {
        log_err("null pointer\n");
        return 0;
    }

    header = to_header(table);

    return header->rows;
}

size_t simplex_table_columns(simplex_table_t table)
{
    struct simplex_table_header *header;
    
    if (!table) {
        log_err("null pointer\n");
        return 0;
    }

    header = to_header(table);

    return header->columns;
}

simplex_value_t *simplex_table_at(simplex_table_t table,
                                  size_t row, size_t column)
{
    struct simplex_table_header *header;

    if (!table) {
        log_err("null pointer\n");
        return NULL;
    }

    header = to_header(table);

    if (row >= header->rows || column >= header->columns) {
        log_err("invalid argument\n");
        return NULL;
    }

    return &table[row][column];
}
