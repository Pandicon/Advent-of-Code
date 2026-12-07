#ifndef INPUT_H
#define INPUT_H 1

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "vector.h"

char *read_line(FILE *file);
Vec read_lines(FILE *file);
bool string_to_int32(char *str, int32_t *out);

#endif