#include "hashset.h"
#include "linked_list.h"

HashSet hs_new(size_t element_size, HashFn hash, EqualsFn equals)
{
    Vec buckets = vec_with_capacity(sizeof(LinkedList), HASHSET_DEFAULT_SIZE);
    for (size_t i = 0; i < HASHSET_DEFAULT_SIZE; i += 1)
    {
        LinkedList ll = ll_new(element_size);
        vec_push(&buckets, &ll);
    }
    return (HashSet){
        .element_size = element_size,
        .equals = equals,
        .hash = hash,
        .buckets = buckets,
        .element_count = 0};
}
void free_buckets(Vec *buckets)
{
    for (size_t i = 0; i < buckets->len; i += 1)
    {
        LinkedList *ll = (LinkedList *)vec_get(buckets, i);
        ll_free(ll);
    }
    vec_free(buckets);
}
bool hs_resize(HashSet *hs, size_t new_size)
{
    if (new_size < HASHSET_DEFAULT_SIZE)
    {
        return false;
    }
    Vec elements = vec_with_capacity(hs->element_size, hs->element_count);
    for (size_t i = 0; i < hs->buckets.len; i += 1)
    {
        LinkedList *ll = (LinkedList *)vec_get(&hs->buckets, i);
        LinkedListNode *node = ll->head;
        while (node != NULL)
        {
            vec_push(&elements, node->data);
            node = node->next;
        }
    }
    Vec new_buckets = vec_with_capacity(sizeof(LinkedList), new_size);
    for (size_t i = 0; i < new_size; i += 1)
    {
        LinkedList ll = ll_new(hs->element_size);
        vec_push(&new_buckets, &ll);
    }
    for (size_t i = 0; i < elements.len; i += 1)
    {
        void *element = vec_get(&elements, i);
        uint64_t h = hs->hash(element);
        size_t index = (size_t)(h % new_buckets.len);
        LinkedList *ll = (LinkedList *)vec_get(&new_buckets, index);
        if (!ll_push_back(ll, element))
        {
            vec_free(&elements);
            free_buckets(&new_buckets);
            return false;
        }
    }

    free_buckets(&hs->buckets);
    hs->buckets = new_buckets;
    vec_free(&elements);
    return true;
}
bool hs_insert(HashSet *hs, const void *element)
{
    uint64_t h = hs->hash(element);
    size_t i = (size_t)(h % hs->buckets.len);
    LinkedList *ll = (LinkedList *)vec_get(&hs->buckets, i);
    LinkedListNode *node = ll->head;
    while (node != NULL)
    {
        if (hs->equals(node->data, element))
        {
            return false;
        }
        node = node->next;
    }
    if (!ll_push_back(ll, element))
    {
        return false;
    }
    hs->element_count += 1;
    if ((double)hs->element_count > HASHSET_MAXIMUM_LOAD_FACTOR * (double)hs->buckets.len)
    {
        bool resize_result = hs_resize(hs, (size_t)(HASHSET_UPSCALE_FACTOR * (double)hs->buckets.len));
        if (!resize_result)
        {
            return false;
        }
    }
    return true;
}
bool hs_contains(const HashSet *hs, const void *element)
{
    uint64_t h = hs->hash(element);
    size_t i = (size_t)(h % hs->buckets.len);
    LinkedList *ll = (LinkedList *)vec_get(&hs->buckets, i);
    LinkedListNode *node = ll->head;
    while (node != NULL)
    {
        if (hs->equals(node->data, element))
        {
            return true;
        }
        node = node->next;
    }
    return false;
}
bool hs_remove(HashSet *hs, const void *element)
{
    uint64_t h = hs->hash(element);
    size_t i = (size_t)(h % hs->buckets.len);
    LinkedList *ll = (LinkedList *)vec_get(&hs->buckets, i);
    LinkedListNode *node = ll->head;
    size_t j = 0;
    while (node != NULL)
    {
        if (hs->equals(node->data, element))
        {
            break;
        }
        node = node->next;
        j += 1;
    }
    if (!ll_remove_from_index(ll, j, NULL))
    {
        return false;
    }
    hs->element_count -= 1;
    if ((double)hs->element_count < HASHSET_DOWNSCALE_LOAD_FACTOR * (double)hs->buckets.len)
    {
        size_t new_size = (size_t)(HASHSET_DOWNSCALE_FACTOR * (double)hs->buckets.len);
        if (new_size >= HASHSET_DEFAULT_SIZE)
        {
            hs_resize(hs, new_size);
        }
    }
    return true;
}
void hs_free(HashSet *hs)
{
    for (size_t i = 0; i < hs->buckets.len; i += 1)
    {

        LinkedList *ll = (LinkedList *)vec_get(&hs->buckets, i);
        ll_free(ll);
    }
    vec_free(&hs->buckets);
    hs->element_count = 0;
}

uint64_t hs_hash_int32_t(const void *a)
{
    int32_t val = *(const int32_t *)a;
    uint64_t x = (uint32_t)val;

    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x;
}

bool hs_eq_int32_t(const void *a, const void *b)
{
    return *(const int32_t *)a == *(const int32_t *)b;
}