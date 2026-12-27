#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_bignum.h"
#include "cgraph_assert.h"

static void test_text(const TYPE *value, const char *expected, const int line) {
  cgraph_char_t buf[256];
  cgraph_size_t len = FUNCTION(NAME, snprintn)(buf, sizeof(buf), value);
  CGRAPH_ASSERT_FMT((0 < len) && (0 == strcmp(buf, expected)),
                    "expected [%s], got [%s] (line %d)", expected,
                    (0 < len) ? buf : "", line);
}

#define TEST_BIGNUM(value, expected)                                           \
  test_text((value), (expected), __LINE__)

static TYPE *from_text(const cgraph_char_t *text) {
  TYPE *value = FUNCTION(NAME, calloc)(DATA_ID, 32);
  return FUNCTION(NAME, initc)(value, text, cgraph_strlen(text));
}

int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("bignum");
  TYPE *a = from_text("0.1");
  TYPE *b = from_text("0.2");
  TYPE *c = NULL;
  TYPE *out = FUNCTION(NAME, calloc)(DATA_ID, 128);
  (void)argc;
  (void)argv;
  CGRAPH_ASSERT(NULL != out, "out allocation");
  if (NULL == out) {
    return CGRAPH_ASSERT_RESULT();
  }

  TEST_BIGNUM(a, "0.1");
  TEST_BIGNUM(b, "0.2");
  FUNCTION(NAME, add)(a, b, out);
  TEST_BIGNUM(out, "0.3");
  FUNCTION(NAME, sub)(a, b, out);
  TEST_BIGNUM(out, "-0.1");
  FUNCTION(NAME, mul)(a, b, out);
  TEST_BIGNUM(out, "0.02");

  c = from_text("0.123456");
  FUNCTION(NAME, mul)(c, c, out);
  TEST_BIGNUM(out, "0.015241383936");
  FUNCTION(NAME, free)(c);

  c = from_text("-0.9");
  {
    TYPE *d = from_text("-230.0");
    FUNCTION(NAME, add)(c, d, out);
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

  FUNCTION(NAME, free)(a);
  FUNCTION(NAME, free)(b);
  FUNCTION(NAME, free)(out);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_BIGNUM
