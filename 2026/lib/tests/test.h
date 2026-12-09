#ifndef TEST_H
#define TEST_H 1

#include <stdio.h>
#include <stdlib.h>

static int tests_run = 0;
static int tests_failed = 0;
static int current_test_failed = 0;

#define ASSERT_TRUE(expr)                                              \
    do                                                                 \
    {                                                                  \
        if (!(expr))                                                   \
        {                                                              \
            fprintf(stderr, "  FAIL: %s:%d: %s\n", __FILE__, __LINE__, \
                    #expr);                                            \
            current_test_failed = 1;                                   \
            return;                                                    \
        }                                                              \
    } while (0)

#define ASSERT_EQ_INT(expected, actual)                                 \
    do                                                                  \
    {                                                                   \
        long long _exp = (long long)(expected);                         \
        long long _act = (long long)(actual);                           \
        if (_exp != _act)                                               \
        {                                                               \
            fprintf(stderr, "  FAIL: %s:%d: expected %lld, got %lld\n", \
                    __FILE__, __LINE__, _exp, _act);                    \
            current_test_failed = 1;                                    \
            return;                                                     \
        }                                                               \
    } while (0)

#define ASSERT_EQ_SIZE(expected, actual)                              \
    do                                                                \
    {                                                                 \
        size_t _exp = (size_t)(expected);                             \
        size_t _act = (size_t)(actual);                               \
        if (_exp != _act)                                             \
        {                                                             \
            fprintf(stderr, "  FAIL: %s:%d: expected %zu, got %zu\n", \
                    __FILE__, __LINE__, _exp, _act);                  \
            current_test_failed = 1;                                  \
            return;                                                   \
        }                                                             \
    } while (0)

#define RUN_TEST(fn)                     \
    do                                   \
    {                                    \
        current_test_failed = 0;         \
        tests_run++;                     \
        fn();                            \
        if (current_test_failed)         \
        {                                \
            tests_failed++;              \
        }                                \
        else                             \
        {                                \
            printf("  PASS: %s\n", #fn); \
        }                                \
    } while (0)

#define TEST_SUMMARY()                                           \
    do                                                           \
    {                                                            \
        printf("%d/%d tests passed\n", tests_run - tests_failed, \
               tests_run);                                       \
        return tests_failed > 0 ? 1 : 0;                         \
    } while (0)

#endif