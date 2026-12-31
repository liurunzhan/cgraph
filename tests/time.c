#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_time.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("time");
  TYPE current = FUNCTION(NAME, localtime1)();
  TYPE first = FUNCTION(NAME, init1)(2026, 1, 2, 3, 4, 5);
  TYPE second = FUNCTION(NAME, init1)(2026, 1, 2, 3, 4, 6);
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(FUNCTION(NAME, check)(current), "localtime1 is valid");
  CGRAPH_ASSERT(FUNCTION(NAME, check1)(first), "init1 is valid");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(first, first), "eq reflexive");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(first, second), "eq distinguishes seconds");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(second, first), "gt orders seconds");
  CGRAPH_ASSERT(!FUNCTION(NAME, gt)(first, second), "gt is asymmetric");
  CGRAPH_ASSERT(FUNCTION(NAME, isone1)(FUNCTION(NAME, one1)()), "one1");
  CGRAPH_ASSERT(FUNCTION(NAME, iszero1)(FUNCTION(NAME, zero1)()), "zero1");

  FUNCTION(NAME, details)();
  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln1)(stdout, current);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
