#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_float8.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("float8");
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

  {
    TYPE two = FUNCTION(NAME, add)(one, one);
    CGRAPH_ASSERT(two == (TYPE)0x60, "add 1+1 == 2");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(one, one) == zero, "sub 1-1 == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(zero, one) == (TYPE)0xD0,
                  "sub 0-1 == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(one, FUNCTION(NAME, opp)(one)) == zero,
                  "1 + -1 == +0");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(one, (TYPE)0x30) == (TYPE)0x54,
                  "1 + 0.25 == 1.25");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(one, (TYPE)0x30) == (TYPE)0x48,
                  "1 - 0.25 == 0.75");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(one, one) == one, "mul 1*1 == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(two, two) == (TYPE)0x70,
                  "mul 2*2 == 4 overflows to inf");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(FUNCTION(NAME, opp)(one), one) ==
                      (TYPE)0xD0,
                  "mul -1*1 == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(two, two) == one, "div 2/2 == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, zero) == (TYPE)0x70,
                  "div 1/0 == +inf");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(zero, zero) == (TYPE)0x7F,
                  "div 0/0 == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, two) == (TYPE)0x40,
                  "div 1/2 == 0.5");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, (TYPE)0x68) == (TYPE)0x35,
                  "div 1/3 == 0.3333");
  }

  {
    /* transcendental functions computed in double, rounded to float8 */
    TYPE two = FUNCTION(NAME, add)(one, one);
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(one) == (TYPE)0x4B, "sin(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, cos)(one) == (TYPE)0x41, "cos(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, tan)(one) == (TYPE)0x59, "tan(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, atan)(one) == (TYPE)0x49, "atan(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(one) == (TYPE)0x66, "exp(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(FUNCTION(NAME, opp)(one)) == (TYPE)0x38,
                  "exp(-1)");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(two) == (TYPE)0x46, "log(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(one) == zero, "log(1) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, log2)(two) == one, "log2(2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, log10)(two) == (TYPE)0x33, "log10(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(two) == (TYPE)0x57, "sqrt(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x68, two) == one,
                  "mod(3,2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)(FUNCTION(NAME, opp)((TYPE)0x68), two) ==
                      FUNCTION(NAME, opp)(one),
                  "mod(-3,2) == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(one) == 1.0, "tof64(1) == 1.0");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(0.5) == (TYPE)0x40,
                  "initf64(0.5)");
  }

  {
    /* boundary scenarios: special values, domain, overflow and ties */
    TYPE two = FUNCTION(NAME, add)(one, one);
    TYPE inf = (TYPE)0x70;
    TYPE ninf = (TYPE)0xF0;
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(zero) == zero, "sin(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, cos)(zero) == one, "cos(0) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, tan)(zero) == zero, "tan(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, atan)(zero) == zero, "atan(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(zero) == one, "exp(0) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(one) == zero, "log(1) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(zero) == zero, "sqrt(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(zero) == ninf, "log(0) == -inf");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(FUNCTION(NAME, opp)(one)) == (TYPE)0x7F,
                  "log(-1) == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(FUNCTION(NAME, opp)(one)) == (TYPE)0x7F,
                  "sqrt(-1) == nan");
    /* overflow and underflow */
    CGRAPH_ASSERT(FUNCTION(NAME, exp)((TYPE)0x58) == inf,
                  "exp(1.5) overflows");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)((TYPE)0xD8) == (TYPE)0x2D,
                  "exp(-1.5) == 0.223");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)((TYPE)0xE0) == (TYPE)0x21,
                  "exp(-2) == 0.135");
    CGRAPH_ASSERT(FUNCTION(NAME, div)((TYPE)0x10, two) == zero,
                  "min normal / 2 flushes to zero");
    /* infinities */
    CGRAPH_ASSERT(FUNCTION(NAME, add)(inf, one) == inf, "inf + 1 == inf");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(inf, ninf) == (TYPE)0x7F,
                  "inf + -inf == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(inf, zero) == (TYPE)0x7F,
                  "inf * 0 == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, inf) == zero, "1/inf == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(inf) == (TYPE)0x7F, "sin(inf) == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(inf) == inf, "log(inf) == inf");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(ninf) == zero, "exp(-inf) == 0");
    /* mod boundaries */
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x68, two) == one,
                  "mod(3,2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x68, zero) == (TYPE)0x7F,
                  "mod(x,0) == nan");
    /* round-to-nearest-even ties via initf64 */
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(1.03125) == one,
                  "tie rounds to even (1 + 2^-5)");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(1.046875) == (TYPE)0x51,
                  "above tie rounds up");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(-0.5) == (TYPE)0xC0,
                  "initf64(-0.5)");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(4.0) == inf, "initf64 overflow");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(0.03) == zero,
                  "initf64 subnormal flush");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(3.0) == (TYPE)0x68, "initf64(3)");
    /* tof64 round trips */
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(two) == 2.0, "tof64(2) == 2.0");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)((TYPE)0x51) == 1.0625,
                  "tof64(1.0625)");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(ninf) < -1.0e300, "tof64(-inf)");
  }

  {
    /* special-value classification, absolute value, and rounding */
    TYPE inf = (TYPE)0x70;
    TYPE ninf = (TYPE)0xF0;
    TYPE nan = (TYPE)0x7F;
    CGRAPH_ASSERT(FUNCTION(NAME, isnan)(nan), "isnan special");
    CGRAPH_ASSERT(!FUNCTION(NAME, isnan)(inf), "isnan inf false");
    CGRAPH_ASSERT(FUNCTION(NAME, isinf)(inf) && FUNCTION(NAME, isinf)(ninf),
                  "isinf special");
    CGRAPH_ASSERT(!FUNCTION(NAME, isinf)(nan), "isinf nan false");
    CGRAPH_ASSERT(FUNCTION(NAME, ispinf)(inf) &&
                      FUNCTION(NAME, isninf)(ninf),
                  "signed infinity predicates");
    CGRAPH_ASSERT(FUNCTION(NAME, abs)(FUNCTION(NAME, opp)(one)) == one,
                  "abs negative");
    CGRAPH_ASSERT(FUNCTION(NAME, floor)((TYPE)0x58) == one, "floor 1.5");
    CGRAPH_ASSERT(FUNCTION(NAME, ceil)((TYPE)0x58) == (TYPE)0x60,
                  "ceil 1.5");
  }

  return CGRAPH_ASSERT_SUMMARY();
}
