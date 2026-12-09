#ifndef LINKED_LIST_H
#define LINKED_LIST_H 1

#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct LinkedListNode
{
    struct LinkedListNode *next;
    struct LinkedListNode *previous;
    alignas(max_align_t) unsigned char data[];
} LinkedListNode;

typedef struct
{
    LinkedListNode *head;
    LinkedListNode *tail;
    size_t length;
    size_t element_size;
} LinkedList;

LinkedList ll_new(size_t element_size);

bool ll_push_to_index(LinkedList *ll, size_t index, const void *data);
bool ll_push_front(LinkedList *ll, const void *data);
bool ll_push_back(LinkedList *ll, const void *data);

bool ll_remove_from_index(LinkedList *ll, size_t index, void *out);
bool ll_pop_front(LinkedList *ll, void *out);
bool ll_pop_back(LinkedList *ll, void *out);

void *ll_get(const LinkedList *ll, size_t index);
void *ll_front(const LinkedList *ll);
void *ll_back(const LinkedList *ll);

void ll_free(LinkedList *ll);

#endif