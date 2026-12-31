#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_bigint.h"
#include "cgraph_assert.h"

/**
 * @brief Test helper checking text conversion
 */
static void test_text(const TYPE *value, const char *expected, const int line) {
  cgraph_char_t buf[256];
  cgraph_size_t len = FUNCTION(NAME, snprint)(buf, sizeof(buf), value);
  CGRAPH_ASSERT_FMT((0 < len) && (0 == strcmp(buf, expected)),
                    "expected [%s], got [%s] (line %d)", expected,
                    (0 < len) ? buf : "", line);
}

#define TEST_BIGINT(value, expected)                                           \
  test_text((value), (expected), __LINE__)

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("bigint");
  TYPE *a = FUNCTION(NAME, atoi)("1234567890");
  TYPE *b = FUNCTION(NAME, atoi)("-2255");
  TYPE *c = NULL;
  TYPE *zero = FUNCTION(NAME, atoi)("0");
  (void)argc;
  (void)argv;
  /** leak baseline excludes the fixtures a/b/zero kept for the whole test */
  CGRAPH_ASSERT_MEMBASE();

  TEST_BIGINT(a, "1234567890");
  TEST_BIGINT(b, "-2255");
  c = FUNCTION(NAME, add)(a, b, NULL);
  TEST_BIGINT(c, "1234565635");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, sub)(a, b, NULL);
  TEST_BIGINT(c, "1234570145");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, mul)(a, b, NULL);
  TEST_BIGINT(c, "-2783950591950");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, div)(a, b, NULL);
  TEST_BIGINT(c, "-547480");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, mod)(a, b, NULL);
  TEST_BIGINT(c, "490");
  FUNCTION(NAME, free)(c);

  c = FUNCTION(NAME, add)(a, FUNCTION(NAME, opp)(b), NULL);
  TEST_BIGINT(c, "1234570145");
  FUNCTION(NAME, free)(c);
  FUNCTION(NAME, opp)(b);
  c = FUNCTION(NAME, add)(a, zero, NULL);
  TEST_BIGINT(c, "1234567890");
  FUNCTION(NAME, free)(c);

  c = FUNCTION(NAME, atoi)("999");
  c = FUNCTION(NAME, add1)(c);
  TEST_BIGINT(c, "1000");
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "999");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("-1");
  c = FUNCTION(NAME, add1)(c);
  TEST_BIGINT(c, "0");
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "-1");
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "-2");
  FUNCTION(NAME, free)(c);

  c = FUNCTION(NAME, atoi)("3");
  c = FUNCTION(NAME, shl)(c, 4);
  TEST_BIGINT(c, "48");
  c = FUNCTION(NAME, shr)(c, 4);
  TEST_BIGINT(c, "3");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("-3");
  c = FUNCTION(NAME, shl)(c, 1);
  TEST_BIGINT(c, "-6");
  c = FUNCTION(NAME, shr)(c, 1);
  TEST_BIGINT(c, "-3");
  FUNCTION(NAME, free)(c);

  c = FUNCTION(NAME, atoi)("10");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(a, a), "eq reflexive");
  {
    TYPE *two = FUNCTION(NAME, atoi)("2");
    TEST_BIGINT(two, "2");
    CGRAPH_ASSERT(FUNCTION(NAME, gt)(c, two), "gt");
    FUNCTION(NAME, free)(two);
  }
  CGRAPH_ASSERT(!FUNCTION(NAME, gt)(b, a), "negative gt");
  FUNCTION(NAME, free)(c);

  /* multi-limb division and modulo */
  {
    TYPE *p = FUNCTION(NAME, atoi)("123456789012345678901234567890");
    TYPE *q = FUNCTION(NAME, atoi)("1000000007");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "123456788148148161864");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "197434842");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }
  {
    TYPE *p = FUNCTION(NAME, atoi)("-999999999999999999999999999999");
    TYPE *q = FUNCTION(NAME, atoi)("123456789");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "-8100000073710000670761");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "-753570");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }
  {
    TYPE *p = FUNCTION(NAME, atoi)("12345");
    TYPE *q = FUNCTION(NAME, atoi)("987654321");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "12345");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }
  {
    /* exact division with many limbs */
    TYPE *p = FUNCTION(NAME, atoi)("999999999999999999999999999999");
    TYPE *q = FUNCTION(NAME, atoi)("3");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "333333333333333333333333333333");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }

  /* boundary scenarios: zero, one, and sign handling */
  {
    TYPE *p = FUNCTION(NAME, atoi)("0");
    TYPE *q = FUNCTION(NAME, atoi)("-0");
    TYPE *one = FUNCTION(NAME, atoi)("1");
    TYPE *neg;
    TEST_BIGINT(p, "0");
    TEST_BIGINT(q, "0");
    CGRAPH_ASSERT(FUNCTION(NAME, eq)(p, q), "-0 equals 0");
    c = FUNCTION(NAME, add)(p, p, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mul)(a, p, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, div)(p, a, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, a, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    /* divide by one and by itself */
    c = FUNCTION(NAME, div)(a, one, NULL);
    TEST_BIGINT(c, "1234567890");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(a, one, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, div)(a, a, NULL);
    TEST_BIGINT(c, "1");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(a, a, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    /* negative modulo keeps the dividend's sign */
    neg = FUNCTION(NAME, opp)(FUNCTION(NAME, copy)(a, 0));
    c = FUNCTION(NAME, mod)(neg, b, NULL);
    TEST_BIGINT(c, "-490");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(neg);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(one);
    FUNCTION(NAME, free)(p);
  }

  /* add/sub one across limb and sign boundaries */
  c = FUNCTION(NAME, atoi)("18446744073709551615"); /* 2^64 - 1 */
  c = FUNCTION(NAME, add1)(c);
  TEST_BIGINT(c, "18446744073709551616"); /* 2^64 */
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "18446744073709551615");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("0");
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "-1");
  c = FUNCTION(NAME, add1)(c);
  TEST_BIGINT(c, "0");
  c = FUNCTION(NAME, sub1)(c);
  TEST_BIGINT(c, "-1");
  FUNCTION(NAME, free)(c);

  /* shifts across the word boundary and to zero */
  c = FUNCTION(NAME, atoi)("1");
  c = FUNCTION(NAME, shl)(c, 64);
  TEST_BIGINT(c, "18446744073709551616");
  c = FUNCTION(NAME, shr)(c, 64);
  TEST_BIGINT(c, "1");
  c = FUNCTION(NAME, shr)(c, 1);
  TEST_BIGINT(c, "0");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("-3");
  c = FUNCTION(NAME, div2)(c);
  TEST_BIGINT(c, "-1"); /* truncation toward zero */
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("0");
  c = FUNCTION(NAME, shl)(c, 100);
  TEST_BIGINT(c, "0");
  FUNCTION(NAME, free)(c);

  /* limb-boundary division: 2^64 = (2^32+1) * (2^32-1) + 1 */
  {
    TYPE *p = FUNCTION(NAME, atoi)("18446744073709551616");
    TYPE *q = FUNCTION(NAME, atoi)("4294967297");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "4294967295");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "1");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }

  /* 2^64 * 2^64 = 2^128 */
  {
    TYPE *p = FUNCTION(NAME, atoi)("18446744073709551616");
    c = FUNCTION(NAME, mul)(p, p, NULL);
    TEST_BIGINT(c, "340282366920938463463374607431768211456");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(p);
  }

  /* negative division truncates toward zero */
  {
    TYPE *p = FUNCTION(NAME, atoi)("-12345");
    TYPE *q = FUNCTION(NAME, atoi)("987654321");
    c = FUNCTION(NAME, div)(p, q, NULL);
    TEST_BIGINT(c, "0");
    FUNCTION(NAME, free)(c);
    c = FUNCTION(NAME, mod)(p, q, NULL);
    TEST_BIGINT(c, "-12345");
    FUNCTION(NAME, free)(c);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }

  /* comparisons around zero and input formats */
  {
    TYPE *p = FUNCTION(NAME, atoi)("+123");
    TYPE *q = FUNCTION(NAME, atoi)("000123");
    TYPE *nega = FUNCTION(NAME, opp)(FUNCTION(NAME, copy)(a, 0));
    TEST_BIGINT(p, "123");
    TEST_BIGINT(q, "123");
    CGRAPH_ASSERT(FUNCTION(NAME, eq)(p, q), "input formats equal");
    CGRAPH_ASSERT(FUNCTION(NAME, gt)(a, zero), "positive gt zero");
    CGRAPH_ASSERT(!FUNCTION(NAME, gt)(zero, a), "zero not gt positive");
    CGRAPH_ASSERT(FUNCTION(NAME, gt)(zero, nega), "zero gt negative");
    CGRAPH_ASSERT(FUNCTION(NAME, gt)(b, nega), "-2255 gt -1234567890");
    FUNCTION(NAME, free)(nega);
    FUNCTION(NAME, free)(q);
    FUNCTION(NAME, free)(p);
  }

  /* doubling, halving, factorial, and sign predicates */
  c = FUNCTION(NAME, atoi)("4");
  c = FUNCTION(NAME, mul2)(c);
  TEST_BIGINT(c, "8");
  c = FUNCTION(NAME, div2)(c);
  TEST_BIGINT(c, "4");
  FUNCTION(NAME, free)(c);
  c = FUNCTION(NAME, atoi)("-5");
  c = FUNCTION(NAME, mul2)(c);
  TEST_BIGINT(c, "-10");
  FUNCTION(NAME, free)(c);
  {
    TYPE *five = FUNCTION(NAME, atoi)("5");
    TYPE *neutral = FUNCTION(NAME, atoi)("-5");
    TYPE *acc = FUNCTION(NAME, calloc)(DATA_ID, 16);
    TYPE *fact5, *fact0;
    CGRAPH_ASSERT(FUNCTION(NAME, ispos)(five), "ispos");
    CGRAPH_ASSERT(FUNCTION(NAME, isneg)(neutral), "isneg");
    fact5 = FUNCTION(NAME, fact)(five, acc);
    CGRAPH_ASSERT(NULL != fact5, "fact 5 result");
    if (NULL != fact5) {
      TEST_BIGINT(fact5, "120");
      FUNCTION(NAME, free)(fact5);
    } else {
      FUNCTION(NAME, free)(acc);
    }
    acc = FUNCTION(NAME, calloc)(DATA_ID, 16);
    fact0 = FUNCTION(NAME, fact)(zero, acc);
    CGRAPH_ASSERT(NULL != fact0, "fact 0 result");
    if (NULL != fact0) {
      TEST_BIGINT(fact0, "1");
      FUNCTION(NAME, free)(fact0);
    } else {
      FUNCTION(NAME, free)(acc);
    }
    FUNCTION(NAME, free)(neutral);
    FUNCTION(NAME, free)(five);
  }

  CGRAPH_ASSERT_MEMORY();
  FUNCTION(NAME, free)(zero);
  FUNCTION(NAME, free)(a);
  FUNCTION(NAME, free)(b);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_BIGINT
