#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_bigint.h"
#include "cgraph_assert.h"

static void test_text(const TYPE *value, const char *expected, const int line) {
  cgraph_char_t buf[256];
  cgraph_size_t len = FUNCTION(NAME, snprint)(buf, sizeof(buf), value);
  CGRAPH_ASSERT_FMT((0 < len) && (0 == strcmp(buf, expected)),
                    "expected [%s], got [%s] (line %d)", expected,
                    (0 < len) ? buf : "", line);
}

#define TEST_BIGINT(value, expected)                                           \
  test_text((value), (expected), __LINE__)

int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("bigint");
  TYPE *a = FUNCTION(NAME, atoi)("1234567890");
  TYPE *b = FUNCTION(NAME, atoi)("-2255");
  TYPE *c = NULL;
  TYPE *zero = FUNCTION(NAME, atoi)("0");
  (void)argc;
  (void)argv;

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

  FUNCTION(NAME, free)(zero);
  FUNCTION(NAME, free)(a);
  FUNCTION(NAME, free)(b);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_BIGINT
