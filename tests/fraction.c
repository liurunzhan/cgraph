#include <stdio.h>

#include "cgraph_file.h"
#include "cgraph_int.h"

#include "cgraph_fraction.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("fraction");
  TYPE fraction1 = FUNCTION(NAME, initnd)(1, 2);
  TYPE fraction2 = FUNCTION(NAME, one)();
  TYPE result;
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(FRACTION_NUM(fraction1) == 1 && FRACTION_DEN(fraction1) == 2,
                "initnd");
  CGRAPH_ASSERT(FRACTION_NUM(fraction2) == 1 && FRACTION_DEN(fraction2) == 1,
                "one");
  result = FUNCTION(NAME, add)(fraction1, fraction2);
  CGRAPH_ASSERT(FRACTION_NUM(result) == 3 && FRACTION_DEN(result) == 2, "add");
  result = FUNCTION(NAME, sub)(fraction1, fraction2);
  CGRAPH_ASSERT(FRACTION_NUM(result) == -1 && FRACTION_DEN(result) == 2, "sub");
  result = FUNCTION(NAME, mul)(fraction1, fraction2);
  CGRAPH_ASSERT(FRACTION_NUM(result) == 1 && FRACTION_DEN(result) == 2, "mul");
  result = FUNCTION(NAME, div)(fraction1, fraction2);
  CGRAPH_ASSERT(FRACTION_NUM(result) == 1 && FRACTION_DEN(result) == 2, "div");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, initnd)(2, 4));
  CGRAPH_ASSERT(FRACTION_NUM(result) == 1 && FRACTION_DEN(result) == 2, "fmt");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(fraction1, fraction1), "eq reflexive");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(fraction1, fraction2), "eq distinct");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(fraction1, fraction2) == CGRAPH_FALSE,
                "gt");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(fraction2, fraction1), "gt reversed");

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, fraction1);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
