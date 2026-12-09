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

    Vec one_line = vec_new(sizeof(char));
    for (size_t i = 0; i < lines.len; i += 1)
    {
        char *line = *(char **)vec_get(&lines, i);
        for (size_t j = 0; j < strlen(line); j += 1)
        {
            vec_push(&one_line, &line[j]);
        }
    }
    char nul = '\0';
    vec_push(&one_line, &nul);
    size_t result = solve((char *)one_line.data);
    printf("%zu\n", result);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&lines);
    return 0;
}