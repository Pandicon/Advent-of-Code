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
        for (size_t col_i = 0; row[col_i] != '\0'; col_i += 1)
        {
            const char c = row[col_i];
            if (c != '#')
            {
                continue;
            }
            for (size_t row_j = row_i; row_j < lines->len; row_j += 1)
            {
                const char *row2 = *(char **)vec_get(lines, row_j);
                for (size_t col_j = col_i + 1; row2[col_j] != '\0'; col_j += 1)
                {
                    if (row_i == row_j && col_i == col_j)
                    {
                        continue;
                    }
                    const char c2 = row2[col_j];
                    if (c2 != '#')
                    {
                        continue;
                    }
                    const size_t delta_x = col_j - col_i;
                    const size_t delta_y = row_j - row_i;
                    /*
                    Positions:
                    (col_i, row_i)
                    (col_i + delta_x, row_i + delta_y) = (col_j, row_j)
                    (col_i + delta_x - delta_y, row_i + delta_y + delta_x)
                    (col_i - delta_y, row_i + delta_x)

                    (col_i, row_i)
                    (col_j, row_j)
                    (col_j - delta_y, row_j + delta_x)
                    (col_i - delta_y, row_i + delta_x)

                    row_j >= row_i
                    col_j >= col_i

                    Need col_j - delta_y >= 0 && col_i - delta_y >= 0 -> col_j >= col_i >= delta_y
                    */
                    if (col_i < delta_y)
                    {
                        continue;
                    }
                    if (row_j + delta_x >= lines->len)
                    {
                        continue;
                    }
                    const char c3 = (*(char **)vec_get(lines, row_j + delta_x))[col_j - delta_y];
                    const char c4 = (*(char **)vec_get(lines, row_i + delta_x))[col_i - delta_y];
                    if (c3 == '#' && c4 == '#')
                    {
                        squares += 1;
                    }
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