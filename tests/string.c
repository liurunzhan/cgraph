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
  TYPE *out = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *work = FUNCTION(NAME, calloc)(ID, 256);
  TYPE *trim = FUNCTION(NAME, calloc)(ID, 64);
  TYPE *shifted;
  cgraph_char_t buf[64];
  cgraph_bool_t error = CGRAPH_FALSE;
  (void)argc;
  (void)argv;

  if ((NULL == string) || (NULL == lhs) || (NULL == rhs) ||
      (NULL == result) || (NULL == out) || (NULL == work) ||
      (NULL == trim)) {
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

  /* character classification */
  TEST_STRING(string, "abc123");
  CGRAPH_ASSERT(FUNCTION(NAME, isalnum)(string), "isalnum");
  TEST_STRING(string, "abc 123");
  CGRAPH_ASSERT(!FUNCTION(NAME, isalnum)(string), "isalnum false");
  TEST_STRING(string, "abc");
  CGRAPH_ASSERT(FUNCTION(NAME, isalpha)(string), "isalpha");
  TEST_STRING(string, "abc1");
  CGRAPH_ASSERT(!FUNCTION(NAME, isalpha)(string), "isalpha false");
  TEST_STRING(string, "123");
  CGRAPH_ASSERT(FUNCTION(NAME, isdigit)(string), "isdigit");
  TEST_STRING(string, "12a");
  CGRAPH_ASSERT(!FUNCTION(NAME, isdigit)(string), "isdigit false");
  TEST_STRING(string, "abc");
  CGRAPH_ASSERT(FUNCTION(NAME, islower)(string), "islower");
  TEST_STRING(string, "Abc");
  CGRAPH_ASSERT(!FUNCTION(NAME, islower)(string), "islower false");
  TEST_STRING(string, "ABC");
  CGRAPH_ASSERT(FUNCTION(NAME, isupper)(string), "isupper");
  TEST_STRING(string, "Abc");
  CGRAPH_ASSERT(!FUNCTION(NAME, isupper)(string), "isupper false");
  TEST_STRING(string, " \t");
  CGRAPH_ASSERT(FUNCTION(NAME, isblank)(string), "isblank");
  CGRAPH_ASSERT(FUNCTION(NAME, isspace)(string), "isspace");
  TEST_STRING(string, "abc");
  CGRAPH_ASSERT(!FUNCTION(NAME, isblank)(string), "isblank false");
  TEST_STRING(string, "Hello, World! 42");
  CGRAPH_ASSERT(FUNCTION(NAME, isprint)(string), "isprint");
  TEST_STRING(string, "///");
  CGRAPH_ASSERT(FUNCTION(NAME, ispsplit)(string), "ispsplit");
  TEST_STRING(string, "//a");
  CGRAPH_ASSERT(!FUNCTION(NAME, ispsplit)(string), "ispsplit false");
  CGRAPH_ASSERT(FUNCTION(NAME, check)(string), "check");
  CGRAPH_ASSERT(!FUNCTION(NAME, check)(NULL), "check null");

  /* first-character case helpers */
  TEST_STRING(string, "Hello");
  CGRAPH_ASSERT(FUNCTION(NAME, flower)(string) == string, "flower");
  CGRAPH_ASSERT(0 == strcmp(string->data, "hello"), "flower data");
  TEST_STRING(string, "hello");
  CGRAPH_ASSERT(FUNCTION(NAME, fupper)(string) == string, "fupper");
  CGRAPH_ASSERT(0 == strcmp(string->data, "Hello"), "fupper data");

  /* equality, ordering, checks, and hash functions */
  TEST_STRING(lhs, "hello");
  TEST_STRING(rhs, "hello");
  CGRAPH_ASSERT(FUNCTION(NAME, eq)(lhs, rhs), "eq");
  CGRAPH_ASSERT(!FUNCTION(NAME, ne)(lhs, rhs), "ne false");
  CGRAPH_ASSERT(FUNCTION(NAME, snprint)(buf, sizeof(buf), lhs) == 5 &&
                0 == strcmp(buf, "hello"),
                "snprint");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)(lhs) == FUNCTION(NAME, hash)(rhs),
                "hash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, jshash)(lhs) == FUNCTION(NAME, jshash)(rhs),
                "jshash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, sdbmhash)(lhs) ==
                    FUNCTION(NAME, sdbmhash)(rhs),
                "sdbmhash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, rshash)(lhs) == FUNCTION(NAME, rshash)(rhs),
                "rshash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, elfhash)(lhs) == FUNCTION(NAME, elfhash)(rhs),
                "elfhash deterministic");
  CGRAPH_ASSERT(FUNCTION(NAME, bkdrhash)(lhs) ==
                    FUNCTION(NAME, bkdrhash)(rhs),
                "bkdrhash deterministic");
  TEST_STRING(rhs, "world");
  CGRAPH_ASSERT(!FUNCTION(NAME, eq)(lhs, rhs), "eq false");
  CGRAPH_ASSERT(FUNCTION(NAME, ne)(lhs, rhs), "ne");
  CGRAPH_ASSERT(FUNCTION(NAME, hash)(lhs) != FUNCTION(NAME, hash)(rhs),
                "hash content sensitive");
  CGRAPH_ASSERT(FUNCTION(NAME, jshash)(lhs) != FUNCTION(NAME, jshash)(rhs),
                "jshash content sensitive");
  CGRAPH_ASSERT(FUNCTION(NAME, sdbmhash)(lhs) !=
                    FUNCTION(NAME, sdbmhash)(rhs),
                "sdbmhash content sensitive");
  CGRAPH_ASSERT(FUNCTION(NAME, rshash)(lhs) != FUNCTION(NAME, rshash)(rhs),
                "rshash content sensitive");
  CGRAPH_ASSERT(FUNCTION(NAME, elfhash)(lhs) != FUNCTION(NAME, elfhash)(rhs),
                "elfhash content sensitive");
  CGRAPH_ASSERT(FUNCTION(NAME, bkdrhash)(lhs) !=
                    FUNCTION(NAME, bkdrhash)(rhs),
                "bkdrhash content sensitive");
  TEST_STRING(rhs, "hi");
  CGRAPH_ASSERT(FUNCTION(NAME, gt)(lhs, rhs), "gt longer");
  CGRAPH_ASSERT(!FUNCTION(NAME, gt)(rhs, lhs), "gt shorter");
  CGRAPH_ASSERT(!FUNCTION(NAME, gt)(lhs, lhs), "gt equal");

  /* concatenation, suffix subtraction, repetition, and search helpers */
  TEST_STRING(lhs, "hello");
  TEST_STRING(rhs, "lo");
  result = FUNCTION(NAME, sub)(lhs, rhs, result);
  CGRAPH_ASSERT(3 == result->len && 0 == strcmp(result->data, "hel"),
                "sub suffix");
  TEST_STRING(rhs, "xy");
  result = FUNCTION(NAME, sub)(lhs, rhs, result);
  CGRAPH_ASSERT(5 == result->len && 0 == strcmp(result->data, "hello"),
                "sub missing suffix");
  TEST_STRING(rhs, " world");
  result = FUNCTION(NAME, add)(lhs, rhs, result);
  CGRAPH_ASSERT(11 == result->len &&
                0 == strcmp(result->data, "hello world"),
                "add");
  TEST_STRING(lhs, "ab");
  result = FUNCTION(NAME, muli)(lhs, 3, result);
  CGRAPH_ASSERT(6 == result->len && 0 == strcmp(result->data, "ababab"),
                "muli");
  TEST_STRING(lhs, "banana");
  TEST_STRING(rhs, "an");
  result = FUNCTION(NAME, div)(lhs, rhs, result);
  CGRAPH_ASSERT(0 == strcmp(result->data, "2"), "div");
  out->len = 0;
  out = FUNCTION(NAME, divc)(lhs, 'a', out);
  CGRAPH_ASSERT(0 == strcmp(out->data, "3"), "divc");
  out->len = 0;
  out = FUNCTION(NAME, mod)(lhs, rhs, out);
  CGRAPH_ASSERT(2 == out->len && 0 == memcmp(out->data, "ba", 2), "mod");
  out->len = 0;
  out = FUNCTION(NAME, modc)(lhs, 'a', out);
  CGRAPH_ASSERT(3 == out->len && 0 == memcmp(out->data, "bnn", 3), "modc");

  /* substring and character replacement */
  TEST_STRING(work, "hello world");
  TEST_STRING(lhs, "world");
  TEST_STRING(rhs, "there");
  work = FUNCTION(NAME, replace)(work, lhs, rhs);
  CGRAPH_ASSERT(11 == work->len &&
                0 == strcmp(work->data, "hello there"),
                "replace");
  TEST_STRING(work, "abc");
  TEST_STRING(lhs, "zz");
  work = FUNCTION(NAME, replace)(work, lhs, rhs);
  CGRAPH_ASSERT(3 == work->len && 0 == strcmp(work->data, "abc"),
                "replace absent");
  TEST_STRING(work, "hello");
  work = FUNCTION(NAME, replacec)(work, 'l', 'L');
  CGRAPH_ASSERT(0 == strcmp(work->data, "heLLo"), "replacec");

  /* identifier token removal */
  TEST_STRING(lhs, "abc = 42");
  out->len = 0;
  out = FUNCTION(NAME, subnam)(lhs, out);
  CGRAPH_ASSERT(5 == out->len && 0 == memcmp(out->data, " = 42", 5),
                "subnam");

  /* leading character stripping and formatted initialization */
  TEST_STRING(trim, "hello");
  trim = FUNCTION(NAME, lstripc)(trim, 'h');
  CGRAPH_ASSERT(4 == trim->len && 0 == strcmp(trim->data, "ello"),
                "lstripc");
  TEST_STRING(trim, "  hi  ");
  trim = FUNCTION(NAME, lstrip)(trim, NULL);
  CGRAPH_ASSERT(4 == trim->len && 0 == strcmp(trim->data, "hi  "),
                "lstrip whitespace");
  CGRAPH_ASSERT(FUNCTION(NAME, initf64)(string, 1.5) == string, "initf64");
  CGRAPH_ASSERT(0 == strcmp(string->data, "1.5"), "initf64 data");
  CGRAPH_ASSERT(1.5 == FUNCTION(NAME, tof64_s)(string), "tof64_s");
  TEST_STRING(string, "hello");
  FUNCTION(NAME, chomp)(string);
  CGRAPH_ASSERT(5 == string->len && 0 == strcmp(string->data, "hello"),
                "chomp without newline");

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
  FUNCTION(NAME, free)(trim);
  FUNCTION(NAME, free)(work);
  FUNCTION(NAME, free)(out);
  FUNCTION(NAME, free)(rhs);
  FUNCTION(NAME, free)(lhs);
  FUNCTION(NAME, free)(string);
  return CGRAPH_ASSERT_SUMMARY();
}

#undef TEST_STRING
