#include <stdlib.h>
#include <string.h>

#include "linked_list.h"

LinkedList ll_new(size_t element_size)
{
    return (LinkedList){
        .element_size = element_size,
        .head = NULL,
        .tail = NULL,
        .length = 0};
}

LinkedListNode *ll_node_with_data(size_t element_size, const void *data)
{
    LinkedListNode *new_node = malloc(sizeof(LinkedListNode) + element_size);
    if (new_node == NULL)
    {
        return NULL;
    }
    memcpy(new_node->data, data, element_size);
    return new_node;
}

bool ll_push_to_index(LinkedList *ll, size_t index, const void *data)
{
    if (index > ll->length)
    {
        return false;
    }
    if (index == 0)
    {
        return ll_push_front(ll, data);
    }
    LinkedListNode *new_previous = ll->head;
    if (index == ll->length)
    {
        new_previous = ll->tail;
    }
    else
    {
        for (size_t i = 0; i < index - 1; i += 1)
        {
            new_previous = new_previous->next;
        }
    }
    LinkedListNode *new_node = ll_node_with_data(ll->element_size, data);
    if (new_node == NULL)
    {
        return false;
    }
    new_node->previous = new_previous;
    new_node->next = new_previous->next;
    if (new_previous->next != NULL)
    {
        new_previous->next->previous = new_node;
    }
    new_previous->next = new_node;
    if (index == ll->length)
    {
        ll->tail = new_node;
    }
    ll->length += 1;
    return true;
}
bool ll_push_front(LinkedList *ll, const void *data)
{
    LinkedListNode *new_node = ll_node_with_data(ll->element_size, data);
    if (new_node == NULL)
    {
        return false;
    }
    new_node->next = ll->head;
    new_node->previous = NULL;
    if (ll->head != NULL)
    {
        ll->head->previous = new_node;
    }
    ll->head = new_node;
    if (ll->tail == NULL)
    {
        ll->tail = ll->head;
    }
    ll->length += 1;
    return true;
}
bool ll_push_back(LinkedList *ll, const void *data)
{
    return ll_push_to_index(ll, ll->length, data);
}

void *ll_get(const LinkedList *ll, size_t index)
{
    if (index >= ll->length)
    {
        return NULL;
    }
    LinkedListNode *node = ll->head;
    if (index == 0)
    {
        node = ll->head;
    }
    else if (index == ll->length - 1)
    {
        node = ll->tail;
    }
    else
    {
        for (size_t i = 0; i < index; i += 1)
        {
            node = node->next;
        }
    }
    return node->data;
}
void *ll_front(const LinkedList *ll)
{
    return ll_get(ll, 0);
}
void *ll_back(const LinkedList *ll)
{
    if (ll->length == 0)
    {
        return NULL;
    }
    return ll_get(ll, ll->length - 1);
}

bool ll_remove_from_index(LinkedList *ll, size_t index, void *out)
{
    if (index >= ll->length)
    {
        return false;
    }
    LinkedListNode *node = ll->head;
    if (index == 0)
    {
        node = ll->head;
    }
    else if (index == ll->length - 1)
    {
        node = ll->tail;
    }
    else
    {
        for (size_t i = 0; i < index; i += 1)
        {
            node = node->next;
        }
    }
    if (node->previous != NULL)
    {
        node->previous->next = node->next;
    }
    if (node->next != NULL)
    {
        node->next->previous = node->previous;
    }
    if (node == ll->head)
    {
        ll->head = node->next;
    }
    if (node == ll->tail)
    {
        ll->tail = node->previous;
    }
    if (out != NULL)
    {
        memcpy(out, node->data, ll->element_size);
    }
    free(node);
    ll->length -= 1;
    return true;
}
bool ll_pop_front(LinkedList *ll, void *out)
{
    return ll_remove_from_index(ll, 0, out);
}
bool ll_pop_back(LinkedList *ll, void *out)
{
    if (ll->length == 0)
    {
        return false;
    }
    return ll_remove_from_index(ll, ll->length - 1, out);
}

void ll_free(LinkedList *ll)
{
    LinkedListNode *node = ll->head;
    while (node != NULL)
    {
        LinkedListNode *next = node->next;
        free(node);
        node = next;
    }
    ll->head = NULL;
    ll->tail = NULL;
    ll->length = 0;
}