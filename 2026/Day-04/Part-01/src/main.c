#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"
#include "vector.h"

size_t solve(char *line)
{
    size_t len = strlen(line);
    for (size_t instructions = 1; instructions <= len; instructions += 1)
    {
        for (size_t start_i = 0; start_i < instructions; start_i += 1)
        {
            char characters_here = '?';
            for (size_t i = start_i; i < len; i += instructions)
            {
                if (line[i] == '?')
                {
                    continue;
                }
                if (characters_here == '?')
                {
                    characters_here = line[i];
                    continue;
                }
                if (characters_here != line[i])
                {
                    goto next_instructions_number;
                }
            }
        }
        return instructions;
    next_instructions_number:;
    }
    return len;
}

int main(void)
{
    Vec lines = read_lines(stdin);

    size_t result = 0;
    for (size_t i = 0; i < lines.len; i += 1)
    {
        char *line = *(char **)vec_get(&lines, i);
        size_t line_result = solve(line);
        result += line_result;
    }
    printf("%zu\n", result);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&lines);
    return 0;
}