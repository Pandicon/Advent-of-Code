#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "vector.h"

static const int32_t TOTAL_POSITIONS = 6;

int32_t convert_char_to_num(char c)
{
    switch (c)
    {
    case 'r':
        return 0;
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
    int32_t current_position = convert_char_to_num('r');
    int32_t distance = 0;
    size_t i = 0;
    while (instructions[i] != '\0')
    {
        char c = instructions[i];
        int32_t next_position = convert_char_to_num(c);
        if (next_position < 0)
        {
            printf("Unexpected character: %c", c);
            return -1;
        }
        int32_t delta = next_position - current_position;
        if (delta <= 0)
        {
            delta += TOTAL_POSITIONS;
        }
        distance += delta;
        current_position = next_position;
        i += 1;
    }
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