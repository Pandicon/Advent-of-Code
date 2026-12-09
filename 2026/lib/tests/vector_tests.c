#include "test.h"
#include "vector.h"

static void test_push_and_get(void)
{
    Vec v = vec_new(sizeof(int));
    ASSERT_EQ_SIZE(0, v.len);

    for (int i = 0; i < 50; i++)
    {
        vec_push(&v, &i);
    }

    ASSERT_EQ_SIZE(50, v.len);
    ASSERT_EQ_INT(0, *(int *)vec_get(&v, 0));
    ASSERT_EQ_INT(25, *(int *)vec_get(&v, 25));
    ASSERT_EQ_INT(49, *(int *)vec_get(&v, 49));
    ASSERT_TRUE(vec_get(&v, 50) == NULL);

    vec_free(&v);
    ASSERT_TRUE(v.data == NULL);
    ASSERT_EQ_SIZE(0, v.len);
}

static void test_remove(void)
{
    Vec v = vec_new(sizeof(int));
    int values[] = {10, 20, 30, 40};
    for (size_t i = 0; i < 4; i++)
    {
        vec_push(&v, &values[i]);
    }

    int removed = 0;
    ASSERT_TRUE(vec_remove(&v, 1, &removed));
    ASSERT_EQ_INT(20, removed);
    ASSERT_EQ_SIZE(3, v.len);
    ASSERT_EQ_INT(10, *(int *)vec_get(&v, 0));
    ASSERT_EQ_INT(30, *(int *)vec_get(&v, 1));
    ASSERT_EQ_INT(40, *(int *)vec_get(&v, 2));

    ASSERT_TRUE(vec_remove(&v, 2, NULL));
    ASSERT_EQ_SIZE(2, v.len);
    ASSERT_TRUE(!vec_remove(&v, 2, NULL));

    vec_free(&v);
}

typedef struct
{
    double score;
    int id;
    char name[8];
} Record;

static void test_clone_basic(void)
{
    Vec orig = vec_new(sizeof(int));
    for (int i = 0; i < 20; i++)
    {
        vec_push(&orig, &i);
    }

    Vec copy = vec_clone(&orig);

    ASSERT_EQ_SIZE(orig.len, copy.len);
    ASSERT_TRUE(copy.data != NULL);
    ASSERT_TRUE(copy.data != orig.data);

    for (size_t i = 0; i < orig.len; i++)
    {
        ASSERT_EQ_INT(*(int *)vec_get(&orig, i), *(int *)vec_get(&copy, i));
    }

    vec_free(&orig);
    vec_free(&copy);
}

static void test_clone_independence(void)
{
    Vec orig = vec_new(sizeof(int));
    int values[] = {10, 20, 30};
    for (size_t i = 0; i < 3; i++)
    {
        vec_push(&orig, &values[i]);
    }

    Vec copy = vec_clone(&orig);

    *(int *)vec_get(&orig, 1) = 999;
    ASSERT_EQ_INT(20, *(int *)vec_get(&copy, 1));

    *(int *)vec_get(&copy, 0) = -50;
    ASSERT_EQ_INT(10, *(int *)vec_get(&orig, 0));

    int extra = 40;
    vec_push(&orig, &extra);
    ASSERT_TRUE(vec_remove(&copy, 2, NULL));
    ASSERT_EQ_SIZE(4, orig.len);
    ASSERT_EQ_SIZE(2, copy.len);

    vec_free(&orig);
    ASSERT_EQ_SIZE(2, copy.len);
    ASSERT_EQ_INT(-50, *(int *)vec_get(&copy, 0));
    ASSERT_EQ_INT(20, *(int *)vec_get(&copy, 1));

    vec_push(&copy, &extra);
    ASSERT_EQ_SIZE(3, copy.len);
    ASSERT_EQ_INT(40, *(int *)vec_get(&copy, 2));

    vec_free(&copy);
}

static void test_clone_empty(void)
{
    Vec orig = vec_new(sizeof(int));
    Vec copy = vec_clone(&orig);

    ASSERT_EQ_SIZE(0, copy.len);
    ASSERT_TRUE(vec_get(&copy, 0) == NULL);

    int val = 123;
    vec_push(&copy, &val);
    ASSERT_EQ_SIZE(1, copy.len);
    ASSERT_EQ_INT(123, *(int *)vec_get(&copy, 0));
    ASSERT_EQ_SIZE(0, orig.len);

    vec_free(&orig);
    vec_free(&copy);
}

static void test_clone_structs(void)
{
    Vec orig = vec_new(sizeof(Record));
    Record r1 = {1.5, 10, "first"};
    Record r2 = {2.5, 20, "second"};
    vec_push(&orig, &r1);
    vec_push(&orig, &r2);

    Vec copy = vec_clone(&orig);
    ASSERT_EQ_SIZE(2, copy.len);
    ASSERT_TRUE(copy.data != orig.data);

    Record *c0 = (Record *)vec_get(&copy, 0);
    Record *c1 = (Record *)vec_get(&copy, 1);
    ASSERT_EQ_INT(10, c0->id);
    ASSERT_TRUE(c0->score == 1.5);
    ASSERT_EQ_INT('f', c0->name[0]);
    ASSERT_EQ_INT(20, c1->id);
    ASSERT_TRUE(c1->score == 2.5);
    ASSERT_EQ_INT('s', c1->name[0]);

    c0->id = 777;
    ASSERT_EQ_INT(10, ((Record *)vec_get(&orig, 0))->id);

    vec_free(&orig);
    vec_free(&copy);
}
int main(void)
{
    RUN_TEST(test_push_and_get);
    RUN_TEST(test_remove);
    RUN_TEST(test_clone_basic);
    RUN_TEST(test_clone_independence);
    RUN_TEST(test_clone_empty);
    RUN_TEST(test_clone_structs);
    TEST_SUMMARY();
}