#include <string.h>
#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_int128.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("int128");
  cgraph_char_t buf[64];
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(FUNCTION(NAME, zero)() == 0, "zero");
  CGRAPH_ASSERT(FUNCTION(NAME, one)() == 1, "one");
  CGRAPH_ASSERT(FUNCTION(NAME, add)((TYPE)120, (TYPE)3) == (TYPE)123, "add");
  CGRAPH_ASSERT(FUNCTION(NAME, sub)((TYPE)120, (TYPE)3) == (TYPE)117, "sub");
  CGRAPH_ASSERT(FUNCTION(NAME, mul)((TYPE)12, (TYPE)10) == (TYPE)120, "mul");
  CGRAPH_ASSERT(FUNCTION(NAME, div)((TYPE)120, (TYPE)3) == (TYPE)40, "div");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)((TYPE)-120, (TYPE)-120), "eq");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)((TYPE)120, (TYPE)-120), "gt");
  CGRAPH_ASSERT((0 < FUNCTION(NAME, snprint)(buf, sizeof(buf), (TYPE)-120)) &&
                (0 == strcmp(buf, "-120")),
                "snprint negative");

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, (TYPE)-120);
    FUNCTION(NAME, fprintln)(stdout, (TYPE)120);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
