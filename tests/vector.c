#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_vector.h"
#include "cgraph_assert.h"

int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("vector");
  TYPE *vector = FUNCTION(NAME, calloc)(CGRAPH_INT8_T, 16);
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(NULL != vector, "calloc");
  if (NULL != vector) {
    CGRAPH_ASSERT((0 == vector->len) && (16 <= vector->size),
                  "initial metadata");
    CGRAPH_ASSERT(NULL != vector->data, "data");
    FUNCTION(NAME, free)(vector);
  }
  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, details)();
  }

  return CGRAPH_ASSERT_SUMMARY();
}
