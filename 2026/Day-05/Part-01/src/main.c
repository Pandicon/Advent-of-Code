#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hashset.h"
#include "input.h"
#include "vector.h"

typedef struct
{
    uint32_t x;
    uint32_t y;
} Pair;
typedef enum
{
    APPEND,
    MUL,
    DIV,
    REPLACE,
    OCT,
    DEL
} OperationType;
typedef struct
{
    OperationType operation_type;
    union
    {
        uint32_t v;
        Pair pair;
    } data;
} Operation;

uint32_t evaluate_operations(Vec *operations)
{
    uint32_t value = 0;
    for (size_t i = 0; i < operations->len; i += 1)
    {
        Operation *operation = (Operation *)vec_get(operations, i);
        switch (operation->operation_type)
        {
        case APPEND:
            value = value * 10 + operation->data.v;
            break;
        case MUL:
            value *= operation->data.v;
            break;
        case DIV:
            value /= operation->data.v;
            break;
        case REPLACE:
        {
            uint32_t new_value = 0;
            uint32_t multi = 1;
            while (value > 0)
            {
                uint32_t digit = value % 10;
                value /= 10;
                if (digit == operation->data.pair.x)
                {
                    digit = operation->data.pair.y;
                }
                new_value += digit * multi;
                multi *= 10;
            }
            if (new_value == 0 && operation->data.pair.x == 0)
            {
                new_value = operation->data.pair.y;
            }
            value = new_value;
            break;
        }
        case OCT:
        {
            uint32_t new_value = 0;
            uint32_t multi = 1;
            while (value > 0)
            {
                uint32_t digit = value % 8;
                value /= 8;
                new_value += digit * multi;
                multi *= 10;
            }
            value = new_value;
            break;
        }
        case DEL:
            value /= 10;
            break;
        }
    }
    return value;
}

Vec generate_tuples_up_to_size_n(const Vec *source_elements, uint32_t n)
{
    Vec all_tuples = vec_new(sizeof(Vec));

    Vec empty = vec_new(source_elements->element_size);
    vec_push(&all_tuples, &empty);

    size_t prev_start = 0;
    for (uint32_t len = 1; len <= n; len += 1)
    {
        size_t prev_end = all_tuples.len;
        for (size_t j = prev_start; j < prev_end; j += 1)
        {
            for (size_t i = 0; i < source_elements->len; i += 1)
            {
                void *element = vec_get(source_elements, i);
                Vec next = vec_clone((Vec *)vec_get(&all_tuples, j));
                vec_push(&next, element);
                vec_push(&all_tuples, &next);
            }
        }
        prev_start = prev_end;
    }

    return all_tuples;
}

size_t solve(char *line)
{
    Vec operations = vec_new(sizeof(Operation));
    int i = 0;
    while (line[i] != '\0')
    {
        while (line[i] != '[' && line[i] != '\0')
        {
            i += 1;
        }
        if (line[i] == '\0')
        {
            break;
        }
        i += 1;
        if (line[i] == 'o')
        {
            Operation operation = (Operation){.operation_type = OCT, .data = {.v = 0}};
            vec_push(&operations, &operation);
            while (line[i] != ']')
            {
                i += 1;
            }
            printf("OCT\n");
            continue;
        }
        if (line[i] == 'b')
        {
            Operation operation = (Operation){.operation_type = DEL, .data = {.v = 0}};
            vec_push(&operations, &operation);
            while (line[i] != ']')
            {
                i += 1;
            }
            printf("DEL\n");
            continue;
        }
        if (line[i] == '/')
        {
            i += 1;
            Vec num = vec_new(sizeof(char));
            while (line[i] != ']')
            {
                vec_push(&num, &line[i]);
                i += 1;
            }
            char nul = '\0';
            vec_push(&num, &nul);
            int32_t n_signed = 0;
            string_to_int32(num.data, &n_signed);
            uint32_t n = (uint32_t)n_signed;
            printf("DIV %u\n", n);
            Operation operation = (Operation){.operation_type = DIV, .data = {.v = n}};
            vec_push(&operations, &operation);
            continue;
        }
        if (line[i] == '*')
        {
            i += 1;
            Vec num = vec_new(sizeof(char));
            while (line[i] != ']')
            {
                vec_push(&num, &line[i]);
                i += 1;
            }
            char nul = '\0';
            vec_push(&num, &nul);
            int32_t n_signed = 0;
            string_to_int32(num.data, &n_signed);
            uint32_t n = (uint32_t)n_signed;
            printf("MUL %u\n", n);
            Operation operation = (Operation){.operation_type = MUL, .data = {.v = n}};
            vec_push(&operations, &operation);
            continue;
        }
        {
            Vec num = vec_new(sizeof(char));
            while (line[i] != ']' && line[i] != '-')
            {
                vec_push(&num, &line[i]);
                i += 1;
            }
            char nul = '\0';
            vec_push(&num, &nul);
            int32_t n_signed = 0;
            string_to_int32(num.data, &n_signed);
            uint32_t n = (uint32_t)n_signed;
            if (line[i] != '-')
            {
                printf("APPEND %u\n", n);
                Operation operation = (Operation){.operation_type = APPEND, .data = {.v = n}};
                vec_push(&operations, &operation);
                continue;
            }
            i += 2;
            Vec num2 = vec_new(sizeof(char));
            while (line[i] != ']')
            {
                vec_push(&num2, &line[i]);
                i += 1;
            }
            vec_push(&num2, &nul);
            int32_t n2_signed = 0;
            string_to_int32(num2.data, &n2_signed);
            uint32_t n2 = (uint32_t)n2_signed;
            printf("REPLACE %u->%u\n", n, n2);
            Operation operation = (Operation){.operation_type = REPLACE, .data = {.pair = (Pair){.x = n, .y = n2}}};
            vec_push(&operations, &operation);
        }
    }
    Vec all_tuples = generate_tuples_up_to_size_n(&operations, 3);

    HashSet hs = hs_new(sizeof(uint32_t), hs_hash_int32_t, hs_eq_int32_t);
    uint32_t result = 0;
    for (size_t i = 0; i < all_tuples.len; i += 1)
    {
        uint32_t res = evaluate_operations(vec_get(&all_tuples, i));
        if (!hs_contains(&hs, &res))
        {
            result += res;
            hs_insert(&hs, &res);
        }
    }
    return result;
}

int main(void)
{
    Vec lines = read_lines(stdin);

    size_t result = solve(*(char **)vec_get(&lines, 0));
    printf("%zu\n", result);

    for (size_t i = 0; i < lines.len; i += 1)
    {
        free(*(char **)vec_get(&lines, i));
    }
    vec_free(&lines);
    return 0;
}