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

Vec vec_clone(const Vec *other)
{
    Vec clone = vec_with_capacity(other->element_size, other->len);
    for (size_t i = 0; i < other->len; i += 1)
    {
        vec_push(&clone, vec_get(other, i));
    }
    return clone;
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

bool vec_remove(Vec *v, size_t index, void *out)
{
    if (index >= v->len)
    {
        return false;
    }
    char *base = (char *)v->data;
    char *target = base + (index * v->element_size);
    if (out != NULL)
    {
        memcpy(out, target, v->element_size);
    }
    size_t elements_after_removed = v->len - index - 1;
    if (elements_after_removed > 0)
    {
        memmove(target, target + v->element_size, elements_after_removed * v->element_size);
    }
    v->len -= 1;
    return true;
}

void *vec_get(const Vec *v, size_t index)
{
    if (index >= v->len)
    {
        return NULL;
    }
    return (char *)v->data + (index * v->element_size);
}

void vec_free(Vec *v)
{
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->capacity = 0;
    v->element_size = 0;
}