#include "test.h"
#include "linked_list.h"

typedef struct
{
    double weight;
    int id;
    char tag[5];
} TestItem;

static void test_new_and_empty(void)
{
    LinkedList ll = ll_new(sizeof(int));
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);
    ASSERT_EQ_SIZE(0, ll.length);
    ASSERT_EQ_SIZE(sizeof(int), ll.element_size);

    ASSERT_TRUE(ll_front(&ll) == NULL);
    ASSERT_TRUE(ll_back(&ll) == NULL);
    ASSERT_TRUE(ll_get(&ll, 0) == NULL);

    int out = 0;
    ASSERT_TRUE(!ll_pop_front(&ll, &out));
    ASSERT_TRUE(!ll_pop_back(&ll, &out));
    ASSERT_TRUE(!ll_remove_from_index(&ll, 0, &out));

    ll_free(&ll);
}

static void test_push_back_and_get(void)
{
    LinkedList ll = ll_new(sizeof(int));
    ASSERT_EQ_SIZE(0, ll.length);

    for (int i = 0; i < 50; i++)
    {
        ASSERT_TRUE(ll_push_back(&ll, &i));
    }

    ASSERT_EQ_SIZE(50, ll.length);
    ASSERT_TRUE(ll.head != NULL);
    ASSERT_TRUE(ll.tail != NULL);
    ASSERT_TRUE(ll.head->previous == NULL);
    ASSERT_TRUE(ll.tail->next == NULL);

    ASSERT_EQ_INT(0, *(int *)ll_front(&ll));
    ASSERT_EQ_INT(49, *(int *)ll_back(&ll));
    ASSERT_EQ_INT(0, *(int *)ll_get(&ll, 0));
    ASSERT_EQ_INT(25, *(int *)ll_get(&ll, 25));
    ASSERT_EQ_INT(49, *(int *)ll_get(&ll, 49));
    ASSERT_TRUE(ll_get(&ll, 50) == NULL);

    ll_free(&ll);
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);
    ASSERT_EQ_SIZE(0, ll.length);
}

static void test_push_front(void)
{
    LinkedList ll = ll_new(sizeof(int));

    for (int i = 1; i <= 5; i++)
    {
        ASSERT_TRUE(ll_push_front(&ll, &i));
    }

    ASSERT_EQ_SIZE(5, ll.length);
    ASSERT_EQ_INT(5, *(int *)ll_front(&ll));
    ASSERT_EQ_INT(1, *(int *)ll_back(&ll));

    for (size_t i = 0; i < 5; i++)
    {
        ASSERT_EQ_INT((int)(5 - i), *(int *)ll_get(&ll, i));
    }

    ll_free(&ll);
}

static void test_push_to_index(void)
{
    LinkedList ll = ll_new(sizeof(int));
    int v5 = 5;
    int v10 = 10;
    int v20 = 20;
    int v30 = 30;
    int v99 = 99;

    ASSERT_TRUE(ll_push_to_index(&ll, 0, &v10));
    ASSERT_EQ_SIZE(1, ll.length);
    ASSERT_TRUE(ll.head == ll.tail);

    ASSERT_TRUE(ll_push_to_index(&ll, 1, &v30));
    ASSERT_EQ_SIZE(2, ll.length);

    ASSERT_TRUE(ll_push_to_index(&ll, 0, &v5));
    ASSERT_EQ_SIZE(3, ll.length);

    ASSERT_TRUE(ll_push_to_index(&ll, 2, &v20));
    ASSERT_EQ_SIZE(4, ll.length);

    ASSERT_TRUE(!ll_push_to_index(&ll, 5, &v99));
    ASSERT_EQ_SIZE(4, ll.length);

    ASSERT_EQ_INT(5, *(int *)ll_get(&ll, 0));
    ASSERT_EQ_INT(10, *(int *)ll_get(&ll, 1));
    ASSERT_EQ_INT(20, *(int *)ll_get(&ll, 2));
    ASSERT_EQ_INT(30, *(int *)ll_get(&ll, 3));
    ASSERT_EQ_INT(5, *(int *)ll_front(&ll));
    ASSERT_EQ_INT(30, *(int *)ll_back(&ll));

    ll_free(&ll);
}

static void test_pop_front_and_back(void)
{
    LinkedList ll = ll_new(sizeof(int));
    int values[] = {10, 20, 30, 40};
    for (size_t i = 0; i < 4; i++)
    {
        ll_push_back(&ll, &values[i]);
    }

    int popped = 0;
    ASSERT_TRUE(ll_pop_front(&ll, &popped));
    ASSERT_EQ_INT(10, popped);
    ASSERT_EQ_SIZE(3, ll.length);
    ASSERT_EQ_INT(20, *(int *)ll_front(&ll));
    ASSERT_TRUE(ll.head->previous == NULL);

    ASSERT_TRUE(ll_pop_back(&ll, &popped));
    ASSERT_EQ_INT(40, popped);
    ASSERT_EQ_SIZE(2, ll.length);
    ASSERT_EQ_INT(30, *(int *)ll_back(&ll));
    ASSERT_TRUE(ll.tail->next == NULL);

    ASSERT_TRUE(ll_pop_front(&ll, NULL));
    ASSERT_EQ_SIZE(1, ll.length);
    ASSERT_TRUE(ll.head == ll.tail);
    ASSERT_EQ_INT(30, *(int *)ll_front(&ll));

    ASSERT_TRUE(ll_pop_back(&ll, &popped));
    ASSERT_EQ_INT(30, popped);
    ASSERT_EQ_SIZE(0, ll.length);
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);

    ASSERT_TRUE(!ll_pop_front(&ll, &popped));
    ASSERT_TRUE(!ll_pop_back(&ll, &popped));

    ll_free(&ll);
}

static void test_remove_from_index(void)
{
    LinkedList ll = ll_new(sizeof(int));
    int values[] = {10, 20, 30, 40, 50};
    for (size_t i = 0; i < 5; i++)
    {
        ll_push_back(&ll, &values[i]);
    }

    int removed = 0;
    ASSERT_TRUE(ll_remove_from_index(&ll, 2, &removed));
    ASSERT_EQ_INT(30, removed);
    ASSERT_EQ_SIZE(4, ll.length);
    ASSERT_EQ_INT(10, *(int *)ll_get(&ll, 0));
    ASSERT_EQ_INT(20, *(int *)ll_get(&ll, 1));
    ASSERT_EQ_INT(40, *(int *)ll_get(&ll, 2));
    ASSERT_EQ_INT(50, *(int *)ll_get(&ll, 3));

    ASSERT_TRUE(ll_remove_from_index(&ll, 0, NULL));
    ASSERT_EQ_SIZE(3, ll.length);
    ASSERT_EQ_INT(20, *(int *)ll_front(&ll));
    ASSERT_TRUE(ll.head->previous == NULL);

    ASSERT_TRUE(ll_remove_from_index(&ll, 2, &removed));
    ASSERT_EQ_INT(50, removed);
    ASSERT_EQ_SIZE(2, ll.length);
    ASSERT_EQ_INT(40, *(int *)ll_back(&ll));
    ASSERT_TRUE(ll.tail->next == NULL);

    ASSERT_TRUE(!ll_remove_from_index(&ll, 2, NULL));
    ASSERT_EQ_SIZE(2, ll.length);

    ASSERT_TRUE(ll_remove_from_index(&ll, 1, NULL));
    ASSERT_TRUE(ll_remove_from_index(&ll, 0, NULL));
    ASSERT_EQ_SIZE(0, ll.length);
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);

    ll_free(&ll);
}

static void test_node_links(void)
{
    LinkedList ll = ll_new(sizeof(int));
    int vals[] = {1, 2, 3, 4};
    for (size_t i = 0; i < 4; i++)
    {
        ll_push_back(&ll, &vals[i]);
    }

    ll_remove_from_index(&ll, 1, NULL); /* [1, 3, 4] */
    ll_push_to_index(&ll, 1, &vals[1]); /* [1, 2, 3, 4] */

    size_t forward_count = 0;
    LinkedListNode *prev = NULL;
    for (LinkedListNode *curr = ll.head; curr != NULL; curr = curr->next)
    {
        ASSERT_TRUE(curr->previous == prev);
        forward_count++;
        ASSERT_EQ_INT((int)forward_count, *(int *)curr->data);
        prev = curr;
    }
    ASSERT_EQ_SIZE(4, forward_count);
    ASSERT_TRUE(prev == ll.tail);

    size_t backward_count = 0;
    LinkedListNode *next = NULL;
    for (LinkedListNode *curr = ll.tail; curr != NULL; curr = curr->previous)
    {
        ASSERT_TRUE(curr->next == next);
        ASSERT_EQ_INT((int)(4 - backward_count), *(int *)curr->data);
        backward_count++;
        next = curr;
    }
    ASSERT_EQ_SIZE(4, backward_count);
    ASSERT_TRUE(next == ll.head);

    ll_free(&ll);
}

static void test_custom_struct_and_mutation(void)
{
    LinkedList ll = ll_new(sizeof(TestItem));

    TestItem a = {12.5, 101, "alfa"};
    TestItem b = {99.75, 202, "beta"};

    ASSERT_TRUE(ll_push_back(&ll, &a));
    ASSERT_TRUE(ll_push_back(&ll, &b));

    TestItem *first = (TestItem *)ll_get(&ll, 0);
    ASSERT_TRUE(first != NULL);
    ASSERT_EQ_INT(101, first->id);
    ASSERT_TRUE(first->weight == 12.5);
    ASSERT_EQ_INT('a', first->tag[0]);

    first->id = 999;
    ASSERT_EQ_INT(999, ((TestItem *)ll_front(&ll))->id);

    TestItem popped = {0};
    ASSERT_TRUE(ll_pop_back(&ll, &popped));
    ASSERT_EQ_INT(202, popped.id);
    ASSERT_TRUE(popped.weight == 99.75);
    ASSERT_EQ_INT('b', popped.tag[0]);

    ll_free(&ll);
}

static void test_free_and_reuse(void)
{
    LinkedList ll = ll_new(sizeof(int));

    ll_free(&ll);
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);
    ASSERT_EQ_SIZE(0, ll.length);

    int x = 42;
    ASSERT_TRUE(ll_push_back(&ll, &x));
    ASSERT_EQ_SIZE(1, ll.length);

    ll_free(&ll);
    ASSERT_TRUE(ll.head == NULL);
    ASSERT_TRUE(ll.tail == NULL);
    ASSERT_EQ_SIZE(0, ll.length);

    int y = 84;
    ASSERT_TRUE(ll_push_front(&ll, &y));
    ASSERT_EQ_SIZE(1, ll.length);
    ASSERT_EQ_INT(84, *(int *)ll_front(&ll));

    ll_free(&ll);
}

int main(void)
{
    RUN_TEST(test_new_and_empty);
    RUN_TEST(test_push_back_and_get);
    RUN_TEST(test_push_front);
    RUN_TEST(test_push_to_index);
    RUN_TEST(test_pop_front_and_back);
    RUN_TEST(test_remove_from_index);
    RUN_TEST(test_node_links);
    RUN_TEST(test_custom_struct_and_mutation);
    RUN_TEST(test_free_and_reuse);
    TEST_SUMMARY();
}