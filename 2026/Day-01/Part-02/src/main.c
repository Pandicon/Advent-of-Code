#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "vector.h"

typedef struct
{
    int32_t num;
    size_t count;
} NumCount;

int cmp_int32t(const void *a, const void *b)
{
    int32_t x = *(int32_t *)a;
    int32_t y = *(int32_t *)b;
    return (x > y) - (x < y);
}

int32_t solve(Vec *nums)
{
    NumCount top[3];
    top[0] = top[1] = top[2] = (NumCount){.num = 0, .count = INT32_MAX};
    if (nums->len < 3)
    {
        return 0;
    }
    qsort(nums->data, nums->len, nums->element_size, cmp_int32t);
    size_t i = 0;
    int32_t *arr = nums->data;
    while (i < nums->len)
    {
        size_t j = i;
        while (j < nums->len && arr[i] == arr[j])
        {
            j += 1;
        }
        NumCount current = {.num = arr[i], .count = j - i};
        if (current.count < top[0].count)
        {
            top[2] = top[1];
            top[1] = top[0];
            top[0] = current;
        }
        else if (current.count < top[1].count)
        {
            top[2] = top[1];
            top[1] = current;
        }
        else if (current.count < top[2].count)
        {
            top[2] = current;
        }
        i = j;
    }
    return top[0].num * top[1].num * top[2].num;
}

int main(void)
{
    Vec lines = read_lines(stdin);

    Vec nums = vec_new(sizeof(int32_t));
    for (size_t i = 0; i < lines.len; i += 1)
    {
        char *line = *(char **)vec_get(&lines, i);
        int32_t val = 0;
        if (!string_to_int32(line, &val))
        {
            printf("Failed to parse input line %zu: %s", i, line);
            return 1;
        }
        vec_push(&nums, &val);
    }

    int32_t result = solve(&nums);
    printf("%d", result);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&nums);
    vec_free(&lines);
    return 0;
}