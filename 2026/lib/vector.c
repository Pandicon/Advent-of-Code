#include "vector.h"

Vec vec_with_capacity(size_t element_size, size_t capacity)
{
    void *data = NULL;
    if (capacity > 0 && element_size > 0)
    {
        data = malloc(element_size * capacity);
        if (!data)
        {
            capacity = 0;
        }
    }

    return (Vec){
        .data = data,
        .len = 0,
        .capacity = capacity,
        .element_size = element_size,
    };
}

Vec vec_new(size_t element_size)
{
    return vec_with_capacity(element_size, 0);
}

void vec_push(Vec *v, const void *element)
{
    if (v->len == v->capacity)
    {
        size_t new_capacity = v->capacity == 0 ? 1 : v->capacity * 2;
        void *new_data = realloc(v->data, v->element_size * new_capacity);
        v->data = new_data;
        v->capacity = new_capacity;
    }
    void *destination = (char *)v->data + (v->len * v->element_size);
    memcpy(destination, element, v->element_size);
    v->len += 1;
}

void *vec_get(Vec *v, size_t index)
{
    return (char *)v->data + (index * v->element_size);
}

void vec_free(Vec *v)
{
    free(v->data);
}