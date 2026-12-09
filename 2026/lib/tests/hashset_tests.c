#include <string.h>

#include "test.h"
#include "hashset.h"

typedef struct
{
    int32_t x;
    int32_t y;
} Point;

static uint64_t hash_point(const void *element)
{
    const Point *p = (const Point *)element;
    return ((uint64_t)(uint32_t)p->x << 32) | (uint64_t)(uint32_t)p->y;
}

static bool eq_point(const void *a, const void *b)
{
    const Point *pa = (const Point *)a;
    const Point *pb = (const Point *)b;
    return pa->x == pb->x && pa->y == pb->y;
}

static uint64_t colliding_hash_int32(const void *element)
{
    const int32_t *val = (const int32_t *)element;
    return (uint64_t)(*val & 1);
}

static void test_new_and_empty(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);
    ASSERT_EQ_SIZE(sizeof(int32_t), hs.element_size);
    ASSERT_EQ_SIZE(0, hs.element_count);
    ASSERT_EQ_SIZE(HASHSET_DEFAULT_SIZE, hs.buckets.len);

    int32_t probe = 42;
    ASSERT_TRUE(!hs_contains(&hs, &probe));
    ASSERT_TRUE(!hs_remove(&hs, &probe));

    hs_free(&hs);
}

static void test_insert_and_contains(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);

    int32_t values[] = {-50, -1, 0, 7, 42, 1024};
    size_t count = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < count; i++)
    {
        ASSERT_TRUE(hs_insert(&hs, &values[i]));
        ASSERT_EQ_SIZE(i + 1, hs.element_count);
    }

    for (size_t i = 0; i < count; i++)
    {
        ASSERT_TRUE(hs_contains(&hs, &values[i]));
    }

    int32_t missing[] = {-2, 1, 8, 999};
    for (size_t i = 0; i < 4; i++)
    {
        ASSERT_TRUE(!hs_contains(&hs, &missing[i]));
    }

    hs_free(&hs);
}

static void test_duplicate_insert(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);

    int32_t a = 10;
    int32_t b = 20;
    int32_t dup_a = 10;

    ASSERT_TRUE(hs_insert(&hs, &a));
    ASSERT_TRUE(hs_insert(&hs, &b));
    ASSERT_EQ_SIZE(2, hs.element_count);

    ASSERT_TRUE(!hs_insert(&hs, &dup_a));
    ASSERT_EQ_SIZE(2, hs.element_count);
    ASSERT_TRUE(hs_contains(&hs, &a));
    ASSERT_TRUE(hs_contains(&hs, &b));

    hs_free(&hs);
}

static void test_remove(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);

    int32_t values[] = {10, 20, 30, 40};
    for (size_t i = 0; i < 4; i++)
    {
        ASSERT_TRUE(hs_insert(&hs, &values[i]));
    }

    int32_t target = 20;
    ASSERT_TRUE(hs_remove(&hs, &target));
    ASSERT_EQ_SIZE(3, hs.element_count);
    ASSERT_TRUE(!hs_contains(&hs, &target));

    ASSERT_TRUE(!hs_remove(&hs, &target));
    ASSERT_EQ_SIZE(3, hs.element_count);

    ASSERT_TRUE(hs_contains(&hs, &values[0]));
    ASSERT_TRUE(hs_contains(&hs, &values[2]));
    ASSERT_TRUE(hs_contains(&hs, &values[3]));

    ASSERT_TRUE(hs_insert(&hs, &target));
    ASSERT_EQ_SIZE(4, hs.element_count);
    ASSERT_TRUE(hs_contains(&hs, &target));

    hs_free(&hs);
}

static void test_collisions(void)
{
    HashSet hs = hs_new(sizeof(int32_t), colliding_hash_int32, hs_eq_int32_t);

    for (int32_t i = 0; i < 12; i++)
    {
        ASSERT_TRUE(hs_insert(&hs, &i));
    }
    ASSERT_EQ_SIZE(12, hs.element_count);

    int32_t dup = 6;
    ASSERT_TRUE(!hs_insert(&hs, &dup));
    ASSERT_EQ_SIZE(12, hs.element_count);

    int32_t rem_even = 4;
    int32_t rem_odd = 5;
    ASSERT_TRUE(hs_remove(&hs, &rem_even));
    ASSERT_TRUE(hs_remove(&hs, &rem_odd));
    ASSERT_EQ_SIZE(10, hs.element_count);

    for (int32_t i = 0; i < 12; i++)
    {
        if (i == 4 || i == 5)
        {
            ASSERT_TRUE(!hs_contains(&hs, &i));
        }
        else
        {
            ASSERT_TRUE(hs_contains(&hs, &i));
        }
    }

    hs_free(&hs);
}

static void test_upscale_and_downscale(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);
    size_t initial_buckets = hs.buckets.len;

    for (int32_t i = 0; i < 100; i++)
    {
        ASSERT_TRUE(hs_insert(&hs, &i));
    }
    ASSERT_EQ_SIZE(100, hs.element_count);
    size_t peak_buckets = hs.buckets.len;
    ASSERT_TRUE(peak_buckets > initial_buckets);

    for (int32_t i = 0; i < 100; i++)
    {
        ASSERT_TRUE(hs_contains(&hs, &i));
    }

    for (int32_t i = 0; i < 96; i++)
    {
        ASSERT_TRUE(hs_remove(&hs, &i));
    }
    ASSERT_EQ_SIZE(4, hs.element_count);
    ASSERT_TRUE(hs.buckets.len < peak_buckets);
    ASSERT_TRUE(hs.buckets.len >= HASHSET_DEFAULT_SIZE);

    for (int32_t i = 0; i < 100; i++)
    {
        if (i < 96)
        {
            ASSERT_TRUE(!hs_contains(&hs, &i));
        }
        else
        {
            ASSERT_TRUE(hs_contains(&hs, &i));
        }
    }

    hs_free(&hs);
}

static void test_custom_struct(void)
{
    HashSet hs = hs_new(sizeof(Point), hash_point, eq_point);

    Point p1 = {1, 2};
    Point p2 = {2, 1};
    Point p3 = {-3, 5};
    Point p1_copy = {1, 2};

    ASSERT_TRUE(hs_insert(&hs, &p1));
    ASSERT_TRUE(hs_insert(&hs, &p2));
    ASSERT_TRUE(hs_insert(&hs, &p3));
    ASSERT_EQ_SIZE(3, hs.element_count);

    ASSERT_TRUE(!hs_insert(&hs, &p1_copy));
    ASSERT_TRUE(hs_contains(&hs, &p1_copy));
    ASSERT_TRUE(hs_contains(&hs, &p2));

    ASSERT_TRUE(hs_remove(&hs, &p2));
    ASSERT_EQ_SIZE(2, hs.element_count);
    ASSERT_TRUE(!hs_contains(&hs, &p2));
    ASSERT_TRUE(hs_contains(&hs, &p1));
    ASSERT_TRUE(hs_contains(&hs, &p3));

    hs_free(&hs);
}

static void test_free_and_reuse(void)
{
    HashSet hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);

    for (int32_t i = 0; i < 20; i++)
    {
        hs_insert(&hs, &i);
    }

    hs_free(&hs);
    ASSERT_EQ_SIZE(0, hs.element_count);
    ASSERT_TRUE(hs.buckets.data == NULL);
    ASSERT_EQ_SIZE(0, hs.buckets.len);

    hs = hs_new(sizeof(int32_t), hs_hash_int32_t, hs_eq_int32_t);
    int32_t val = 77;
    ASSERT_TRUE(hs_insert(&hs, &val));
    ASSERT_EQ_SIZE(1, hs.element_count);
    ASSERT_TRUE(hs_contains(&hs, &val));

    hs_free(&hs);
}

int main(void)
{
    RUN_TEST(test_new_and_empty);
    RUN_TEST(test_insert_and_contains);
    RUN_TEST(test_duplicate_insert);
    RUN_TEST(test_remove);
    RUN_TEST(test_collisions);
    RUN_TEST(test_upscale_and_downscale);
    RUN_TEST(test_custom_struct);
    RUN_TEST(test_free_and_reuse);
    TEST_SUMMARY();
}