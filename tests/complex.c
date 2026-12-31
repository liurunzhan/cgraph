#include <math.h>
#include <stdio.h>

#include "cgraph_complex.h"
#include "cgraph_file.h"
#include "cgraph_assert.h"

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

  if (CGRAPH_ASSERT_PASSED()) {
    FUNCTION(NAME, fprintln)(stdout, complex1);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
