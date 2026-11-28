/* Adapted from skeeto/growable-buf tests.c (public domain). */
#include <check.h>

#include "buf.h"

START_TEST(test_initialization_and_clear)
{
    float *a = NULL;
    ck_assert_uint_eq(buf_capacity(a), 0);
    ck_assert_uint_eq(buf_size(a), 0);
    buf_push(a, 1.3f);
    ck_assert_uint_eq(buf_size(a), 1);
    ck_assert(a[0] == 1.3f);

    size_t capacity = buf_capacity(a);
    buf_clear(a);
    ck_assert_ptr_nonnull(a);
    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert_uint_eq(buf_capacity(a), capacity);
    ck_assert(a[0] == 1.3f);
    buf_free(a);
    ck_assert_ptr_null(a);

    buf_clear(a);
    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert_ptr_null(a);
    buf_free(a);
}
END_TEST

START_TEST(test_push_and_index)
{
    long *a = NULL;
    for (long i = 0; i < 10000; ++i)
        buf_push(a, i);
    ck_assert_uint_eq(buf_size(a), 10000);
    for (long i = 0; i < 10000; ++i)
        ck_assert_int_eq(a[i], i);
    buf_free(a);
}
END_TEST

START_TEST(test_grow_and_truncate)
{
    long *a = NULL;
    buf_grow(a, 1000);
    ck_assert_uint_eq(buf_capacity(a), 1000);
    ck_assert_uint_eq(buf_size(a), 0);
    buf_trunc(a, 100);
    ck_assert_uint_eq(buf_capacity(a), 100);
    buf_free(a);
}
END_TEST

START_TEST(test_pop)
{
    float *a = NULL;
    buf_push(a, 1.1f);
    buf_push(a, 1.2f);
    buf_push(a, 1.3f);
    buf_push(a, 1.4f);
    ck_assert_uint_eq(buf_size(a), 4);
    ck_assert(buf_pop(a) == 1.4f);
    buf_trunc(a, 3);
    ck_assert_uint_eq(buf_size(a), 3);
    ck_assert(buf_pop(a) == 1.3f);
    ck_assert(buf_pop(a) == 1.2f);
    ck_assert(buf_pop(a) == 1.1f);
    ck_assert_uint_eq(buf_size(a), 0);
    buf_free(a);
}
END_TEST

START_TEST(test_truncate_discards_elements)
{
    int *a = NULL;
    buf_push(a, 11);
    buf_push(a, 22);
    buf_trunc(a, 1);
    ck_assert_uint_eq(buf_capacity(a), 1);
    ck_assert_uint_eq(buf_size(a), 1);
    ck_assert_int_eq(a[0], 11);
    buf_free(a);
}
END_TEST

int
main(void)
{
    Suite *suite = suite_create("growable-buf");
    TCase *buffers = tcase_create("buffers");
    tcase_add_test(buffers, test_initialization_and_clear);
    tcase_add_test(buffers, test_push_and_index);
    tcase_add_test(buffers, test_grow_and_truncate);
    tcase_add_test(buffers, test_pop);
    tcase_add_test(buffers, test_truncate_discards_elements);
    suite_add_tcase(suite, buffers);

    SRunner *runner = srunner_create(suite);
    srunner_run_all(runner, CK_NORMAL);
    int failures = srunner_ntests_failed(runner);
    srunner_free(runner);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
