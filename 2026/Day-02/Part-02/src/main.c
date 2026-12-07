#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "vector.h"

#define TOTAL_POSITIONS 6

int32_t convert_char_to_num(char c)
{
    switch (c)
    {
    case 'r':
        return 6;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        return -1;
    }
}

int32_t solve(char *instructions)
{
    size_t instruction_counts[TOTAL_POSITIONS] = {0, 0, 0, 0, 0, 0};
    size_t i = 0;
    while (instructions[i] != '\0')
    {
        char c = instructions[i];
        int32_t inst = convert_char_to_num(c);
        if (inst < 0)
        {
            printf("Unexpected character: %c", c);
            return -1;
        }
        instruction_counts[inst % 6] += 1;
        i += 1;
    }
    int32_t distance = 0;
    i = 6;
    size_t last_non_zero = 0;
    while (i > 0)
    {
        size_t count = instruction_counts[i % 6];
        if (count != 0)
        {
            last_non_zero = i;
        }
        distance += count * TOTAL_POSITIONS;
        distance -= 1;
        i -= 1;
    }
    distance += last_non_zero;
    return distance;
}

int main(void)
{
    Vec lines = read_lines(stdin);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        char *line = *(char **)vec_get(&lines, i);
        int32_t result = solve(line);
        printf("%d\n", result);
    }

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&lines);
    return 0;
}