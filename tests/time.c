#include <stdio.h>
#include <string.h>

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
  TYPE zero0v = FUNCTION(NAME, zero0)();
  TYPE one0v = FUNCTION(NAME, init0)(1, 0);
  cgraph_char_t buf[64];
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(FUNCTION(NAME, check)(current), "localtime1 is valid");
  CGRAPH_ASSERT(FUNCTION(NAME, check1)(first), "init1 is valid");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(first, first), "eq reflexive");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(first, second), "eq distinguishes seconds");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(second, first), "gt orders seconds");
  CGRAPH_ASSERT(!FUNCTION(NAME, gt)(first, second), "gt is asymmetric");
  CGRAPH_ASSERT(FUNCTION(NAME, ge)(first, first), "ge equal");
  CGRAPH_ASSERT(FUNCTION(NAME, le)(first, first), "le equal");
  CGRAPH_ASSERT(FUNCTION(NAME, ne)(first, second), "ne distinct");
  CGRAPH_ASSERT(!FUNCTION(NAME, ne)(first, first), "ne equal");
  CGRAPH_ASSERT(FUNCTION(NAME, check1)(first), "check1 valid");
  CGRAPH_ASSERT((TIME_YEAR(first) == 2026) && (TIME_MONTH(first) == 1) &&
                (TIME_DAY(first) == 2) && (TIME_HOUR(first) == 3) &&
                (TIME_MINUTE(first) == 4) && (TIME_SECOND(first) == 5),
                "init1 fields");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(FUNCTION(NAME, add1i)(first, 1), second),
                "add1i");
  CGRAPH_ASSERT(FUNCTION(NAME, snprint1)(buf, sizeof(buf), first) > 0 &&
                0 == strcmp(buf, "2026-1-2 3:4:5"),
                "snprint1");
  CGRAPH_ASSERT(TIME_ISTYPE0(zero0v) && FUNCTION(NAME, iszero0)(zero0v),
                "zero0");
  CGRAPH_ASSERT(TIME_ISTYPE0(one0v) && (TIME_VALUE0(one0v) == 1) &&
                (TIME_VALUE1(one0v) == 0) && FUNCTION(NAME, isone0)(one0v),
                "one0");
  CGRAPH_ASSERT(FUNCTION(NAME, eq0)(one0v, one0v), "eq0");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq0)(zero0v, one0v), "eq0 false");
  CGRAPH_ASSERT(FUNCTION(NAME, ne0)(zero0v, one0v), "ne0");
  CGRAPH_ASSERT(FUNCTION(NAME, gr0)(one0v, zero0v), "gr0");
  CGRAPH_ASSERT(FUNCTION(NAME, ge0)(one0v, one0v), "ge0");
  CGRAPH_ASSERT(FUNCTION(NAME, ls0)(zero0v, one0v), "ls0");
  CGRAPH_ASSERT(FUNCTION(NAME, le0)(zero0v, zero0v), "le0");
  CGRAPH_ASSERT(FUNCTION(NAME, check0)(zero0v), "check0");
  CGRAPH_ASSERT(FUNCTION(NAME, eq0)(FUNCTION(NAME, add0i)(one0v, 1),
                                    FUNCTION(NAME, init0)(2, 0)),
                "add0i");
  CGRAPH_ASSERT(FUNCTION(NAME, isone1)(FUNCTION(NAME, one1)()), "one1");
  CGRAPH_ASSERT(FUNCTION(NAME, iszero1)(FUNCTION(NAME, zero1)()), "zero1");

  FUNCTION(NAME, details)();
  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln1)(stdout, current);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
