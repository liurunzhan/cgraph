#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_bignum.h"
#include "cgraph_assert.h"

/**
 * @brief Test helper checking text conversion
 */
static void test_text(const TYPE *value, const char *expected, const int line) {
  cgraph_char_t buf[256];
  cgraph_size_t len = FUNCTION(NAME, snprintn)(buf, sizeof(buf), value);
  CGRAPH_ASSERT_FMT((0 < len) && (0 == strcmp(buf, expected)),
                    "expected [%s], got [%s] (line %d)", expected,
                    (0 < len) ? buf : "", line);
}

#define TEST_BIGNUM(value, expected)                                           \
  test_text((value), (expected), __LINE__)

/**
 * @brief Test helper building a value from text
 */
static TYPE *from_text(const cgraph_char_t *text) {
  TYPE *value = FUNCTION(NAME, calloc)(DATA_ID, 32);
  return FUNCTION(NAME, initc)(value, text, cgraph_strlen(text));
}

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("bignum");
  TYPE *a = from_text("0.1");
  TYPE *b = from_text("0.2");
  TYPE *c = NULL;
  TYPE *out = FUNCTION(NAME, calloc)(DATA_ID, 128);
  cgraph_char_t buf[128];
  /** the leak baseline excludes the fixtures a/b/out kept for the whole test */
  CGRAPH_ASSERT_MEMBASE();
  (void)argc;
  (void)argv;
  CGRAPH_ASSERT(NULL != out, "out allocation");
  if (NULL == out) {
    return CGRAPH_ASSERT_RESULT();
  }

  TEST_BIGNUM(a, "0.1");
  TEST_BIGNUM(b, "0.2");
  {
    TYPE *t = from_text("1.5");
    CGRAPH_ASSERT((0 < FUNCTION(NAME, snprinte)(buf, sizeof(buf), t)) &&
                  0 == strcmp(buf, "1.5"),
                  "snprinte");
    CGRAPH_ASSERT(FUNCTION(NAME, check)(t), "check");
    CGRAPH_ASSERT(FUNCTION(NAME, hash)(t) == FUNCTION(NAME, hash)(t),
                  "hash deterministic");
    FUNCTION(NAME, free)(t);
  }
  out = FUNCTION(NAME, add)(a, b, out);
  TEST_BIGNUM(out, "0.3");
  out = FUNCTION(NAME, sub)(a, b, out);
  TEST_BIGNUM(out, "-0.1");
  out = FUNCTION(NAME, mul)(a, b, out);
  TEST_BIGNUM(out, "0.02");

  c = from_text("0.123456");
  out = FUNCTION(NAME, mul)(c, c, out);
  TEST_BIGNUM(out, "0.015241383936");
  FUNCTION(NAME, free)(c);

  c = from_text("-0.9");
  {
    TYPE *d = from_text("-230.0");
    out = FUNCTION(NAME, add)(c, d, out);
    TEST_BIGNUM(out, "-230.9");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);

  CGRAPH_ASSERT(FUNCTION(NAME, eq)(a, a), "eq reflexive");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(a, b), "eq distinct");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(b, a), "gt");

  c = from_text("1.5");
  c = FUNCTION(NAME, mul10)(c, 1);
  TEST_BIGNUM(c, "15.0");
  c = FUNCTION(NAME, div10)(c, 1);
  TEST_BIGNUM(c, "1.5");
  FUNCTION(NAME, free)(c);

  /* subtraction across different fractional lengths (sign mixing) */
  c = from_text("0.55");
  {
    TYPE *d = from_text("-0.5");
    out = FUNCTION(NAME, add)(c, d, out);
    TEST_BIGNUM(out, "0.05");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  c = from_text("0.5");
  {
    TYPE *d = from_text("-0.001");
    out = FUNCTION(NAME, add)(c, d, out);
    TEST_BIGNUM(out, "0.499");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  c = from_text("-0.01");
  {
    TYPE *d = from_text("0.5");
    out = FUNCTION(NAME, add)(c, d, out);
    TEST_BIGNUM(out, "0.49");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);

  /* division: by default the quotient follows the dividend's point */
  c = from_text("0.5");
  {
    TYPE *d = from_text("2.0");
    out = FUNCTION(NAME, div)(c, d, out);
    TEST_BIGNUM(out, "0.2");
    out = FUNCTION(NAME, idiv)(c, d, out);
    TEST_BIGNUM(out, "0.0");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT_MEMORY();
  c = from_text("0.5");
  {
    TYPE *d = from_text("3.0");
    out = FUNCTION(NAME, div)(c, d, out);
    TEST_BIGNUM(out, "0.1");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  c = from_text("100.0");
  {
    TYPE *d = from_text("7.0");
    out = FUNCTION(NAME, div)(c, d, out);
    TEST_BIGNUM(out, "14.0");
    out = FUNCTION(NAME, idiv)(c, d, out);
    TEST_BIGNUM(out, "14.0");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  c = from_text("-5.0");
  {
    TYPE *d = from_text("2.0");
    out = FUNCTION(NAME, idiv)(c, d, out);
    TEST_BIGNUM(out, "-2.0");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);

  /* modulo: sign follows the dividend */
  c = from_text("7.5");
  {
    TYPE *d = from_text("2.0");
    out = FUNCTION(NAME, mod)(c, d, out);
    TEST_BIGNUM(out, "1.5");
    FUNCTION(NAME, opp)(c);
    out = FUNCTION(NAME, mod)(c, d, out);
    TEST_BIGNUM(out, "-1.5");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT_MEMORY();
  c = from_text("0.5");
  {
    TYPE *d = from_text("0.2");
    out = FUNCTION(NAME, mod)(c, d, out);
    TEST_BIGNUM(out, "0.1");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);

  /* transcendental functions: by default the result follows x->point */
  c = from_text("0.5");
  out = FUNCTION(NAME, sin)(c, out);
  TEST_BIGNUM(out, "0.4");
  out = FUNCTION(NAME, cos)(c, out);
  TEST_BIGNUM(out, "0.8");
  out = FUNCTION(NAME, tan)(c, out);
  TEST_BIGNUM(out, "0.5");
  out = FUNCTION(NAME, atan)(c, out);
  TEST_BIGNUM(out, "0.4");
  out = FUNCTION(NAME, asin)(c, out);
  TEST_BIGNUM(out, "0.5");
  out = FUNCTION(NAME, acos)(c, out);
  TEST_BIGNUM(out, "1.0");
  out = FUNCTION(NAME, exp)(c, out);
  TEST_BIGNUM(out, "1.6");
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT_MEMORY();
  c = from_text("2.5");
  out = FUNCTION(NAME, log)(c, out);
  TEST_BIGNUM(out, "0.9");
  out = FUNCTION(NAME, log2)(c, out);
  TEST_BIGNUM(out, "1.3");
  out = FUNCTION(NAME, log10)(c, out);
  TEST_BIGNUM(out, "0.3");
  out = FUNCTION(NAME, sqrt)(c, out);
  TEST_BIGNUM(out, "1.5");
  FUNCTION(NAME, free)(c);

  /* explicit precision: setpoint fixes the fractional digits */
  FUNCTION(NAME, setpoint)(20);
  c = from_text("1.0");
  {
    TYPE *d = from_text("3.0");
    out = FUNCTION(NAME, div)(c, d, out);
    TEST_BIGNUM(out, "0.33333333333333333333");
    FUNCTION(NAME, free)(d);
  }
  FUNCTION(NAME, free)(c);
  c = from_text("1.0");
  out = FUNCTION(NAME, exp)(c, out);
  TEST_BIGNUM(out, "2.71828182845904523536");
  out = FUNCTION(NAME, sin)(c, out);
  TEST_BIGNUM(out, "0.84147098480789650665");
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT(20 == FUNCTION(NAME, getpoint)(), "getpoint reflects setting");
  FUNCTION(NAME, unsetpoint)();
  CGRAPH_ASSERT(0 == FUNCTION(NAME, getpoint)(), "unsetpoint restores auto");
  CGRAPH_ASSERT_MEMORY();
  c = from_text("0.5");
  out = FUNCTION(NAME, sin)(c, out);
  TEST_BIGNUM(out, "0.4");
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT_MEMORY();

  c = FUNCTION(NAME, pi)(10);
  TEST_BIGNUM(c, "3.1415926535");
  FUNCTION(NAME, free)(c);
  CGRAPH_ASSERT_MEMORY();

  /* boundary scenarios: zero, one, and exact identities */
  {
    TYPE *z = from_text("0.0");
    TYPE *one = from_text("1.0");
    /** z/one are fixtures of this block: exclude them from the baseline */
    CGRAPH_ASSERT_MEMBASE();
    out = FUNCTION(NAME, sin)(z, out);
    TEST_BIGNUM(out, "0.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, cos)(z, out);
    TEST_BIGNUM(out, "1.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, tan)(z, out);
    TEST_BIGNUM(out, "0.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, atan)(z, out);
    TEST_BIGNUM(out, "0.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, exp)(z, out);
    TEST_BIGNUM(out, "1.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, sqrt)(z, out);
    TEST_BIGNUM(out, "0.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, sqrt)(one, out);
    TEST_BIGNUM(out, "1.0");
    CGRAPH_ASSERT_MEMORY();
    out = FUNCTION(NAME, log)(one, out);
    TEST_BIGNUM(out, "0.0");
    out = FUNCTION(NAME, asin)(z, out);
    TEST_BIGNUM(out, "0.0");
    out = FUNCTION(NAME, acos)(one, out);
    TEST_BIGNUM(out, "0.0");
    CGRAPH_ASSERT_MEMORY();
    /* mod with divisor one gives the fractional part */
    {
      TYPE *q = from_text("7.5");
      out = FUNCTION(NAME, mod)(q, one, out);
      TEST_BIGNUM(out, "0.5");
      FUNCTION(NAME, free)(q);
    }
    /* divide by one and by itself */
    {
      TYPE *q = from_text("2.5");
      out = FUNCTION(NAME, div)(q, one, out);
      TEST_BIGNUM(out, "2.5");
      out = FUNCTION(NAME, div)(q, q, out);
      TEST_BIGNUM(out, "1.0");
      out = FUNCTION(NAME, idiv)(q, q, out);
      TEST_BIGNUM(out, "1.0");
      out = FUNCTION(NAME, mod)(q, q, out);
      TEST_BIGNUM(out, "0.0");
      FUNCTION(NAME, free)(q);
    }
    /* carry boundaries around the decimal point */
    {
      TYPE *q = from_text("0.99");
      TYPE *r = from_text("0.01");
      out = FUNCTION(NAME, add)(q, r, out);
      TEST_BIGNUM(out, "1.0");
      FUNCTION(NAME, free)(q);
      FUNCTION(NAME, free)(r);
    }
    {
      TYPE *q = from_text("999.9");
      TYPE *r = from_text("0.1");
      out = FUNCTION(NAME, add)(q, r, out);
      TEST_BIGNUM(out, "1000.0");
      FUNCTION(NAME, free)(q);
      FUNCTION(NAME, free)(r);
    }
    {
      TYPE *q = from_text("1.0");
      TYPE *r = from_text("0.01");
      out = FUNCTION(NAME, sub)(q, r, out);
      TEST_BIGNUM(out, "0.99");
      FUNCTION(NAME, free)(q);
      FUNCTION(NAME, free)(r);
    }
    /* idiv truncates toward zero in all sign combinations */
    {
      TYPE *q = from_text("7.5");
      TYPE *r = from_text("2.0");
      TYPE *nq = from_text("-7.5");
      TYPE *nr = from_text("-2.0");
      out = FUNCTION(NAME, idiv)(q, r, out);
      TEST_BIGNUM(out, "3.0");
      out = FUNCTION(NAME, idiv)(nq, r, out);
      TEST_BIGNUM(out, "-3.0");
      out = FUNCTION(NAME, idiv)(q, nr, out);
      TEST_BIGNUM(out, "-3.0");
      out = FUNCTION(NAME, idiv)(nq, nr, out);
      TEST_BIGNUM(out, "3.0");
      /* modulo sign follows the dividend in all combinations */
      out = FUNCTION(NAME, mod)(q, r, out);
      TEST_BIGNUM(out, "1.5");
      out = FUNCTION(NAME, mod)(nq, r, out);
      TEST_BIGNUM(out, "-1.5");
      out = FUNCTION(NAME, mod)(q, nr, out);
      TEST_BIGNUM(out, "1.5");
      out = FUNCTION(NAME, mod)(nq, nr, out);
      TEST_BIGNUM(out, "-1.5");
      FUNCTION(NAME, free)(q);
      FUNCTION(NAME, free)(r);
      FUNCTION(NAME, free)(nq);
      FUNCTION(NAME, free)(nr);
      CGRAPH_ASSERT_MEMORY();
    }
    /* shifts across the decimal point */
    {
      TYPE *q = from_text("0.001");
      /** each in-place op returns the fresh copy; release the previous out */
      FUNCTION(NAME, free)(out);
      out = FUNCTION(NAME, shl)(FUNCTION(NAME, copy)(q, 0), 3);
      TEST_BIGNUM(out, "1.0");
      FUNCTION(NAME, free)(out);
      out = FUNCTION(NAME, shr)(FUNCTION(NAME, copy)(q, 0), 2);
      TEST_BIGNUM(out, "0.00001");
      FUNCTION(NAME, free)(out);
      out = FUNCTION(NAME, mul10)(FUNCTION(NAME, copy)(q, 0), 5);
      TEST_BIGNUM(out, "100.0");
      FUNCTION(NAME, free)(out);
      out = FUNCTION(NAME, div10)(FUNCTION(NAME, copy)(q, 0), 3);
      TEST_BIGNUM(out, "0.000001");
      FUNCTION(NAME, free)(q);
      CGRAPH_ASSERT_MEMORY();
    }
    /* symmetry: odd functions negate */
    {
      TYPE *q = from_text("-0.5");
      out = FUNCTION(NAME, sin)(q, out);
      TEST_BIGNUM(out, "-0.4");
      out = FUNCTION(NAME, atan)(q, out);
      TEST_BIGNUM(out, "-0.4");
      out = FUNCTION(NAME, exp)(q, out);
      TEST_BIGNUM(out, "0.6");
      FUNCTION(NAME, free)(q);
      CGRAPH_ASSERT_MEMORY();
    }
    /* domain errors leave the output untouched */
    CGRAPH_ASSERT(NULL == FUNCTION(NAME, log)(z, NULL), "log(0) domain");
    {
      TYPE *neg1 = from_text("-1.0");
      CGRAPH_ASSERT(NULL == FUNCTION(NAME, sqrt)(neg1, NULL),
                    "sqrt(-1) domain");
      FUNCTION(NAME, free)(neg1);
    }
    {
      TYPE *two = from_text("2.0");
      CGRAPH_ASSERT(NULL == FUNCTION(NAME, asin)(two, NULL), "asin(2) domain");
      FUNCTION(NAME, free)(two);
    }
    CGRAPH_ASSERT_MEMORY();
    CGRAPH_ASSERT(NULL == FUNCTION(NAME, mod)(one, z, NULL),
                  "mod by zero domain");
    CGRAPH_ASSERT_MEMORY();
    FUNCTION(NAME, free)(z);
    FUNCTION(NAME, free)(one);
  }

  /* pi at tiny sizes: each result must be released */
  CGRAPH_ASSERT_MEMBASE();
  {
    TYPE *c = FUNCTION(NAME, pi)(0);
    TEST_BIGNUM(c, "3.0");
    FUNCTION(NAME, free)(c);
    CGRAPH_ASSERT_MEMORY();
    c = FUNCTION(NAME, pi)(1);
    TEST_BIGNUM(c, "3.1");
    FUNCTION(NAME, free)(c);
    CGRAPH_ASSERT_MEMORY();
  }
  FUNCTION(NAME, free)(a);
  FUNCTION(NAME, free)(b);
  FUNCTION(NAME, free)(out);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_BIGNUM
