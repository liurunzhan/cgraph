#include <stdio.h>
#include <string.h>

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
  TYPE part;
  TYPE other;
  cgraph_char_t buf[64];
  cgraph_char_t *encoded;
  cgraph_bool_t error = CGRAPH_TRUE;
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

  /* constructors and normalization */
  result = FUNCTION(NAME, initn)(3);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 1),
                "initn");
  result = FUNCTION(NAME, initd)(4);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 4),
                "initd");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, initnd)(2, -4));
  CGRAPH_ASSERT((FRACTION_NUM(result) == -1) && (FRACTION_DEN(result) == 2),
                "fmt negative denominator");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, initnd)(-1, -2));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 2),
                "fmt double negative");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, initnd)(-3, 6));
  CGRAPH_ASSERT((FRACTION_NUM(result) == -1) && (FRACTION_DEN(result) == 2),
                "fmt negative numerator");
  result = FUNCTION(NAME, initf64)(0.5);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 2),
                "initf64 half");
  result = FUNCTION(NAME, initf32)(1.5f);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "initf32 three halves");
  result = FUNCTION(NAME, initf64)(-2.5);
  CGRAPH_ASSERT((FRACTION_NUM(result) == -5) && (FRACTION_DEN(result) == 2),
                "initf64 negative");
  CGRAPH_ASSERT(FUNCTION(NAME, zero)().data[0] == 0 &&
                FUNCTION(NAME, zero)().data[1] == 1,
                "zero");
  CGRAPH_ASSERT(FUNCTION(NAME, one)().data[0] == 1 &&
                FUNCTION(NAME, one)().data[1] == 1,
                "one");
  CGRAPH_ASSERT(FUNCTION(NAME, check)(fraction1), "check valid");
  CGRAPH_ASSERT(!FUNCTION(NAME, check)(FUNCTION(NAME, initnd)(1, 0)),
                "check zero denominator");

  /* predicates */
  CGRAPH_ASSERT(FUNCTION(NAME, iszero)(FUNCTION(NAME, zero)()), "iszero");
  CGRAPH_ASSERT(FUNCTION(NAME, isone)(FUNCTION(NAME, one)()), "isone");
  CGRAPH_ASSERT(FUNCTION(NAME, isint)(FUNCTION(NAME, initn)(3)), "isint");
  CGRAPH_ASSERT(!FUNCTION(NAME, isint)(fraction1), "isint false");
  CGRAPH_ASSERT(FUNCTION(NAME, isodd)(FUNCTION(NAME, initn)(3)), "isodd");
  CGRAPH_ASSERT(!FUNCTION(NAME, isodd)(FUNCTION(NAME, initn)(4)),
                "isodd false");
  CGRAPH_ASSERT(FUNCTION(NAME, iseven)(FUNCTION(NAME, initn)(4)), "iseven");
  CGRAPH_ASSERT(!FUNCTION(NAME, iseven)(fraction1), "iseven half");
  CGRAPH_ASSERT(0 == FUNCTION(NAME, signbit)(FUNCTION(NAME, zero)()),
                "signbit zero");
  CGRAPH_ASSERT(FUNCTION(NAME, ispow2)(fraction1), "ispow2 half");
  CGRAPH_ASSERT(!FUNCTION(NAME, ispow2)(FUNCTION(NAME, initnd)(3, 2)),
                "ispow2 false");
  CGRAPH_ASSERT(FUNCTION(NAME, isnan)(
                    FUNCTION(NAME, initnd)(0, 0)),
                "isnan");
  CGRAPH_ASSERT(FUNCTION(NAME, isinf)(FUNCTION(NAME, initnd)(1, 0)),
                "isinf");
  CGRAPH_ASSERT(FUNCTION(NAME, ispinf)(FUNCTION(NAME, initnd)(1, 0)),
                "ispinf");
  CGRAPH_ASSERT(FUNCTION(NAME, isninf)(FUNCTION(NAME, initnd)(-1, 0)),
                "isninf");
  CGRAPH_ASSERT(!FUNCTION(NAME, isinf)(fraction1), "isinf false");

  /* ordering */
  other = FUNCTION(NAME, fmt)(FUNCTION(NAME, initnd)(2, 4));
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(fraction1, other), "eq normalized");
  CGRAPH_ASSERT(FUNCTION(NAME, ne)(fraction1, fraction2), "ne");
  CGRAPH_ASSERT(!FUNCTION(NAME, ne)(fraction1, other), "ne false");
  CGRAPH_ASSERT(FUNCTION(NAME, lt)(fraction1, fraction2), "lt");
  CGRAPH_ASSERT(FUNCTION(NAME, le)(fraction1, other), "le equal");
  CGRAPH_ASSERT(FUNCTION(NAME, ge)(fraction2, fraction1), "ge");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(FUNCTION(NAME, initnd)(2, 3),
                                   fraction1),
                "gt two thirds");

  /* arithmetic with different denominators */
  result = FUNCTION(NAME, add)(fraction1,
                               FUNCTION(NAME, initnd)(1, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 5) && (FRACTION_DEN(result) == 6),
                "add unlike");
  result = FUNCTION(NAME, sub)(fraction1,
                               FUNCTION(NAME, initnd)(1, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 6),
                "sub unlike");
  result = FUNCTION(NAME, mul)(fraction1,
                               FUNCTION(NAME, initnd)(2, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 3),
                "mul unlike");
  result = FUNCTION(NAME, div)(fraction1,
                               FUNCTION(NAME, initnd)(1, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "div unlike");
  result = FUNCTION(NAME, mean)(fraction1,
                                FUNCTION(NAME, initnd)(1, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 5) && (FRACTION_DEN(result) == 12),
                "mean");
  result = FUNCTION(NAME, hmean)(fraction1,
                                 FUNCTION(NAME, initnd)(1, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 5),
                "hmean");
  result = FUNCTION(NAME, opp)(fraction1);
  CGRAPH_ASSERT((FRACTION_NUM(result) == -1) && (FRACTION_DEN(result) == 2),
                "opp");
  result = FUNCTION(NAME, abs)(FUNCTION(NAME, initnd)(-1, 2));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 2),
                "abs");
  result = FUNCTION(NAME, inv)(FUNCTION(NAME, initnd)(2, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "inv");
  result = FUNCTION(NAME, rev)(FUNCTION(NAME, initnd)(2, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "rev");
  result = FUNCTION(NAME, pow2)(FUNCTION(NAME, initnd)(2, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 4) && (FRACTION_DEN(result) == 9),
                "pow2");
  result = FUNCTION(NAME, pow3)(FUNCTION(NAME, initnd)(2, 3));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 8) && (FRACTION_DEN(result) == 27),
                "pow3");
  CGRAPH_ASSERT(FUNCTION(NAME, fabs)(FUNCTION(NAME, initnd)(-6, 3)) == 2,
                "fabs");
  CGRAPH_ASSERT(FUNCTION(NAME, dmin)(FUNCTION(NAME, initnd)(3, 4)) == 3,
                "dmin");
  CGRAPH_ASSERT(FUNCTION(NAME, dmax)(FUNCTION(NAME, initnd)(3, 4)) == 4,
                "dmax");
  CGRAPH_ASSERT(FUNCTION(NAME, dsum)(FUNCTION(NAME, initnd)(3, 4)) == 7,
                "dsum");
  CGRAPH_ASSERT(FUNCTION(NAME, dgcd)(FUNCTION(NAME, initnd)(6, 8)) == 2,
                "dgcd");
  CGRAPH_ASSERT(FUNCTION(NAME, dlcm)(FUNCTION(NAME, initnd)(6, 8)) == 24,
                "dlcm");

  /* scalar helpers and decomposition */
  result = FUNCTION(NAME, addn)(fraction1, 1);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "addn");
  result = FUNCTION(NAME, subn)(fraction1, 1);
  CGRAPH_ASSERT((FRACTION_NUM(result) == -1) && (FRACTION_DEN(result) == 2),
                "subn");
  result = FUNCTION(NAME, muln)(fraction1, 3);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 2),
                "muln");
  result = FUNCTION(NAME, divn)(fraction1, 2);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 4),
                "divn");
  result = FUNCTION(NAME, unit)(3);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 1),
                "unit");
  result = FUNCTION(NAME, unit_inv)(4);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 4),
                "unit_inv");
  result = FUNCTION(NAME, ldexp)(fraction1, 3);
  CGRAPH_ASSERT(4.0 == FRACTION_VALUE(result), "ldexp");
  result = FUNCTION(NAME, modf)(FUNCTION(NAME, initnd)(7, 3), &part);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 1) && (FRACTION_DEN(result) == 3) &&
                (FRACTION_NUM(part) == 2) && (FRACTION_DEN(part) == 1),
                "modf");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, ceil)(FUNCTION(NAME,
                                                             initnd)(7, 3)));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 1),
                "ceil");
  result = FUNCTION(NAME, fmt)(FUNCTION(NAME, floor)(FUNCTION(NAME,
                                                              initnd)(7, 3)));
  CGRAPH_ASSERT((FRACTION_NUM(result) == 2) && (FRACTION_DEN(result) == 1),
                "floor");

  /* formatting, encoding, decoding, and hashing */
  CGRAPH_ASSERT(FUNCTION(NAME, snprint)(buf, sizeof(buf), fraction1) > 0 &&
                0 == strcmp(buf, "1/2"),
                "snprint");
  encoded = FUNCTION(NAME, encode)(fraction1);
  CGRAPH_ASSERT(NULL != encoded && 0 == strcmp(encoded, "1/2"), "encode");
  result = FUNCTION(NAME, decode)("3/4", 3, &error);
  CGRAPH_ASSERT((FRACTION_NUM(result) == 3) && (FRACTION_DEN(result) == 4) &&
                (CGRAPH_FALSE == error),
                "decode");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)(fraction1) ==
                    FUNCTION(NAME, hash)(other),
                "hash equal values");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)(fraction1) !=
                    FUNCTION(NAME, hash)(fraction2),
                "hash distinct values");

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, fraction1);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
