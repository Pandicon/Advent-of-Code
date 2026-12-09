#ifndef HASHSET_H
#define HASHSET_H

#define HASHSET_DEFAULT_SIZE 16
#define HASHSET_MAXIMUM_LOAD_FACTOR 1.0
#define HASHSET_DOWNSCALE_LOAD_FACTOR 0.25
#define HASHSET_UPSCALE_FACTOR 2.0
#define HASHSET_DOWNSCALE_FACTOR 0.5

#include <stdbool.h>
#include <stdint.h>

#include "vector.h"

typedef uint64_t (*HashFn)(const void *element);
typedef bool (*EqualsFn)(const void *a, const void *b);

typedef struct
{
    size_t element_size;
    size_t element_count;
    Vec buckets;
    HashFn hash;
    EqualsFn equals;
} HashSet;

HashSet hs_new(size_t element_size, HashFn hash, EqualsFn equals);
/*
Returns `true` if the element was successfully newly inserted.
Returns `false` if the element was already present, or its insertion failed.
*/
bool hs_insert(HashSet *hs, const void *element);
bool hs_contains(const HashSet *hs, const void *element);

/*
Returns `true` if the element was present and was removed successfully.
Returns `false` otherwise
*/
bool hs_remove(HashSet *hs, const void *element);
void hs_free(HashSet *hs);

uint64_t hs_hash_int32_t(const void *a);
bool hs_eq_int32_t(const void *a, const void *b);

#endif