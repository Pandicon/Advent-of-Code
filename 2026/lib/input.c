#include <ctype.h>
#include <errno.h>

#include "input.h"
#include "vector.h"

char *read_line(FILE *file)
{
    Vec line = vec_new(sizeof(char));

    int ch;
    while ((ch = fgetc(file)) != EOF)
    {
        char c = (char)ch;
        if (c == '\n')
        {
            break;
        }
        if (c == '\r')
        {
            continue;
        }
        vec_push(&line, &c);
    }
    if (line.len == 0)
    {
        vec_free(&line);
        return NULL;
    }
    char nul = '\0';
    vec_push(&line, &nul);
    return line.data;
}

Vec read_lines(FILE *file)
{
    Vec lines = vec_new(sizeof(char *));
    char *line;
    while ((line = read_line(file)) != NULL)
    {
        vec_push(&lines, &line);
    }
    return lines;
}

bool string_to_int32(char *str, int32_t *out)
{
    if (str == NULL || *str == '\0' || out == NULL)
    {
        return false;
    }

    char *end_ptr;
    errno = 0;
    long val = strtol(str, &end_ptr, 10);

    while (isspace((unsigned char)*end_ptr))
    {
        end_ptr += 1;
    }

    if (end_ptr == str || *end_ptr != '\0' || errno == ERANGE || val < INT32_MIN || val > INT32_MAX)
    {
        return false;
    }

    *out = (int32_t)val;
    return true;
}