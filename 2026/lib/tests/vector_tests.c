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

int main(void)
{
    RUN_TEST(test_push_and_get);
    RUN_TEST(test_remove);
    TEST_SUMMARY();
}