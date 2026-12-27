#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_float16.h"
#include "cgraph_assert.h"

int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("float16");
  TYPE zero = FUNCTION(NAME, zero)();
  TYPE one = FUNCTION(NAME, one)();
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(zero == 0, "zero value");
  CGRAPH_ASSERT(FUNCTION(NAME, iszero)(zero), "iszero");
  CGRAPH_ASSERT(!FUNCTION(NAME, iszero)(one), "one is not zero");
  CGRAPH_ASSERT(FUNCTION(NAME, isone)(one), "isone");
  CGRAPH_ASSERT(!FUNCTION(NAME, isone)(zero), "zero is not one");
  CGRAPH_ASSERT(FUNCTION(NAME, test)(one), "test recognizes one");
  CGRAPH_ASSERT(!FUNCTION(NAME, isnan)(one), "one is not nan");
  CGRAPH_ASSERT(!FUNCTION(NAME, isinf)(one), "one is not inf");

  return CGRAPH_ASSERT_SUMMARY();
}
