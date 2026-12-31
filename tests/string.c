#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_string.h"
#include "cgraph_assert.h"

#define TEST_STRING(s, text)                                                   \
  do {                                                                         \
    const char *_text = (text);                                                \
    FUNCTION(NAME, initc)((s), _text, cgraph_strlen(_text));                   \
  } while (0)

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("string");
  TYPE *string = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *lhs = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *rhs = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *result = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *shifted;
  cgraph_bool_t error = CGRAPH_FALSE;
  (void)argc;
  (void)argv;

  if ((NULL == string) || (NULL == lhs) || (NULL == rhs) ||
      (NULL == result)) {
    CGRAPH_ASSERT_FMT(CGRAPH_FALSE, "allocation failed");
    return CGRAPH_ASSERT_RESULT();
  }

  TEST_STRING(string, "hello world world wORLD !world !hello_Wor2lD");
  CGRAPH_ASSERT(44 == string->len, "initc length");
  CGRAPH_ASSERT(0 == strcmp(string->data,
                "hello world world wORLD !world !hello_Wor2lD"),
                "initc data");
  FUNCTION(NAME, title)(string);
  CGRAPH_ASSERT(0 == strcmp(string->data,
                "Hello World World World !World !Hello_wor2ld"),
                "title");

  TEST_STRING(string, "HeLLo");
  FUNCTION(NAME, lower)(string);
  CGRAPH_ASSERT(0 == strcmp(string->data, "hello"), "lower");
  FUNCTION(NAME, upper)(string);
  CGRAPH_ASSERT(0 == strcmp(string->data, "HELLO"), "upper");
  TEST_STRING(string, "hELLO wORLD");
  FUNCTION(NAME, capitalized)(string);
  CGRAPH_ASSERT(0 == strcmp(string->data, "Hello world"), "capitalized");

  TEST_STRING(string, "abcde");
  FUNCTION(NAME, rol)(string, 2);
  CGRAPH_ASSERT(0 == strcmp(string->data, "cdeab"), "rol");
  FUNCTION(NAME, ror)(string, 2);
  CGRAPH_ASSERT(0 == strcmp(string->data, "abcde"), "ror");
  TEST_STRING(string, "abcdef");
  FUNCTION(NAME, shr)(string, 2);
  CGRAPH_ASSERT(4 == string->len && 0 == strcmp(string->data, "abcd"), "shr");

  TEST_STRING(string, "hello\n");
  FUNCTION(NAME, chomp)(string);
  CGRAPH_ASSERT(5 == string->len && 0 == strcmp(string->data, "hello"),
                "chomp");

  TEST_STRING(string, "hello world!");
  CGRAPH_ASSERT(FUNCTION(NAME, startswith)(string, "hello", 5), "startswith");
  CGRAPH_ASSERT(!FUNCTION(NAME, startswith)(string, "world", 5),
                "startswith false");
  CGRAPH_ASSERT(FUNCTION(NAME, endswith)(string, "world!", 6), "endswith");
  CGRAPH_ASSERT(!FUNCTION(NAME, endswith)(string, "hello", 5),
                "endswith false");
  CGRAPH_ASSERT(FUNCTION(NAME, startswithc)(string, 'h'), "startswithc");
  CGRAPH_ASSERT(FUNCTION(NAME, endswithc)(string, '!'), "endswithc");
  CGRAPH_ASSERT(!FUNCTION(NAME, startswithc)(string, 'o'), "startswithc false");
  CGRAPH_ASSERT(!FUNCTION(NAME, endswithc)(string, 'o'), "endswithc false");

  TEST_STRING(string, "abc");
  CGRAPH_ASSERT(FUNCTION(NAME, isalpha)(string), "isalpha");
  CGRAPH_ASSERT(!FUNCTION(NAME, isdigit)(string), "isalpha not digit");
  TEST_STRING(string, "123");
  CGRAPH_ASSERT(FUNCTION(NAME, isdigit)(string), "isdigit");
  TEST_STRING(string, " \t");
  CGRAPH_ASSERT(FUNCTION(NAME, isspace)(string), "isspace");

  TEST_STRING(string, "hello");
  CGRAPH_ASSERT(FUNCTION(NAME, initf)(string, "%ld", 99) == string, "initf");
  CGRAPH_ASSERT(0 == strcmp(string->data, "99"), "initf data");

  TEST_STRING(lhs, "99");
  TEST_STRING(rhs, "99");
  result = FUNCTION(NAME, mul)(lhs, rhs, result);
  CGRAPH_ASSERT(0 == strcmp(result->data, "9801"), "mul");

  shifted = FUNCTION(NAME, calloc)(ID, 64);
  CGRAPH_ASSERT(NULL != shifted, "shifted allocation");
  if (NULL != shifted) {
    TEST_STRING(shifted, "abcdef");
    FUNCTION(NAME, shl)(shifted, 2);
    CGRAPH_ASSERT(4 == shifted->len && 0 == strcmp(shifted->data, "cdef"),
                  "shl");
    FUNCTION(NAME, free)(shifted);
  }

  TEST_STRING(string, "abc");
  string = FUNCTION(NAME, realloc)(string, DATA_ID, string->size, 512, &error);
  CGRAPH_ASSERT(CGRAPH_FALSE == error, "realloc error");
  if (CGRAPH_FALSE == error) {
    CGRAPH_ASSERT(3 == string->len && 0 == strcmp(string->data, "abc"),
                  "realloc preserves data");
    CGRAPH_ASSERT(512 <= string->size, "realloc grows capacity");
  }

  FUNCTION(NAME, free)(result);
  FUNCTION(NAME, free)(rhs);
  FUNCTION(NAME, free)(lhs);
  FUNCTION(NAME, free)(string);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_STRING
