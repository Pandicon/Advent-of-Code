#ifndef VECTOR_H
#define VECTOR_H 1

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    void *data;
    size_t len;
    size_t capacity;
    size_t element_size;
} Vec;

Vec vec_with_capacity(size_t element_size, size_t capacity);
Vec vec_new(size_t element_size);
void vec_push(Vec *v, const void *element);
void *vec_get(Vec *v, size_t index);
void vec_free(Vec *v);

#endif