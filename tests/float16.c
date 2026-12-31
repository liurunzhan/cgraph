#include <stdio.h>

#include "cgraph_base.h"

#include "cgraph_float16.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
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

  {
    TYPE two = FUNCTION(NAME, add)(one, one);
    CGRAPH_ASSERT(two == (TYPE)0x4000, "add 1+1 == 2");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(one, one) == zero, "sub 1-1 == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(zero, one) == (TYPE)0xBC00,
                  "sub 0-1 == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(one, FUNCTION(NAME, opp)(one)) == zero,
                  "1 + -1 == +0");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(one, (TYPE)0x3400) == (TYPE)0x3D00,
                  "1 + 0.25 == 1.25");
    CGRAPH_ASSERT(FUNCTION(NAME, sub)(one, (TYPE)0x3400) == (TYPE)0x3A00,
                  "1 - 0.25 == 0.75");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(one, one) == one, "mul 1*1 == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(two, two) == (TYPE)0x4400,
                  "mul 2*2 == 4");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(FUNCTION(NAME, opp)(one), one) ==
                      (TYPE)0xBC00,
                  "mul -1*1 == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)((TYPE)0x3E00, (TYPE)0x3E00) ==
                      (TYPE)0x4080,
                  "mul 1.5*1.5 == 2.25");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(two, two) == one, "div 2/2 == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, zero) == (TYPE)0x7C00,
                  "div 1/0 == +inf");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(zero, zero) == (TYPE)0x7FFF,
                  "div 0/0 == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, (TYPE)0x4200) == (TYPE)0x3555,
                  "div 1/3 == 0.3333");
  }

  {
    /* transcendental functions computed in double, rounded to binary16 */
    TYPE two = FUNCTION(NAME, add)(one, one);
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(one) == (TYPE)0x3ABB, "sin(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, cos)(one) == (TYPE)0x3853, "cos(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, tan)(one) == (TYPE)0x3E3B, "tan(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, atan)(one) == (TYPE)0x3A48, "atan(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(one) == (TYPE)0x4170, "exp(1)");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(FUNCTION(NAME, opp)(one)) ==
                      (TYPE)0x35E3,
                  "exp(-1)");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(two) == (TYPE)0x398C, "log(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(one) == zero, "log(1) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, log2)(two) == one, "log2(2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, log10)(two) == (TYPE)0x34D1, "log10(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(two) == (TYPE)0x3DA8, "sqrt(2)");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)((TYPE)0x4400) == two, "sqrt(4) == 2");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x4200, two) == one,
                  "mod(3,2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)(FUNCTION(NAME, opp)((TYPE)0x4200),
                                      two) == FUNCTION(NAME, opp)(one),
                  "mod(-3,2) == -1");
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(FUNCTION(NAME, opp)((TYPE)0x3C00)) ==
                      (TYPE)0xBABB,
                  "sin(-1)");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(one) == 1.0, "tof64(1) == 1.0");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(0.5) == (TYPE)0x3800,
                  "initf64(0.5)");
  }

  {
    /* boundary scenarios: special values, domain, overflow and ties */
    TYPE two = FUNCTION(NAME, add)(one, one);
    TYPE inf = (TYPE)0x7C00;
    TYPE ninf = (TYPE)0xFC00;
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(zero) == zero, "sin(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, cos)(zero) == one, "cos(0) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, tan)(zero) == zero, "tan(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, atan)(zero) == zero, "atan(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(zero) == one, "exp(0) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(one) == zero, "log(1) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(zero) == zero, "sqrt(0) == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(zero) == ninf, "log(0) == -inf");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(FUNCTION(NAME, opp)(one)) ==
                      (TYPE)0x7FFF,
                  "log(-1) == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, sqrt)(FUNCTION(NAME, opp)(one)) ==
                      (TYPE)0x7FFF,
                  "sqrt(-1) == nan");
    /* overflow and underflow */
    CGRAPH_ASSERT(FUNCTION(NAME, exp)((TYPE)0x4D00) == inf,
                  "exp(20) overflows");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)((TYPE)0xCD00) == zero,
                  "exp(-20) flushes to zero");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, (TYPE)0x7800) == zero,
                  "1/32768 flushes to zero");
    /* infinities */
    CGRAPH_ASSERT(FUNCTION(NAME, add)(inf, one) == inf, "inf + 1 == inf");
    CGRAPH_ASSERT(FUNCTION(NAME, add)(inf, ninf) == (TYPE)0x7FFF,
                  "inf + -inf == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, mul)(inf, zero) == (TYPE)0x7FFF,
                  "inf * 0 == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, div)(one, inf) == zero, "1/inf == 0");
    CGRAPH_ASSERT(FUNCTION(NAME, sin)(inf) == (TYPE)0x7FFF,
                  "sin(inf) == nan");
    CGRAPH_ASSERT(FUNCTION(NAME, log)(inf) == inf, "log(inf) == inf");
    CGRAPH_ASSERT(FUNCTION(NAME, exp)(ninf) == zero, "exp(-inf) == 0");
    /* mod boundaries */
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x4200, two) == one,
                  "mod(3,2) == 1");
    CGRAPH_ASSERT(FUNCTION(NAME, mod)((TYPE)0x4200, zero) == (TYPE)0x7FFF,
                  "mod(x,0) == nan");
    /* round-to-nearest-even ties via initf64 */
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(1.00048828125) == one,
                  "tie rounds to even (1 + 2^-11)");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(1.000732421875) == (TYPE)0x3C01,
                  "above tie rounds up");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(-0.5) == (TYPE)0xB800,
                  "initf64(-0.5)");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(65520.0) == inf,
                  "initf64 overflow");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(1.0e-10) == zero,
                  "initf64 subnormal flush");
    CGRAPH_ASSERT(FUNCTION(NAME, initf64)(3.0) == (TYPE)0x4200,
                  "initf64(3)");
    /* tof64 round trips */
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(two) == 2.0, "tof64(2) == 2.0");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)((TYPE)0x3C01) == 1.0009765625,
                  "tof64(1 + 2^-10)");
    CGRAPH_ASSERT(FUNCTION(NAME, tof64)(ninf) < -1.0e300, "tof64(-inf)");
  }

  {
    /* special-value classification, absolute value, and rounding */
    TYPE inf = (TYPE)0x7C00;
    TYPE ninf = (TYPE)0xFC00;
    TYPE nan = (TYPE)0x7FFF;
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
    CGRAPH_ASSERT(FUNCTION(NAME, floor)((TYPE)0x3E00) == one, "floor 1.5");
    CGRAPH_ASSERT(FUNCTION(NAME, ceil)((TYPE)0x3E00) == (TYPE)0x4000,
                  "ceil 1.5");
  }

  return CGRAPH_ASSERT_SUMMARY();
}
