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
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("vector");
  (void)argc;
  (void)argv;

  test_calloc_metadata();
  test_vector_memory();
  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, details)();
  }

  /** the vector fixture has been released: everything must balance to zero */
  CGRAPH_ASSERT_MEMBASE();
  CGRAPH_ASSERT_MEMORY();
  return CGRAPH_ASSERT_SUMMARY();
}
