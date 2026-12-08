#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "vector.h"

int32_t solve(Vec *lines)
{
    int32_t squares = 0;

    for (size_t row_i = 0; row_i < lines->len; row_i += 1)
    {
        const char *row = *(char **)vec_get(lines, row_i);
        for (size_t column_i = 0; row[column_i] != '\0'; column_i += 1)
        {
            const char c = row[column_i];
            if (c != '#')
            {
                continue;
            }
            for (size_t column_j = column_i + 1; row[column_j] != '\0'; column_j += 1)
            {
                const char c2 = row[column_j];
                if (c2 != '#')
                {
                    continue;
                }
                const size_t delta = column_j - column_i;
                const size_t row_j = row_i + delta;
                if (row_j >= lines->len)
                {
                    break;
                }
                const char *other_row = *(char **)vec_get(lines, row_j);
                const char c3 = other_row[column_i];
                const char c4 = other_row[column_j];
                if (c3 == '#' && c4 == '#')
                {
                    squares += 1;
                }
            }
        }
    }
    return squares;
}

int main(void)
{
    Vec lines = read_lines(stdin);

    int32_t result = solve(&lines);
    printf("%d\n", result);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&lines);
    return 0;
}