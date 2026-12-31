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
  cgraph_bool_t error = CGRAPH_TRUE;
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
  CGRAPH_ASSERT(FUNCTION(NAME, iszero)((TYPE)0), "iszero");
  CGRAPH_ASSERT(FUNCTION(NAME, isone)((TYPE)1), "isone");
  CGRAPH_ASSERT(FUNCTION(NAME, min)() == MIN, "min");
  CGRAPH_ASSERT(FUNCTION(NAME, max)() == MAX, "max");
  CGRAPH_ASSERT(FUNCTION(NAME, isodd)((TYPE)-3), "isodd negative");
  CGRAPH_ASSERT(!FUNCTION(NAME, isodd)((TYPE)4), "isodd false");
  CGRAPH_ASSERT(FUNCTION(NAME, iseven)((TYPE)-4), "iseven negative");
  CGRAPH_ASSERT(!FUNCTION(NAME, iseven)((TYPE)3), "iseven false");
  CGRAPH_ASSERT(FUNCTION(NAME, ispos)((TYPE)3), "ispos");
  CGRAPH_ASSERT(FUNCTION(NAME, isneg)((TYPE)-3), "isneg");
  CGRAPH_ASSERT(!FUNCTION(NAME, isneg)((TYPE)3), "isneg false");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)((TYPE)5, (TYPE)6), "eq false");
  CGRAPH_ASSERT(FUNCTION(NAME, ne)((TYPE)5, (TYPE)6), "ne");
  CGRAPH_ASSERT(!FUNCTION(NAME, ne)((TYPE)5, (TYPE)5), "ne false");
  CGRAPH_ASSERT(FUNCTION(NAME, ge)((TYPE)5, (TYPE)5), "ge");
  CGRAPH_ASSERT(FUNCTION(NAME, lt)((TYPE)4, (TYPE)5), "lt");
  CGRAPH_ASSERT(FUNCTION(NAME, le)((TYPE)5, (TYPE)5), "le");
  CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)13, (TYPE)5) == (TYPE)3, "mod");
  CGRAPH_ASSERT(FUNCTION(NAME, mod2)((TYPE)13, (TYPE)2) == (TYPE)1, "mod2");
  CGRAPH_ASSERT(FUNCTION(NAME, gcd)((TYPE)12, (TYPE)18) == (TYPE)6, "gcd");
  CGRAPH_ASSERT(FUNCTION(NAME, lcm)((TYPE)4, (TYPE)6) == (TYPE)12, "lcm");
  CGRAPH_ASSERT(FUNCTION(NAME, ceil2x)((TYPE)7, (TYPE)3) == (TYPE)3,
                "ceil2x");
  CGRAPH_ASSERT(FUNCTION(NAME, floor2x)((TYPE)7, (TYPE)3) == (TYPE)2,
                "floor2x");
  CGRAPH_ASSERT(FUNCTION(NAME, mean)((TYPE)4, (TYPE)6) == (TYPE)5, "mean");
  CGRAPH_ASSERT(FUNCTION(NAME, hmean)((TYPE)4, (TYPE)4) == (TYPE)2, "hmean");
  CGRAPH_ASSERT(FUNCTION(NAME, pow2)((TYPE)4) == (TYPE)16, "pow2");
  CGRAPH_ASSERT(FUNCTION(NAME, pow3)((TYPE)2) == (TYPE)8, "pow3");
  CGRAPH_ASSERT(FUNCTION(NAME, abs)((TYPE)-5) == (TYPE)5, "abs");
  CGRAPH_ASSERT(FUNCTION(NAME, abssub)((TYPE)-5, (TYPE)3) == (TYPE)8,
                "abssub");
  CGRAPH_ASSERT(FUNCTION(NAME, sqrt)((TYPE)16) == (TYPE)4, "sqrt");
  CGRAPH_ASSERT(FUNCTION(NAME, cube)((TYPE)27) == (TYPE)3, "cube");
  CGRAPH_ASSERT(FUNCTION(NAME, cube_s)((TYPE)-27) == (TYPE)-3, "cube_s");
  CGRAPH_ASSERT(FUNCTION(NAME, inrange)((TYPE)1, (TYPE)5, (TYPE)3),
                "inrange");
  CGRAPH_ASSERT(!FUNCTION(NAME, inrange)((TYPE)1, (TYPE)5, (TYPE)5),
                "inrange end exclusive");
  CGRAPH_ASSERT(FUNCTION(NAME, in2ranges)((TYPE)1, (TYPE)5, (TYPE)3,
                                          (TYPE)7, (TYPE)4),
                "in2ranges");
  CGRAPH_ASSERT(FUNCTION(NAME, check)((TYPE)120), "check");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)((TYPE)120) ==
                    FUNCTION(NAME, hash)((TYPE)120),
                "hash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)((TYPE)120) !=
                    FUNCTION(NAME, hash)((TYPE)121),
                "hash distinct");
  CGRAPH_ASSERT(0 == strcmp(FUNCTION(NAME, encode)((TYPE)-120), "-120"),
                "encode");
  CGRAPH_ASSERT(FUNCTION(NAME, decode)("-120", 4, &error) == (TYPE)-120 &&
                (CGRAPH_FALSE == error),
                "decode");

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, (TYPE)-120);
    FUNCTION(NAME, fprintln)(stdout, (TYPE)120);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
