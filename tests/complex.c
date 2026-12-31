#include <math.h>
#include <stdio.h>

#include "cgraph_complex.h"
#include "cgraph_file.h"
#include "cgraph_assert.h"

/**
 * @brief Test helper checking a complex value against expected components
 */
static int test_complex_close(const TYPE x, const double real,
                              const double imag) {
  return (fabs(COMPLEX_REAL(x) - real) < 1e-9) &&
         (fabs(COMPLEX_IMAG(x) - imag) < 1e-9);
}

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("complex");
  TYPE complex1 = FUNCTION(NAME, initri)(1.0, 2.0);
  TYPE complex2 = FUNCTION(NAME, ones)();
  TYPE complex3 = FUNCTION(NAME, rand)();
  TYPE result;
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(fabs(COMPLEX_REAL(complex1) - 1.0) < 1e-12, "initri real");
  CGRAPH_ASSERT(fabs(COMPLEX_IMAG(complex1) - 2.0) < 1e-12, "initri imag");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(complex1, complex1), "eq reflexive");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(complex1, complex2), "eq distinct");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(complex3, complex3), "random eq reflexive");

  result = FUNCTION(NAME, add)(complex1, complex2);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result) - 2.0) < 1e-12 &&
                fabs(COMPLEX_IMAG(result) - 3.0) < 1e-12,
                "add");
  result = FUNCTION(NAME, sub)(complex1, complex2);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result)) < 1e-12 &&
                fabs(COMPLEX_IMAG(result) - 1.0) < 1e-12,
                "sub");
  result = FUNCTION(NAME, mul)(complex1, complex2);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result) + 1.0) < 1e-12 &&
                fabs(COMPLEX_IMAG(result) - 3.0) < 1e-12,
                "mul");
  result = FUNCTION(NAME, div)(complex1, complex2);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result) - 1.5) < 1e-12 &&
                fabs(COMPLEX_IMAG(result) - 0.5) < 1e-12,
                "div");
  result = FUNCTION(NAME, sqrt)(complex1);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result) - 1.272019650) < 1e-6 &&
                fabs(COMPLEX_IMAG(result) - 0.786151378) < 1e-6,
                "sqrt");
  result = FUNCTION(NAME, mul)(result, result);
  CGRAPH_ASSERT(fabs(COMPLEX_REAL(result) - 1.0) < 1e-6 &&
                fabs(COMPLEX_IMAG(result) - 2.0) < 1e-6,
                "sqrt squared");

  /* initialization helpers and predicates */
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initr)(3.0), 3.0, 0.0),
                "initr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initi)(4.0), 0.0, 4.0),
                "initi");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initm)(3.0), 3.0, 0.0),
                "initm");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, inita)(0.0), 1.0, 0.0),
                "inita zero");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initma)(2.0, 0.0), 2.0,
                                   0.0),
                "initma");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initcri)(complex1), 1.0,
                                   2.0),
                "initcri");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initcr)(complex1), 1.0,
                                   0.0),
                "initcr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, initci)(complex1), 0.0,
                                   2.0),
                "initci");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, unit)(4, 1), 0.0, 1.0),
                "unit");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, unit_inv)(4, 1), 0.0, -1.0),
                "unit_inv");
  CGRAPH_ASSERT(FUNCTION(NAME, isreal)(FUNCTION(NAME, initr)(1.0)),
                "isreal");
  CGRAPH_ASSERT(!FUNCTION(NAME, isreal)(complex1), "isreal false");
  CGRAPH_ASSERT(FUNCTION(NAME, isimag)(FUNCTION(NAME, initi)(1.0)),
                "isimag");
  CGRAPH_ASSERT(!FUNCTION(NAME, isimag)(complex1), "isimag false");
  CGRAPH_ASSERT(FUNCTION(NAME, isreal)(FUNCTION(NAME, initri)(1.0, 0.0)),
                "isreal zero imag");

  /* component accessors, magnitude, and angle */
  CGRAPH_ASSERT((FUNCTION(NAME, real)(complex1) == 1.0) &&
                (FUNCTION(NAME, imag)(complex1) == 2.0),
                "real and imag");
  CGRAPH_ASSERT(FUNCTION(NAME, mag2)(complex1) == 5.0, "mag2");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, mag)(complex1) - sqrt(5.0)) < 1e-9,
                "mag");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, mag_inv)(complex1) -
                     (1.0 / sqrt(5.0))) < 1e-9,
                "mag_inv");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, mag2_inv)(complex1) - 0.2) < 1e-9,
                "mag2_inv");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, fabs)(complex1) - sqrt(5.0)) < 1e-9,
                "fabs");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, angle)(complex1) - atan2(2.0, 1.0)) <
                    1e-9,
                "angle");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, inagl)(complex1, complex1)) < 1e-9,
                "inagl");
  CGRAPH_ASSERT(fabs(FUNCTION(NAME, dist)(complex1, complex2) - 1.0) < 1e-9,
                "dist");
  CGRAPH_ASSERT((FUNCTION(NAME, dmin)(complex1) == 1.0) &&
                (FUNCTION(NAME, dmax)(complex1) == 2.0) &&
                (FUNCTION(NAME, dsum)(complex1) == 3.0),
                "dmin/dmax/dsum");
  CGRAPH_ASSERT(test_complex_close(
                    FUNCTION(NAME, std)(complex1), 1.0 / sqrt(5.0),
                    2.0 / sqrt(5.0)),
                "std");

  /* conjugate, inverse, powers, and imaginary-unit products */
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, conj)(complex1), 1.0, -2.0),
                "conj");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, iconj)(complex1), -1.0, 2.0),
                "iconj");
  result = FUNCTION(NAME, inv)(complex1);
  CGRAPH_ASSERT(test_complex_close(result, 0.2, -0.4), "inv");
  result = FUNCTION(NAME, mul)(complex1, result);
  CGRAPH_ASSERT(test_complex_close(result, 1.0, 0.0), "x * inv(x)");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, pow2)(complex1), -3.0, 4.0),
                "pow2");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, pow3)(complex1), -11.0,
                                   -2.0),
                "pow3");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, mul1i)(complex1), -2.0, 1.0),
                "mul1i");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, mul2i)(complex1), -1.0,
                                   -2.0),
                "mul2i");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, mul3i)(complex1), 2.0, -1.0),
                "mul3i");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, mul4i)(complex1), 1.0, 2.0),
                "mul4i");

  /* scalar arithmetic */
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, addr)(complex1, 1.0), 2.0,
                                   2.0),
                "addr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, subr)(complex1, 1.0), 0.0,
                                   2.0),
                "subr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, mulr)(complex1, 2.0), 2.0,
                                   4.0),
                "mulr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, divr)(complex1, 2.0), 0.5,
                                   1.0),
                "divr");
  CGRAPH_ASSERT(test_complex_close(FUNCTION(NAME, addi)(complex1, 1.0), 1.0,
                                   3.0),
                "addi");

  /* magnitude comparisons */
  CGRAPH_ASSERT(FUNCTION(NAME, mgt)(complex1, complex2), "mgt");
  CGRAPH_ASSERT(!FUNCTION(NAME, mgt)(complex1, complex1), "mgt reflexive");
  CGRAPH_ASSERT(FUNCTION(NAME, mge)(complex1, complex1), "mge reflexive");
  CGRAPH_ASSERT(FUNCTION(NAME, mlt)(complex2, complex1), "mlt");
  CGRAPH_ASSERT(FUNCTION(NAME, mle)(complex2, complex1), "mle");

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, complex1);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
