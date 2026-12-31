#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_vector.h"
#include "cgraph_assert.h"

/**
 * @brief Verify calloc metadata and cleanup
 */
static void test_calloc_metadata(void) {
  TYPE *vector = FUNCTION(NAME, calloc)(CGRAPH_INT8_T, 16);
  CGRAPH_ASSERT(NULL != vector, "calloc");
  if (NULL == vector) {
    return;
  }
  CGRAPH_ASSERT((0 == vector->len) && (16 <= vector->size),
                "initial metadata");
  CGRAPH_ASSERT(NULL != vector->data, "data");
  FUNCTION(NAME, free)(vector);
}

/**
 * @brief Verify create, resize, copy, and retype behavior
 */
static void test_vector_memory(void) {
  TYPE *vector = FUNCTION(NAME, create)(CGRAPH_INT8_T, 4);
  TYPE *copy;
  cgraph_int8_t *data;
  cgraph_int8_t *copy_data;
  cgraph_size_t i;
  CGRAPH_ASSERT(NULL != vector, "create");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  CGRAPH_ASSERT((4 == vector->len) && (4 <= vector->size),
                "create metadata");
  for (i = 0; i < 4; i++) {
    data[i] = (cgraph_int8_t)(i + 1);
  }

  vector = FUNCTION(NAME, resize)(vector, CGRAPH_INT8_T, 6);
  CGRAPH_ASSERT(NULL != vector, "resize grow");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  CGRAPH_ASSERT((6 == vector->len) && (6 <= vector->size),
                "resize grow metadata");
  for (i = 0; i < 4; i++) {
    CGRAPH_ASSERT(data[i] == (cgraph_int8_t)(i + 1), "resize grow data");
  }
  for (i = 4; i < 6; i++) {
    CGRAPH_ASSERT(0 == data[i], "resize grow zero");
  }

  vector = FUNCTION(NAME, resize)(vector, CGRAPH_INT8_T, 2);
  CGRAPH_ASSERT(NULL != vector, "resize shrink");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  CGRAPH_ASSERT((2 == vector->len) && (2 <= vector->size),
                "resize shrink metadata");
  CGRAPH_ASSERT((1 == data[0]) && (2 == data[1]),
                "resize shrink data");

  copy = FUNCTION(NAME, copy)(vector, 0);
  CGRAPH_ASSERT(NULL != copy, "copy");
  if (NULL == copy) {
    FUNCTION(NAME, free)(vector);
    return;
  }
  copy_data = (cgraph_int8_t *)copy->data;
  CGRAPH_ASSERT((2 == copy->len) && (2 <= copy->size),
                "copy metadata");
  CGRAPH_ASSERT((1 == copy_data[0]) && (2 == copy_data[1]),
                "copy data");
  FUNCTION(NAME, free)(copy);

  vector = FUNCTION(NAME, retype)(vector, CGRAPH_INT_T);
  CGRAPH_ASSERT(NULL != vector, "retype");
  if (NULL == vector) {
    return;
  }
  CGRAPH_ASSERT(CGRAPH_DTYPE_TYPE(vector) == CGRAPH_INT_T,
                "retype type");
  CGRAPH_ASSERT((2 == vector->len) && (2 <= vector->size),
                "retype metadata");
  FUNCTION(NAME, free)(vector);
}

/**
 * @brief Verify push, pop, find, delete, disable, hash, and equality
 */
static void test_vector_ops(void) {
  TYPE *vector = FUNCTION(NAME, create)(CGRAPH_INT_T, 4);
  TYPE *other;
  cgraph_int_t *data;
  cgraph_int_t value;
  cgraph_int_t *popped;
  cgraph_size_t i;
  CGRAPH_ASSERT(NULL != vector, "ops create");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int_t *)vector->data;
  for (i = 0; i < 4; i++) {
    data[i] = (cgraph_int_t)(i + 1);
  }
  value = 5;
  vector = FUNCTION(NAME, push)(vector, &value);
  CGRAPH_ASSERT(NULL != vector, "push");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int_t *)vector->data;
  CGRAPH_ASSERT(5 == vector->len, "push len");
  for (i = 0; i < 5; i++) {
    CGRAPH_ASSERT(data[i] == (cgraph_int_t)(i + 1), "push data");
  }
  CGRAPH_ASSERT(FUNCTION(NAME, find)(vector, &value), "find pushed");
  value = 99;
  CGRAPH_ASSERT(!FUNCTION(NAME, find)(vector, &value), "find missing");
  CGRAPH_ASSERT(FUNCTION(NAME, check)(vector), "check");
  popped = (cgraph_int_t *)FUNCTION(NAME, pop)(vector);
  CGRAPH_ASSERT((NULL != popped) && (5 == *popped), "pop value");
  CGRAPH_ASSERT(4 == vector->len, "pop len");

  value = 1;
  vector = FUNCTION(NAME, delete)(vector, &value);
  data = (cgraph_int_t *)vector->data;
  CGRAPH_ASSERT((3 == vector->len) && (2 == data[0]) && (3 == data[1]) &&
                (4 == data[2]),
                "delete value");
  value = 2;
  vector = FUNCTION(NAME, disable)(vector, &value);
  data = (cgraph_int_t *)vector->data;
  CGRAPH_ASSERT((2 == vector->len) && (3 == data[0]) && (4 == data[1]),
                "disable value");

  other = FUNCTION(NAME, copy)(vector, 0);
  CGRAPH_ASSERT(NULL != other, "ops copy");
  if (NULL != other) {
    CGRAPH_ASSERT(FUNCTION(NAME, eq)(vector, vector), "eq reflexive");
    CGRAPH_ASSERT(FUNCTION(NAME, eq)(vector, other), "eq same");
    CGRAPH_ASSERT(FUNCTION(NAME, hash)(vector) ==
                      FUNCTION(NAME, hash)(other),
                  "hash same");
    ((cgraph_int_t *)other->data)[0] = 100;
    CGRAPH_ASSERT(!FUNCTION(NAME, eq)(vector, other), "eq different");
    FUNCTION(NAME, free)(other);
  }
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(NULL, NULL), "eq both null");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(vector, NULL), "eq one null");
  FUNCTION(NAME, free)(vector);
}

/**
 * @brief Verify generation of prime values below a limit
 */
static void test_vector_primes(void) {
  TYPE *primes = FUNCTION(NAME, primes)(20);
  cgraph_int_t *data;
  const cgraph_int_t expected[8] = {2, 3, 5, 7, 11, 13, 17, 19};
  cgraph_size_t i;
  CGRAPH_ASSERT(NULL != primes, "primes");
  if (NULL == primes) {
    return;
  }
  CGRAPH_ASSERT(8 == primes->len, "primes len");
  data = (cgraph_int_t *)primes->data;
  for (i = 0; i < 8; i++) {
    CGRAPH_ASSERT(data[i] == expected[i], "primes value");
  }
  FUNCTION(NAME, free)(primes);
}

/**
 * @brief Verify shrinking a vector to zero and regrowing it
 */
static void test_vector_resize_zero(void) {
  TYPE *vector = FUNCTION(NAME, create)(CGRAPH_INT8_T, 4);
  cgraph_int8_t *data;
  cgraph_size_t i;
  CGRAPH_ASSERT(NULL != vector, "zero resize create");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  for (i = 0; i < 4; i++) {
    data[i] = (cgraph_int8_t)(i + 1);
  }
  vector = FUNCTION(NAME, resize)(vector, CGRAPH_INT8_T, 0);
  CGRAPH_ASSERT(NULL != vector, "resize to zero");
  if (NULL == vector) {
    return;
  }
  CGRAPH_ASSERT(0 == vector->len, "zero resize len");
  vector = FUNCTION(NAME, resize)(vector, CGRAPH_INT8_T, 4);
  CGRAPH_ASSERT(NULL != vector, "resize from zero");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  CGRAPH_ASSERT(4 == vector->len, "regrow len");
  for (i = 0; i < 4; i++) {
    CGRAPH_ASSERT(0 == data[i], "regrow zero");
  }
  FUNCTION(NAME, free)(vector);
}

/**
 * @brief Verify a same-width retype preserves vector data
 */
static void test_vector_retype_layout(void) {
  TYPE *vector = FUNCTION(NAME, create)(CGRAPH_INT8_T, 3);
  cgraph_int8_t *data;
  cgraph_uint8_t *udata;
  cgraph_size_t i;
  CGRAPH_ASSERT(NULL != vector, "retype layout create");
  if (NULL == vector) {
    return;
  }
  data = (cgraph_int8_t *)vector->data;
  for (i = 0; i < 3; i++) {
    data[i] = (cgraph_int8_t)(i + 1);
  }
  vector = FUNCTION(NAME, retype)(vector, CGRAPH_UINT8_T);
  CGRAPH_ASSERT(NULL != vector, "retype layout");
  if (NULL == vector) {
    return;
  }
  CGRAPH_ASSERT(CGRAPH_DTYPE_TYPE(vector) == CGRAPH_UINT8_T,
                "retype layout type");
  CGRAPH_ASSERT((3 == vector->len) && (3 <= vector->size),
                "retype layout metadata");
  udata = (cgraph_uint8_t *)vector->data;
  for (i = 0; i < 3; i++) {
    CGRAPH_ASSERT(udata[i] == (cgraph_uint8_t)(i + 1),
                  "retype layout data");
  }
  FUNCTION(NAME, free)(vector);
}

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("vector");
  (void)argc;
  (void)argv;

  test_calloc_metadata();
  test_vector_memory();
  test_vector_ops();
  test_vector_primes();
  test_vector_resize_zero();
  test_vector_retype_layout();
  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, details)();
  }

  /** the vector fixture has been released: everything must balance to zero */
  CGRAPH_ASSERT_MEMBASE();
  CGRAPH_ASSERT_MEMORY();
  return CGRAPH_ASSERT_SUMMARY();
}
