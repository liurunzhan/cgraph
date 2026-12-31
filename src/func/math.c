#include <ctype.h>

#include "cgraph_math.h"
#include "cgraph_memory.h"

/**
 * @brief Remove occurrences of a character from a buffer
 */
cgraph_size_t cgraph_math_subc(cgraph_char_t *x, const cgraph_size_t len,
                               const cgraph_char_t ch) {
  cgraph_size_t _len = len;
  cgraph_char_t *p1 = x, *p2 = x;
  if (NULL == x) {
    return _len;
  }
  CGRAPH_LOOP(i, 0, len)
  if (ch != *p1) {
    *(p2++) = *p1;
  } else {
    _len -= 1;
  }
  p1++;
  CGRAPH_LOOP_END
  *p2 = '\0';

  return _len;
}

/*
  calculate KMP next function
*/
cgraph_size_t *cgraph_math_kmpnext(const cgraph_char_t *y, cgraph_size_t *next,
                                   const cgraph_size_t len) {
  cgraph_size_t k;
  if ((NULL == y) || (NULL == next)) {
    return next;
  }
  k = next[0] = 0;
  CGRAPH_LOOP(q, 1, len)
  while ((0 < k) && (y[k] != y[q])) {
    k = next[k - 1];
  }
  if (y[k] == y[q]) {
    k += 1;
  }
  next[q] = k;
  CGRAPH_LOOP_END

  return next;
}

/**
 * @brief Count occurrences of a pattern with a precomputed KMP table
 */
cgraph_size_t cgraph_math_kmpcnt(const cgraph_char_t *x,
                                 const cgraph_size_t size,
                                 const cgraph_char_t *y,
                                 const cgraph_size_t *next,
                                 const cgraph_size_t len) {
  cgraph_size_t cnt = 0, q = 0;
  if ((NULL == x) || (NULL == y) || (NULL == next) || (0 >= len)) {
    return cnt;
  }
  CGRAPH_LOOP(i, 0, size)
  while ((0 < q) && (y[q] != x[i])) {
    q = next[q - 1];
  }
  if (y[q] == x[i]) {
    q += 1;
  }
  if (q == len) {
    q = next[q - 1];
    cnt += 1;
  }
  CGRAPH_LOOP_END

  return cnt;
}

/**
 * @brief Remove occurrences of a pattern with a precomputed KMP table
 */
cgraph_size_t cgraph_math_kmpsub(const cgraph_char_t *x, cgraph_char_t *z,
                                 const cgraph_size_t size,
                                 const cgraph_char_t *y,
                                 const cgraph_size_t *next,
                                 const cgraph_size_t len) {
  cgraph_size_t _len = 0, q = 0, start = 0;
  if ((NULL == x) || (NULL == y) || (NULL == next) || (0 >= len)) {
    return _len;
  }
  CGRAPH_LOOP(i, 0, size)
  while ((0 < q) && (y[q] != x[i])) {
    q = next[q - 1];
  }
  if (y[q] == x[i]) {
    q += 1;
  }
  if (q == len) {
    cgraph_size_t end = i - len;
    q = next[q - 1];
    for (; start <= end; start++, _len++) {
      z[_len] = x[start];
    }
    start = i + 1;
  }
  CGRAPH_LOOP_END
  CGRAPH_LOOP(i, start, size)
  z[_len++] = x[i];
  CGRAPH_LOOP_END
  z[_len] = '\0';

  return _len;
}

/**
 * @brief Check whether the value is numeric (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isnum(const cgraph_char_t data) {
  return CGRAPH_TEST(isdigit(data));
}

/**
 * @brief Check whether the value is alphanumeric (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isalnum(const cgraph_char_t data) {
  return CGRAPH_TEST(isalnum(data));
}

/**
 * @brief Check whether the value is alphabetic (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isalpha(const cgraph_char_t data) {
  return CGRAPH_TEST(isalpha(data));
}

/**
 * @brief Check whether the value is blank (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isblank(const cgraph_char_t data) {
#if __STDC_VERSION__ >= 199901L
  return CGRAPH_TEST(isblank(data));
#else
  return CGRAPH_TEST((' ' == data) || ('\t' == data));
#endif
}

/**
 * @brief Check whether the value is lowercase (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_islower(const cgraph_char_t data) {
  return CGRAPH_TEST(islower(data));
}

/**
 * @brief Check whether the value is printable (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isprint(const cgraph_char_t data) {
  return CGRAPH_TEST(isprint(data));
}

/**
 * @brief Check whether the value is whitespace (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isspace(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check whether the value is uppercase (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isupper(const cgraph_char_t data) {
  return CGRAPH_TEST(isupper(data));
}

/**
 * @brief Convert the value to upper (mathematical)
 */
__INLINE__ cgraph_char_t cgraph_math_toupper(const cgraph_char_t data) {
  return toupper(data);
}

/**
 * @brief Convert the value to lower (mathematical)
 */
__INLINE__ cgraph_char_t cgraph_math_tolower(const cgraph_char_t data) {
  return tolower(data);
}

/**
 * @brief Check whether a character is the platform path separator
 */
__INLINE__ cgraph_bool_t cgraph_math_ispsep(const cgraph_char_t data) {
  return CGRAPH_TEST(__PLAT_PSEP_C == data);
}

/**
 * @brief Check whether two characters begin a platform newline sequence
 */
__INLINE__ cgraph_int_t cgraph_math_isendlx(const cgraph_char_t datax,
                                            const cgraph_char_t datay) {
#ifdef __CGRAPH_PLAT_WINDOWS
  return ((__PLAT_ENDL_C0 == datax) && (__PLAT_ENDL_C1 == datay)) ? 2 : 0;
#else
  return __PLAT_ENDL_C == datax;
#endif
}

/**
 * @brief Check whether two characters end a platform newline sequence
 */
__INLINE__ cgraph_int_t cgraph_math_isendly(const cgraph_char_t datax,
                                            const cgraph_char_t datay) {
#ifdef __CGRAPH_PLAT_WINDOWS
  return ((__PLAT_ENDL_C0 == datax) && (__PLAT_ENDL_C1 == datay))
             ? 2
             : ((__PLAT_ENDL_C1 == datay) ? 1 : 0);
#else
  return __PLAT_ENDL_C == datay;
#endif
}

/**
 * @brief Compare two characters while ignoring ASCII letter case
 */
__INLINE__ cgraph_bool_t cgraph_math_casematch(const cgraph_char_t datax,
                                               const cgraph_char_t datay) {
  cgraph_int_t delta = datax - datay;

  return CGRAPH_TEST(
      0 == delta || (cgraph_math_isalpha(datax) && cgraph_math_isalpha(datay) &&
                     (('a' - 'A') == delta || ('A' - 'a') == delta)));
}

/**
 * @brief Check whether the value is logic (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_islogic(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' == data) || ('1' == data) || ('x' == data) ||
                     ('X' == data) || ('z' == data) || ('Z' == data));
}

/**
 * @brief Check whether the value is binary (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isbin(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' == data) || ('1' == data));
}

/**
 * @brief Check whether the value is octal (mathematical)
 */
__INLINE__ extern cgraph_bool_t cgraph_math_isoct(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' <= data) && ('7' >= data));
}

/**
 * @brief Check whether the value is decimal (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_isdec(const cgraph_char_t data) {
  return CGRAPH_TEST(isdigit(data));
}

/**
 * @brief Check whether the value is hexadecimal (mathematical)
 */
__INLINE__ cgraph_bool_t cgraph_math_ishex(const cgraph_char_t data) {
  return CGRAPH_TEST(isxdigit(data));
}

/**
 * @brief Check for leading whitespace or zero before a binary token
 */
__INLINE__ cgraph_bool_t cgraph_math_isbinhd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for the first significant character of a binary token
 */
__INLINE__ cgraph_bool_t cgraph_math_isbinst(const cgraph_char_t data) {
  return CGRAPH_TEST('1' == data);
}

/**
 * @brief Check for an interior character of a binary token
 */
__INLINE__ cgraph_bool_t cgraph_math_isbinmd(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' == data) || ('1' == data));
}

/**
 * @brief Check for a trailing character of a binary token
 */
__INLINE__ cgraph_bool_t cgraph_math_isbined(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' == data) || ('1' == data));
}

/**
 * @brief Check for trailing whitespace after a binary token
 */
__INLINE__ cgraph_bool_t cgraph_math_isbintl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check for leading whitespace or zero before an octal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isocthd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for the first significant character of an octal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isoctst(const cgraph_char_t data) {
  return CGRAPH_TEST(('1' <= data) && ('7' >= data));
}

/**
 * @brief Check for an interior character of an octal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isoctmd(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' <= data) && ('7' >= data));
}

/**
 * @brief Check for a trailing character of an octal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isocted(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' <= data) && ('7' >= data));
}

/**
 * @brief Check for trailing whitespace after an octal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isocttl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check for leading whitespace or zero before a decimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isdechd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for the first significant character of a decimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isdecst(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' != data) && isdigit(data));
}

/**
 * @brief Check for an interior character of a decimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isdecmd(const cgraph_char_t data) {
  return CGRAPH_TEST(isdigit(data));
}

/**
 * @brief Check for a trailing character of a decimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isdeced(const cgraph_char_t data) {
  return CGRAPH_TEST(isdigit(data));
}

/**
 * @brief Check for trailing whitespace after a decimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_isdectl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check for leading whitespace or zero before a hexadecimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_ishexhd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for the first significant character of a hexadecimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_ishexst(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' != data) && isxdigit(data));
}

/**
 * @brief Check for an interior character of a hexadecimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_ishexmd(const cgraph_char_t data) {
  return CGRAPH_TEST(isxdigit(data));
}

/**
 * @brief Check for a trailing character of a hexadecimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_ishexed(const cgraph_char_t data) {
  return CGRAPH_TEST(isxdigit(data));
}

/**
 * @brief Check for trailing whitespace after a hexadecimal token
 */
__INLINE__ cgraph_bool_t cgraph_math_ishextl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check for leading whitespace or zero before a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnumhd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for the first significant character of a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnumst(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' != data) && isdigit(data));
}

/**
 * @brief Check for an interior character of a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnummd(const cgraph_char_t data) {
  return CGRAPH_TEST(isdigit(data) || ('.' == data));
}

/**
 * @brief Check for a trailing character of a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnumed(const cgraph_char_t data) {
  return CGRAPH_TEST(('0' != data) && isdigit(data));
}

/**
 * @brief Check for trailing whitespace after a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnumtl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data) || ('0' == data));
}

/**
 * @brief Check for leading whitespace before an identifier token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnamhd(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check for the first significant character of an identifier token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnamst(const cgraph_char_t data) {
  return CGRAPH_TEST(isalpha(data) || ('_' == data));
}

/**
 * @brief Check for an interior character of an identifier token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnammd(const cgraph_char_t data) {
  return CGRAPH_TEST(isalnum(data) || ('_' == data));
}

/**
 * @brief Check for a trailing character of an identifier token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnamed(const cgraph_char_t data) {
  return CGRAPH_TEST(isalnum(data) || ('_' == data));
}

/**
 * @brief Check for trailing whitespace after an identifier token
 */
__INLINE__ cgraph_bool_t cgraph_math_isnamtl(const cgraph_char_t data) {
  return CGRAPH_TEST(isspace(data));
}

/**
 * @brief Check whether a character can start a numeric token
 */
__INLINE__ cgraph_bool_t cgraph_math_iscopt(const cgraph_char_t data) {
  return cgraph_math_isnamst(data) ? CGRAPH_FALSE : cgraph_math_isnumst(data);
}

/**
 * @brief Check whether two characters form a comment delimiter
 */
__INLINE__ cgraph_bool_t cgraph_math_iscdoc(const cgraph_char_t datax,
                                            const cgraph_char_t datay) {
  return CGRAPH_TEST((('/' == datax) && (('/' == datay) || ('*' == datay))) ||
                     (('*' == datax) && ('/' == datay)));
}

/**
 * @brief Check whether a character is an opening bracket or quote
 */
__INLINE__ cgraph_bool_t cgraph_math_isclpair(const cgraph_char_t data) {
  return CGRAPH_TEST(('(' == data) || ('[' == data) || ('{' == data) ||
                     ('\'' == data) || ('\"' == data));
}

/**
 * @brief Check whether a character is a closing bracket or quote
 */
__INLINE__ cgraph_bool_t cgraph_math_iscrpair(const cgraph_char_t data) {
  return CGRAPH_TEST((')' == data) || (']' == data) || ('}' == data) ||
                     ('\'' == data) || ('\"' == data));
}

/**
 * @brief Check whether a character is any bracket or quote
 */
__INLINE__ cgraph_bool_t cgraph_math_iscpair(const cgraph_char_t data) {
  return cgraph_math_isclpair(data) ? CGRAPH_TRUE : cgraph_math_iscrpair(data);
}

/**
 * @brief Convert a binary character to a bit value
 */
__INLINE__ cgraph_int_t cgraph_math_bin2dec(const cgraph_char_t data) {
  return ('0' == data) ? 0 : 1;
}

/**
 * @brief Convert a bit value to a binary character
 */
__INLINE__ cgraph_char_t cgraph_math_dec2bin(const cgraph_int_t data) {
  return (0 == data) ? '0' : '1';
}

/**
 * @brief Convert a decimal digit character to its numeric value
 */
__INLINE__ cgraph_int_t cgraph_math_dec2dec(const cgraph_char_t data) {
  return (('0' <= data) && ('9' >= data)) ? (data - '0') : MATH_ERROR;
}

/**
 * @brief Convert a hexadecimal digit character to its numeric value
 */
__INLINE__ cgraph_int_t cgraph_math_hex2dec(const cgraph_char_t data) {
  cgraph_int_t res = MATH_ERROR;
  if (('0' <= data) && ('9' >= data)) {
    res = data - '0';
    goto SUCCESS;
  }
  if (('A' <= data) && ('F' >= data)) {
    res = data - 'A' + 10;
    goto SUCCESS;
  }
  if (('a' <= data) && ('f' >= data)) {
    res = data - 'a' + 10;
    goto SUCCESS;
  }

SUCCESS:
  return res;
}

static const cgraph_char_t __cgraph_math_dec2hex_upper__[16] = {
    '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

/**
 * @brief Convert a value below 16 to an uppercase hexadecimal character
 */
__INLINE__ cgraph_char_t cgraph_math_dec2uhex(const cgraph_int_t data) {
  return (data >= 0 && data < 16) ? __cgraph_math_dec2hex_upper__[data] : '\0';
}

static const cgraph_char_t __cgraph_math_dec2hex_lower__[16] = {
    '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

/**
 * @brief Convert a value below 16 to a lowercase hexadecimal character
 */
__INLINE__ cgraph_char_t cgraph_math_dec2lhex(const cgraph_int_t data) {
  return (data >= 0 && data < 16) ? __cgraph_math_dec2hex_lower__[data] : '\0';
}

/**
 * @brief Measure the length of a binary literal at the start of a string
 */
cgraph_size_t cgraph_math_binlen(const cgraph_char_t *data,
                                 const cgraph_size_t len,
                                 cgraph_char_t **start) {
  cgraph_size_t _len = 0, i = 0;
  cgraph_char_t *_data = (cgraph_char_t *)data;
  if (NULL == data) {
    return _len;
  }
  for (; cgraph_math_isbinhd(*_data) && (i < len); _data++, i++) {
  }
  if (!cgraph_math_isbinst(*_data)) {
    return _len;
  }
  if (NULL != start) {
    *start = _data;
  }
  for (_data++, i++, _len++; cgraph_math_isbinmd(*_data) && (i < len);
       _data++, i++, _len++) {
  }

  return _len;
}

/**
 * @brief Measure the length of a decimal literal at the start of a string
 */
cgraph_size_t cgraph_math_declen(const cgraph_char_t *data,
                                 const cgraph_size_t len,
                                 cgraph_char_t **start) {
  cgraph_size_t _len = 0, i = 0;
  cgraph_char_t *_data = (cgraph_char_t *)data;
  if (NULL == data) {
    return _len;
  }
  for (; cgraph_math_isdechd(*_data) && (i < len); _data++, i++) {
  }
  if (!cgraph_math_isdecst(*_data)) {
    return _len;
  }
  if (NULL != start) {
    *start = _data;
  }
  for (_data++, i++, _len++; cgraph_math_isdecmd(*_data) && (i < len);
       _data++, i++, _len++) {
  }

  return _len;
}

/**
 * @brief Measure the length of a hexadecimal literal at the start of a string
 */
cgraph_size_t cgraph_math_hexlen(const cgraph_char_t *data,
                                 const cgraph_size_t len,
                                 cgraph_char_t **start) {
  cgraph_size_t _len = 0, i = 0;
  cgraph_char_t *_data = (cgraph_char_t *)data;
  if (NULL == data) {
    return _len;
  }
  for (; cgraph_math_ishexhd(*_data) && (i < len); _data++, i++) {
  }
  if (!cgraph_math_ishexst(*_data)) {
    return _len;
  }
  if (NULL != start) {
    *start = _data;
  }
  for (_data++, i++, _len++; cgraph_math_ishexmd(*_data) && (i < len);
       _data++, i++, _len++) {
  }

  return _len;
}

/**
 * @brief Measure the length of a numeric literal at the start of a string
 */
cgraph_size_t cgraph_math_numlen(const cgraph_char_t *data,
                                 const cgraph_size_t len,
                                 cgraph_char_t **start) {
  cgraph_size_t _len = 0, i = 0;
  cgraph_char_t *_data = (cgraph_char_t *)data;
  if (NULL == data) {
    return _len;
  }
  for (; cgraph_math_isnumhd(*_data) && (i < len); _data++, i++) {
  }
  if (!cgraph_math_isnumst(*_data)) {
    return _len;
  }
  if (NULL != start) {
    *start = _data;
  }
  for (_data++, i++, _len++; cgraph_math_isnummd(*_data) && (i < len);
       _data++, i++, _len++) {
  }

  return _len;
}

/**
 * @brief Measure the length of an identifier at the start of a string
 */
cgraph_size_t cgraph_math_namlen(const cgraph_char_t *data,
                                 const cgraph_size_t len,
                                 cgraph_char_t **start) {
  cgraph_size_t _len = 0, i = 0;
  cgraph_char_t *_data = (cgraph_char_t *)data;
  if (NULL == data) {
    return _len;
  }
  for (; cgraph_math_isnamhd(*_data) && (i < len); _data++, i++) {
  }
  if (!cgraph_math_isnamst(*_data)) {
    return _len;
  }
  if (NULL != start) {
    *start = _data;
  }
  for (_data++, i++, _len++; cgraph_math_isnammd(*_data) && (i < len);
       _data++, i++, _len++) {
  }

  return _len;
}

/**
 * @brief Count the digits of an integer in the given base
 */
cgraph_size_t cgraph_math_baslen(const cgraph_int_t data,
                                 const cgraph_int_t base) {
  cgraph_size_t len = 0;
  cgraph_int_t new_data = data;
  while (0 != new_data) {
    new_data = new_data / base;
    len += 1;
  }

  return len;
}

/**
 * @brief Convert a number from one base to another
 */
cgraph_int_t cgraph_math_chbase(cgraph_int_t *old, const cgraph_size_t old_len,
                                cgraph_int_t old_base, cgraph_int_t *new,
                                const cgraph_size_t new_len,
                                cgraph_int_t new_base) {
  cgraph_size_t len = 0;
  cgraph_size_t start = 0, i;
  cgraph_int_t num, res;
  if ((NULL == old) || (NULL == new)) {
    return len;
  }
  while ((start < old_len) && (len < new_len)) {
    for (res = 0, i = start; i < old_len; i++) {
      num = old[i] + res * old_base;
      res = num % new_base;
      old[i] = num / new_base;
    }
    new[len++] = res;
    while (0 == old[start]) {
      start++;
    }
  }

  return len;
}

/**
 * number = number,      number >= 0
 *          -number + 1, number < 0
 * for example, 1 = 0b00000001
 *             -1 = ~(0b00000001) + 1 = 0b11111111
 */
__INLINE__ cgraph_size_t cgraph_math_mod2(const cgraph_size_t x) {
  return ((cgraph_usize_t)x) & USIZE_C(1);
}

/**
 * @brief Compute a value modulo 3
 */
__INLINE__ cgraph_size_t cgraph_math_mod3(const cgraph_size_t x) {
  return (x % 3);
}

/**
 * @brief Compute the greatest common divisor (mathematical)
 */
cgraph_uint64_t cgraph_math_gcd(const cgraph_uint64_t x,
                                const cgraph_uint64_t y) {
  cgraph_uint64_t _x = x, _y = y;
  if (0 == _y) {
    _x = 0;
  } else {
    cgraph_uint64_t tmp;
    while (0 != _y) {
      tmp = _x;
      _x = _y;
      _y = tmp % _y;
    }
  }

  return _x;
}

/**
 * @brief Compute the least common multiple (mathematical)
 */
cgraph_uint64_t cgraph_math_lcm(const cgraph_uint64_t x,
                                const cgraph_uint64_t y) {
  cgraph_uint64_t gcd = cgraph_math_gcd(x, y);
  return (0 == gcd) ? 0 : ((1 == gcd) ? (x * y) : (x / gcd * y));
}

/**
 * @brief Compute a cyclic redundancy check value (mathematical)
 */
cgraph_uint64_t cgraph_math_crc(const cgraph_int_t bits,
                                const cgraph_uint64_t init,
                                const cgraph_uint64_t data,
                                const cgraph_uint64_t poly) {
  const cgraph_uint64_t mask = ~(UINT64_MASK << bits), msb = 1 << (bits - 1);
  cgraph_uint64_t res = init, temp = (data & res);

  CGRAPH_LOOP(i, 0, bits)
  res = ((res << 1) & mask) ^ (((res ^ temp) & msb) ? poly : UINT64_C(0));
  temp <<= 1;
  CGRAPH_LOOP_END

  return res & mask;
}

/**
 * @brief Rotate the unsigned value right (mathematical)
 */
__INLINE__ cgraph_uint64_t cgraph_math_rotr(const cgraph_int_t bits,
                                            const cgraph_uint64_t data) {
  return (data >> bits) | (data << (UINT64_BITS - bits));
}

/**
 * @brief Rotate the unsigned value left (mathematical)
 */
__INLINE__ cgraph_uint64_t cgraph_math_rotl(const cgraph_int_t bits,
                                            const cgraph_uint64_t data) {
  return (data << bits) | (data >> (UINT64_BITS - bits));
}

/**
 * @brief Rotate a bit field right by one bit, inverting the wrapped bit
 */
__INLINE__ cgraph_uint64_t cgraph_math_roundr(const cgraph_int_t bits,
                                              const cgraph_uint64_t data) {
  return (~(UINT64_MASK << bits)) & ((data >> 1) | ((~data) << (bits - 1)));
}

/**
 * @brief Rotate a bit field left by one bit, inverting the wrapped bit
 */
__INLINE__ cgraph_uint64_t cgraph_math_roundl(const cgraph_int_t bits,
                                              const cgraph_uint64_t data) {
  return (~(UINT64_MASK << bits)) & ((data << 1) | ((~data) >> (bits - 1)));
}

/**
 * @brief Reserved helper for a right shift fold; currently returns zero
 */
cgraph_uint64_t cgraph_math_lsfrr(const cgraph_int_t bits,
                                  const cgraph_uint64_t data) {
  return UINT64_C(0);
}

/**
 * @brief Reserved helper for a left shift fold; currently returns zero
 */
cgraph_uint64_t cgraph_math_lsfrl(const cgraph_int_t bits,
                                  const cgraph_uint64_t data) {
  return UINT64_C(0);
}

/**
 * @brief Check whether the value is prime (mathematical)
 */
cgraph_bool_t cgraph_math_isprime(const cgraph_int_t data) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  cgraph_int_t tmp;
  if (2 > data) {
    flag = CGRAPH_FALSE;
  } else if ((2 == data) || (3 == data)) {
    flag = CGRAPH_TRUE;
  } else if ((1 != (tmp = (data % 6))) && (5 != tmp)) {
    flag = CGRAPH_FALSE;
  } else {
    cgraph_int_t root = sqrt(data), i;
    for (i = 5; i <= root; i += 6) {
      if ((0 == (data % i)) || (0 == (data % (i + 2)))) {
        flag = CGRAPH_FALSE;
        break;
      }
    }
  }

  return flag;
}

/**
 * @brief Generate all primes below the given limit
 */
cgraph_size_t cgraph_math_primes(const cgraph_int_t data, cgraph_int_t *primes,
                                 cgraph_int_t *isprime) {
  cgraph_size_t counter = 0;
  cgraph_size_t j;
  if ((NULL == primes) || (NULL == isprime) || (0 >= data)) {
    goto CERROR;
  }
  CGRAPH_LOOP(i, 0, data)
  primes[i] = 0;
  isprime[i] = CGRAPH_TRUE;
  CGRAPH_LOOP_END
  CGRAPH_LOOP(i, 2, data)
  if (isprime[i] == CGRAPH_TRUE) {
    primes[counter++] = i;
  }
  for (j = 0; (j < counter) && (i * primes[j] < data); j++) {
    isprime[i * primes[j]] = CGRAPH_FALSE;
    if (i % primes[j] == 0) {
      break;
    }
  }
  CGRAPH_LOOP_END

  return counter;
CERROR:

  return 0;
}

/**
 * Collatz Conjecture:
 * x[i+1] = x[i] / 2, if x[i] % 2 == 0
 *          3 * x[i] + 1, if x[i] % 2 == 1
 */
#define CGRAPH_MATH_COLLATZ(x)                                                 \
  ((x)&UINT64_C(1) ? ((x) + ((x) << 1) + UINT64_C(1)) : ((x) >> 1))

/**
 * @brief Check whether the value follows the Collatz sequence (mathematical)
 */
cgraph_bool_t cgraph_math_iscollatz(const cgraph_uint64_t data,
                                    const cgraph_size_t iter) {
  const cgraph_size_t _iter =
      (SIZE_C(0) < iter) ? iter : CGRAPH_MATH_COLLATZ_MAX;
  cgraph_uint64_t _data = data;
  cgraph_size_t i = 0;
  for (; (1 < _data) && (i < _iter); i++) {
    _data = CGRAPH_MATH_COLLATZ(_data);
  }

  return CGRAPH_TEST(UINT64_C(1) == _data);
}

/**
 * @brief Fill a buffer with the Collatz sequence of an integer
 */
cgraph_uint64_t *cgraph_math_collatz(const cgraph_uint64_t data,
                                     cgraph_uint64_t *buffer,
                                     const cgraph_size_t bsize) {
  cgraph_size_t i = 0;
  cgraph_uint64_t _data = data;
  if ((NULL == buffer) || (SIZE_C(0) >= bsize)) {
    return buffer;
  }
  for (*buffer = _data; (1 < _data); i++) {
    _data = CGRAPH_MATH_COLLATZ(_data);
    *(++buffer) = _data;
    if (i < bsize) {
      buffer -= 1;
      break;
    }
  }

  return buffer;
}
#undef CGRAPH_MATH_COLLATZ

/**
 * @brief Convert agl to rad (mathematical)
 */
__INLINE__ cgraph_float64_t cgraph_math_agl2rad(const cgraph_float64_t angle) {
  return M_PI / 180.0 * angle;
}

/**
 * @brief Convert rad to agl (mathematical)
 */
__INLINE__ cgraph_float64_t cgraph_math_rad2agl(const cgraph_float64_t radian) {
  return 180.0 * M_1_PI * radian;
}

/**
 * @brief Round up to the nearest integer (mathematical)
 */
__INLINE__ cgraph_float64_t cgraph_math_ceil(const cgraph_float64_t x) {
  return ceil(x);
}

/**
 * @brief Round down to the nearest integer (mathematical)
 */
__INLINE__ cgraph_float64_t cgraph_math_floor(const cgraph_float64_t x) {
  return floor(x);
}

/**
 * @brief Compute the base-2 logarithm (mathematical)
 */
__INLINE__ cgraph_float64_t cgraph_math_log2(const cgraph_float64_t x) {
  return M_INVLN2 * log(x);
}

/**
 * @brief Compute the logarithm with the given base (mathematical)
 */
cgraph_float64_t cgraph_math_logn(const cgraph_float64_t n,
                                  const cgraph_float64_t x) {
  return log(x) / log(n);
}

/**
 * @brief Compute the four-quadrant arctangent
 */
cgraph_float64_t cgraph_math_atan2(const cgraph_float64_t x,
                                   const cgraph_float64_t y) {
  return atan2(x, y);
}

/**
 * @brief Compute the arctangent scaled by 2/pi
 */
cgraph_float64_t cgraph_math_2pixatan2(const cgraph_float64_t x,
                                       const cgraph_float64_t y) {
  return M_2_PI * atan2(x, y);
}

/**
 * @brief Count occurrences of a digit in a decimal integer
 */
cgraph_size_t cgraph_math_deccnt(const cgraph_int_t x, const cgraph_int_t n) {
  cgraph_size_t cnt = 0;
  cgraph_int_t _x = x;
  if ((0 >= x) || (0 > n) || (9 < n)) {
    return cnt;
  }
  for (; 0 < _x; _x /= 10) {
    if (n == (_x % 10)) {
      cnt += 1;
    }
  }

  return cnt;
}

/**
 * @brief Count occurrences of a digit in all numbers from 0 through x
 */
cgraph_size_t cgraph_math_rdeccnt(const cgraph_int_t x, const cgraph_int_t n) {
  cgraph_size_t cnt = 0;
  cgraph_int_t _x = x, base = 1;
  if ((0 >= x) || (0 > n) || (9 < n)) {
    return cnt;
  }
  for (; 0 < _x; base *= 10) {
    cgraph_int_t weight = _x % 10;
    _x /= 10;
    cnt += _x * base;
    if (n == weight) {
      cnt += (n % base) + 1;
    } else if (n < weight) {
      cnt += base;
    }
  }

  return cnt;
}

/**
 * @brief Return the significant bit length (mathematical)
 */
cgraph_int_t cgraph_math_abitlen(const cgraph_uint_t data) {
  cgraph_int_t res = 0, _data = data;
  while (_data) {
    _data >>= 1;
    res++;
  }

  return (0 == res) ? 1 : res;
}

/**
 * @brief Check whether an integer is a power of two
 */
__INLINE__ cgraph_bool_t cgraph_math_ispow2i(const cgraph_int_t x) {
  return CGRAPH_TEST((0 < x) && (0 == (x & (x - 1))));
}

/**
 * @brief Compute two raised to the given integer power
 */
__INLINE__ cgraph_int_t cgraph_math_pow2i(const cgraph_int_t n) {
  return ((0 <= n) && (n < (cgraph_int_t)(8 * sizeof(cgraph_int_t) - 1)))
             ? (cgraph_int_t)((cgraph_uint_t)1 << n)
             : 0;
}

/**
 * @brief Compute the integer base-2 logarithm
 */
cgraph_int_t cgraph_math_log2i(const cgraph_int_t x) {
  cgraph_int_t res = 0, _x = x;
  while (1 < _x) {
    _x >>= 1;
    res++;
  }

  return res;
}

/**
 * @brief Compute the integer power-of-two modulus
 */
__INLINE__ cgraph_int_t cgraph_math_mod2i(const cgraph_int_t x) {
  return (x & 0x01U);
}

/**
 * @brief Reduce an integer modulo two raised to the given power
 */
__INLINE__ cgraph_int_t cgraph_math_rmod2i(const cgraph_int_t x,
                                           const cgraph_int_t n) {
  if (0 >= n) {
    return 0;
  }
  if (n >= (cgraph_int_t)(8 * sizeof(cgraph_int_t))) {
    return x;
  }
  return (cgraph_int_t)((cgraph_uint_t)x &
                        ((((cgraph_uint_t)1) << n) - 1));
}

/**
 * @brief Convert binary to gray (mathematical)
 */
__INLINE__ cgraph_uint_t cgraph_math_bin2gray(const cgraph_uint_t data) {
  return (data ^ (data >> 1));
}

/**
 * @brief Convert gray to binary (mathematical)
 */
__INLINE__ cgraph_uint_t cgraph_math_gray2bin(const cgraph_uint_t data) {
  cgraph_uint_t res = data, shift;
  for (shift = 1; shift < UINT_BITS; shift <<= 1) {
    res ^= (res >> shift);
  }

  return res;
}

/**
 * @brief Convert int to BCD (mathematical)
 */
__INLINE__ cgraph_uint_t cgraph_math_int2bcd(const cgraph_uint_t data) {
  cgraph_uint_t res = UINT_C(0), value = data;
  CGRAPH_LOOP(i, 0, UINT_BITS >> 2)
  res |= (value % 10) << (i << 2);
  value /= 10;
  CGRAPH_LOOP_END

  return res;
}

/**
 * @brief Convert BCD to int (mathematical)
 */
__INLINE__ cgraph_uint_t cgraph_math_bcd2int(const cgraph_uint_t data) {
  cgraph_uint_t res = UINT_C(0);
  CGRAPH_RLOOP(i, (UINT_BITS >> 2) - 1, -1)
  res = res * 10 + ((data >> (i << 2)) & 0x0F);
  CGRAPH_LOOP_END

  return res;
}

/**
 * @brief Round a positive integer up to the next power of two
 */
cgraph_int_t cgraph_math_ceili_pow2(const cgraph_int_t x) {
  cgraph_int_t res = 1;
  if (0 >= x) {
    return 0;
  }
  while (res < x) {
    if (res > (CGRAPH_INT_MAX / 2)) {
      return 0;
    }
    res <<= 1;
  }

  return res;
}

/**
 * @brief Compute the ceiling of an integer division
 */
__INLINE__ cgraph_int_t cgraph_math_ceili(const cgraph_int_t x,
                                          const cgraph_int_t y) {
  return (x + y - 1) / y;
}

/**
 * @brief Compute the floor of an integer division
 */
__INLINE__ cgraph_int_t cgraph_math_floori(const cgraph_int_t x,
                                           const cgraph_int_t y) {
  return x / y;
}

/**
 * @brief Raise an integer to a non-negative integer power
 */
cgraph_int_t cgraph_math_powi(const cgraph_int_t x, const cgraph_int_t n) {
  cgraph_int_t res = 1, _x = x, _n = n;
  while (0 < _n) {
    if (1 & _n) {
      res *= _x;
    }
    _n >>= 1;
    _x *= _x;
  }

  return res;
}

/**
 * @brief Raise an integer to a non-negative power modulo mod
 */
cgraph_int_t cgraph_math_powi_modi(const cgraph_int_t x, const cgraph_int_t n,
                                   const cgraph_int_t mod) {
  cgraph_int_t res = 1, _x = x, _n = n;
  while (0 < _n) {
    if (1 & _n) {
      res = (res * _x) % mod;
    }
    _n >>= 1;
    _x = (_x * _x) % mod;
  }

  return res % mod;
}

/**
 * @brief Multiply two integers using bitwise doubling
 */
cgraph_int_t cgraph_math_muli(const cgraph_int_t x, const cgraph_int_t y) {
  cgraph_int_t res = 0, _x = x, _y = y;
  while (0 < _y) {
    if (1 & _y) {
      res += _x;
    }
    _x <<= 1;
    _y >>= 1;
  }

  return res;
}

/**
 * @brief Multiply two integers modulo mod using bitwise doubling
 */
cgraph_int_t cgraph_math_muli_modi(const cgraph_int_t x, const cgraph_int_t y,
                                   const cgraph_int_t mod) {
  cgraph_int_t res = 0, _x = x, _y = y;
  while (0 < _y) {
    if (1 & _y) {
      res = (res + _x) % mod;
    }
    _x = (_x << 1) % mod;
    _y >>= 1;
  }

  return res % mod;
}

/**
 * @brief Register a NaN spelling for math parsing (currently a no-op)
 */
void cgraph_math_addnan(const cgraph_char_t *str) {}

/**
 * @brief Remove a registered NaN spelling (currently a no-op)
 */
void cgraph_math_delnan(void) {}

/**
 * @brief Check whether a string denotes NaN
 */
cgraph_bool_t cgraph_math_isnan(const cgraph_char_t *str) {

  return CGRAPH_FALSE;
}

/**
 * @brief Register an infinity spelling for math parsing (currently a no-op)
 */
void cgraph_math_addinf(const cgraph_char_t *str) {}

/**
 * @brief Remove a registered infinity spelling (currently a no-op)
 */
void cgraph_math_delinf(void) {}

/**
 * @brief Check whether a string denotes infinity
 */
cgraph_bool_t cgraph_math_isinf(const cgraph_char_t *str) {
  return CGRAPH_FALSE;
}

/**
 * Function : sigmoid
 * Express  : f(x) = 1.0 / (1.0 + exp(-x))
 */
cgraph_float64_t cgraph_math_sigmoid(const cgraph_float64_t x) {
  return 1.0 / (1.0 + exp(-1.0 * x));
}

/**
 * Function : tanh
 * Express  : f(x) = tanh(x)
 *                 = (exp(x) - exp(-x)) / (exp(x) + exp(-x)))
 *                 = 2.0 / (1.0 + exp(-2.0*x)) - 1.0
 */
cgraph_float64_t cgraph_math_tanh(const cgraph_float64_t x) {
  return (2.0 / (1.0 + exp(-2.0 * x)) - 1.0);
}

/**
 * Function : ReLU
 * Express  : f(x) = max{x, 0.0}
 */
cgraph_float64_t cgraph_math_relu(const cgraph_float64_t x) {
  return ((0.0 < x) ? x : 0.0);
}

/**
 * Function : Leaky ReLU
 * Express  : f(x) = x, if x > 0.0
 *                 = a * x, if x <= 0.0
 */
cgraph_float64_t cgraph_math_leaky_relu(const cgraph_float64_t x,
                                        const cgraph_float64_t a) {
  return ((0.0 < x) ? x : (a * x));
}

/**
 * Function : ELU
 * Express  : f(x) = x, if x > 0.0
 *                 = a * (exp(x) - 1.0), if x <= 0.0
 */
cgraph_float64_t cgraph_math_elu(const cgraph_float64_t x,
                                 const cgraph_float64_t a) {
  return ((0.0 < x) ? x : (a * (exp(x) - 1.0)));
}

/**
 * Function : PReLU
 * Express  : f(x) = x, if x > 0.0
 *                 = a * x, if x <= 0.0
 */
cgraph_float64_t cgraph_math_prelu(const cgraph_float64_t x,
                                   const cgraph_float64_t a) {
  return ((0.0 < x) ? x : (a * x));
}

/**
 * Function : Swish
 * Express  : f(x) = x * sigmoid(x)
 */
cgraph_float64_t cgraph_math_swish(const cgraph_float64_t x) {
  return x * cgraph_math_sigmoid(x);
}

/**
 * Function : Softplus
 * Express : f(x) = ln(1.0 + exp(x))
 */
cgraph_float64_t cgraph_math_softplus(const cgraph_float64_t x) {
  return log(1.0 + exp(x));
}

/**
 * | type | A bits | R bits | G bits | B bits | mask | maximum |
 * | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
 * | RGB555 | 0 | 5 | 5 | 5 | 0x7FFF | 32767 |
 * | RGB565 | 0 | 5 | 6 | 5 | 0xFFFF | 65535 |
 * | RGB4444 | 4 | 4 | 4 | 4 | 0xFFFF | 65535 |
 * | RGB1555 | 1 | 5 | 5 | 5 | 0xFFFF | 65535 |
 * | RGB24 | 0 | 8 | 8 | 8 | 0xFFFFFF | 16581375 |
 * | RGB32 | 8 | 8 | 8 | 8 | 0xFFFFFFFF | 4294967295 |
 * | RGB2TTT | 2 | 10 | 10 | 10 | 0xFFFFFFFF | 4294967295 |
 **/

#define RGB_MASK UINT32_C(0xFFFFFF)
#define RGB_IMASK UINT32_C(0xFF)
#define RGB_MIN UINT32_C(0x00)
#define RGB_MAX RGB_MASK
#define RGB_DECLEN (8)
#define RGB_HEXLEN (6)

#define RGB555_MASK UINT32_C(0x7FFF)
#define RGB15_MASK RGB555_MASK
#define RGB565_MASK UINT32_C(0xFFFF)
#define RGB4444_MASK UINT32_C(0xFFFF)
#define RGB1555_MASK UINT32_C(0xFFFF)
#define RGB16_MASK UINT32_C(0xFFFF)
#define RGB24_MASK UINT32_C(0xFFFFFF)
#define RGB32_MASK UINT32_C(0xFFFFFFFF)
#define RGB2TTT_MASK UINT32_C(0xFFFFFFFF)

/**
 * @brief Return the channel mask for a color format
 */
__INLINE__ cgraph_color_t cgraph_math_rgbmask(cgraph_ctype_t ctype) {
  cgraph_color_t mask = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    mask = RGB15_MASK; /** 15-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB565:
  case CGRAPH_MATH_RGB4444:
  case CGRAPH_MATH_RGB1555: {
    mask = RGB16_MASK; /** 16-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB24: {
    mask = RGB24_MASK; /** 24-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB32:
  case CGRAPH_MATH_RGB2TTT: {
    mask = RGB32_MASK; /** 32-bit RGB */
    break;
  }
  default: {
    break;
  }
  }

  return mask;
}

/**
 * @brief Return the number of bits in a color format
 */
__INLINE__ cgraph_size_t cgraph_math_rgbbits(cgraph_ctype_t ctype) {
  cgraph_size_t bits = 0;
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    bits = 15; /** 15-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB565:
  case CGRAPH_MATH_RGB4444:
  case CGRAPH_MATH_RGB1555: {
    bits = 16; /** 16-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB24: {
    bits = 24; /** 24-bit RGB */
    break;
  }
  case CGRAPH_MATH_RGB32:
  case CGRAPH_MATH_RGB2TTT: {
    bits = 32; /** 32-bit RGB */
    break;
  }
  default: {
    break;
  }
  }

  return bits;
}

typedef union {
  cgraph_color_t data;
  struct {
    cgraph_color_t b : 8;
    cgraph_color_t g : 8;
    cgraph_color_t r : 8;
    cgraph_color_t a : 8;
  } rgb32;
  struct {
    cgraph_color_t b : 10;
    cgraph_color_t g : 10;
    cgraph_color_t r : 10;
    cgraph_color_t a : 2;
  } rgb2ttt;
  struct {
    cgraph_color_t b : 5;
    cgraph_color_t g : 6;
    cgraph_color_t r : 5;
    cgraph_color_t : 16;
  } rgb565;
  struct {
    cgraph_color_t b : 4;
    cgraph_color_t g : 4;
    cgraph_color_t r : 4;
    cgraph_color_t a : 4;
    cgraph_color_t : 16;
  } rgb4444;
  struct {
    cgraph_color_t b : 5;
    cgraph_color_t g : 5;
    cgraph_color_t r : 5;
    cgraph_color_t a : 1;
    cgraph_color_t : 16;
  } rgb1555;
} cgraph_rgb_t;

#define UINT2RGB(x) (*(cgraph_rgb_t *)&(x))
#define RGB2UINT(x) (x).data

#define RGB32(x) UINT2RGB(x).rgb32
#define RGB32_B(x) RGB32(x).b
#define RGB32_G(x) RGB32(x).g
#define RGB32_R(x) RGB32(x).r
#define RGB32_A(x) RGB32(x).a

#define RGB24(x) RGB32(x)
#define RGB24_B(x) RGB24(x).b
#define RGB24_G(x) RGB24(x).g
#define RGB24_R(x) RGB24(x).r
#define RGB24_A(x) UINT32_C(0)

#define RGB2TTT(x) UINT2RGB(x).rgb2ttt
#define RGB2TTT_B(x) RGB2TTT(x).b
#define RGB2TTT_G(x) RGB2TTT(x).g
#define RGB2TTT_R(x) RGB2TTT(x).r
#define RGB2TTT_A(x) RGB2TTT(x).a

#define RGB4444(x) UINT2RGB(x).rgb4444
#define RGB4444_B(x) RGB4444(x).b
#define RGB4444_G(x) RGB4444(x).g
#define RGB4444_R(x) RGB4444(x).r
#define RGB4444_A(x) RGB4444(x).a

#define RGB565(x) UINT2RGB(x).rgb565
#define RGB565_B(x) RGB565(x).b
#define RGB565_G(x) RGB565(x).g
#define RGB565_R(x) RGB565(x).r
#define RGB565_A(x) UINT32_C(0)

#define RGB1555(x) UINT2RGB(x).rgb1555
#define RGB1555_B(x) RGB1555(x).b
#define RGB1555_G(x) RGB1555(x).g
#define RGB1555_R(x) RGB1555(x).r
#define RGB1555_A(x) RGB1555(x).a

#define RGB555(x) RGB1555(x)
#define RGB555_B(x) RGB555(x).b
#define RGB555_G(x) RGB555(x).g
#define RGB555_R(x) RGB555(x).r
#define RGB555_A(x) UINT32_C(0)

static struct {
  cgraph_char_t _s[1];
  cgraph_char_t data[14];
  cgraph_char_t _t[1];
} cgraph_rgb_hex = {
    {'#'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
    {'\0'}};
#define CGRAPH_RGB_BUFFER ((cgraph_char_t *)&(cgraph_rgb_hex.data[0]))

/**
 * @brief Check whether a color has bits outside its format mask
 */
__INLINE__ cgraph_bool_t cgraph_math_colchk(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
  return CGRAPH_TEST((~cgraph_math_rgbmask(ctype)) & color);
}

/**
 * @brief Mask a color to the bit width of its format
 */
__INLINE__ cgraph_color_t cgraph_math_colfmt(const cgraph_ctype_t ctype,
                                             const cgraph_color_t color) {
  return (cgraph_math_rgbmask(ctype) & color);
}

/**
 * @brief Convert RGB to a (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_rgb2a(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
#define MATH_RGB2A(r, g, b) (((r) + (g) + (b)) / 3)
  cgraph_color_t a = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    a = MATH_RGB2A(RGB555_R(color), RGB555_B(color), RGB555_G(color));
    break;
  }
  case CGRAPH_MATH_RGB565: {
    a = MATH_RGB2A(RGB565_R(color), RGB565_B(color), RGB565_G(color));
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    a = RGB4444_A(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    a = RGB1555_A(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    a = MATH_RGB2A(RGB24_R(color), RGB24_B(color), RGB24_G(color));
    break;
  }
  case CGRAPH_MATH_RGB32: {
    a = RGB32_A(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    a = RGB2TTT_A(color);
    break;
  }
  default: {
    break;
  }
  }

  return a;
#undef MATH_RGB2A
}

/**
 * @brief Convert RGB to GBR (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_rgb2gbr(const cgraph_ctype_t ctype,
                                              const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    RGB555_R(res) = RGB555_B(color);
    RGB555_G(res) = RGB555_G(color);
    RGB555_B(res) = RGB555_R(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    RGB565_R(res) = RGB565_B(color);
    RGB565_G(res) = RGB565_G(color);
    RGB565_B(res) = RGB565_R(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    RGB4444_A(res) = RGB4444_B(color);
    RGB4444_R(res) = RGB4444_G(color);
    RGB4444_G(res) = RGB4444_R(color);
    RGB4444_B(res) = RGB4444_A(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    RGB1555_A(res) = RGB1555_B(color);
    RGB1555_R(res) = RGB1555_G(color);
    RGB1555_G(res) = RGB1555_R(color);
    RGB1555_B(res) = RGB1555_A(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    RGB24_R(res) = RGB24_B(color);
    RGB24_G(res) = RGB24_G(color);
    RGB24_B(res) = RGB24_R(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    RGB32_A(res) = RGB32_B(color);
    RGB32_R(res) = RGB32_G(color);
    RGB32_G(res) = RGB32_R(color);
    RGB32_B(res) = RGB32_A(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    RGB2TTT_A(res) = RGB2TTT_B(color);
    RGB2TTT_R(res) = RGB2TTT_G(color);
    RGB2TTT_G(res) = RGB2TTT_R(color);
    RGB2TTT_B(res) = RGB2TTT_A(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert RGB to BGR (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_rgb2bgr(const cgraph_ctype_t ctype,
                                              const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    RGB555_R(res) = RGB555_G(color);
    RGB555_G(res) = RGB555_B(color);
    RGB555_B(res) = RGB555_R(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    RGB565_R(res) = RGB565_G(color);
    RGB565_G(res) = RGB565_B(color);
    RGB565_B(res) = RGB565_R(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    RGB4444_A(res) = RGB4444_R(color);
    RGB4444_R(res) = RGB4444_G(color);
    RGB4444_G(res) = RGB4444_B(color);
    RGB4444_B(res) = RGB4444_A(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    RGB1555_A(res) = RGB1555_R(color);
    RGB1555_R(res) = RGB1555_G(color);
    RGB1555_G(res) = RGB1555_B(color);
    RGB1555_B(res) = RGB1555_A(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    RGB24_R(res) = RGB24_G(color);
    RGB24_G(res) = RGB24_B(color);
    RGB24_B(res) = RGB24_R(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    RGB32_A(res) = RGB32_R(color);
    RGB32_R(res) = RGB32_G(color);
    RGB32_G(res) = RGB32_B(color);
    RGB32_B(res) = RGB32_A(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    RGB2TTT_A(res) = RGB2TTT_R(color);
    RGB2TTT_R(res) = RGB2TTT_G(color);
    RGB2TTT_G(res) = RGB2TTT_B(color);
    RGB2TTT_B(res) = RGB2TTT_A(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert ARGB to color (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_argb2col(const cgraph_ctype_t ctype,
                                               const cgraph_color_t a,
                                               const cgraph_color_t r,
                                               const cgraph_color_t g,
                                               const cgraph_color_t b) {
  cgraph_color_t color = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    RGB555_R(color) = r;
    RGB555_G(color) = g;
    RGB555_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB565: {
    RGB565_R(color) = r;
    RGB565_G(color) = g;
    RGB565_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    RGB4444_A(color) = a;
    RGB4444_R(color) = r;
    RGB4444_G(color) = g;
    RGB4444_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    RGB1555_A(color) = a;
    RGB1555_R(color) = r;
    RGB1555_G(color) = g;
    RGB1555_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB24: {
    RGB24_R(color) = r;
    RGB24_G(color) = g;
    RGB24_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB32: {
    RGB32_A(color) = a;
    RGB32_R(color) = r;
    RGB32_G(color) = g;
    RGB32_B(color) = b;
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    RGB2TTT_A(color) = a;
    RGB2TTT_R(color) = r;
    RGB2TTT_G(color) = g;
    RGB2TTT_B(color) = b;
    break;
  }
  default: {
    break;
  }
  }

  return color;
}

#define RGB2A(r, g, b)                                                         \
  ((RGB_R2A * (r) + RGB_G2A * (g) + RGB_B2A * (b) + RGB_HAW) / RGB_AW)

/** alpha = 0.299r + 0.587g + 0.114b */
__INLINE__ cgraph_color_t cgraph_math_rgb2argb_gray(const cgraph_ctype_t ctype,
                                                    const cgraph_color_t r,
                                                    const cgraph_color_t g,
                                                    const cgraph_color_t b) {
#define RGB_R2A (299)
#define RGB_G2A (587)
#define RGB_B2A (114)
#define RGB_AW (1000)
#define RGB_HAW (RGB_AW / 2)
  return cgraph_math_argb2col(ctype, RGB2A(r, g, b), r, g, b);
#undef RGB_R2A
#undef RGB_G2A
#undef RGB_B2A
#undef RGB_AW
#undef RGB_HAW
}

/** alpha = 0.3r + 0.59g + 0.11b */
__INLINE__ cgraph_color_t cgraph_math_rgb2argb_y(const cgraph_ctype_t ctype,
                                                 const cgraph_color_t r,
                                                 const cgraph_color_t g,
                                                 const cgraph_color_t b) {
#define RGB_R2A (30)
#define RGB_G2A (59)
#define RGB_B2A (11)
#define RGB_AW (100)
#define RGB_HAW (RGB_AW / 2)
  return cgraph_math_argb2col(ctype, RGB2A(r, g, b), r, g, b);
#undef RGB_R2A
#undef RGB_G2A
#undef RGB_B2A
#undef RGB_AW
#undef RGB_HAW
}

/**
 * @brief Convert color to a (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_col2a(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    res = RGB555_A(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    res = RGB565_A(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    res = RGB4444_A(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    res = RGB1555_A(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    res = RGB24_A(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    res = RGB32_A(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    res = RGB2TTT_A(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert color to r (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_col2r(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    res = RGB555_R(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    res = RGB565_R(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    res = RGB4444_R(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    res = RGB1555_R(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    res = RGB24_R(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    res = RGB32_R(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    res = RGB2TTT_R(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert color to g (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_col2g(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    res = RGB555_G(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    res = RGB565_G(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    res = RGB4444_G(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    res = RGB1555_G(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    res = RGB24_G(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    res = RGB32_G(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    res = RGB2TTT_G(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert color to b (mathematical)
 */
__INLINE__ cgraph_color_t cgraph_math_col2b(const cgraph_ctype_t ctype,
                                            const cgraph_color_t color) {
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    res = RGB555_B(color);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    res = RGB565_B(color);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    res = RGB4444_B(color);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    res = RGB1555_B(color);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    res = RGB24_B(color);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    res = RGB32_B(color);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    res = RGB2TTT_B(color);
    break;
  }
  default: {
    break;
  }
  }

  return res;
}

/**
 * @brief Convert color to decimal (mathematical)
 */
const cgraph_char_t *cgraph_math_col2dec(const cgraph_ctype_t ctype,
                                         const cgraph_color_t color) {
  cgraph_char_t *cstr = CGRAPH_RGB_BUFFER;
  cgraph_color_t value = color;
  cgraph_char_t *c = cstr + RGB_DECLEN;
  *c = '\0';
  CGRAPH_LOOP(i, 0, RGB_DECLEN)
  *(--c) = cgraph_math_dec2hex(value % 10);
  value /= 10;
  CGRAPH_LOOP_END

  return CGRAPH_RGB_BUFFER;
}

/**
 * @brief Convert color to hexadecimal (mathematical)
 */
const cgraph_char_t *cgraph_math_col2hex(const cgraph_ctype_t ctype,
                                         const cgraph_color_t color) {
  cgraph_char_t *cstr = CGRAPH_RGB_BUFFER;
  cgraph_color_t value = color;
  cgraph_char_t *c = cstr + RGB_HEXLEN;
  *c = '\0';
  CGRAPH_LOOP(i, 0, RGB_HEXLEN)
  *(--c) = cgraph_math_dec2hex(value & UINT32_C(0xF));
  value >>= 4;
  CGRAPH_LOOP_END

  return CGRAPH_RGB_BUFFER;
}

/**
 * @brief Convert decimal to color (mathematical)
 */
cgraph_color_t cgraph_math_dec2col(const cgraph_ctype_t ctype,
                                   const cgraph_char_t *color) {
  cgraph_color_t res = RGB_MIN;
  cgraph_size_t i = 0;
  cgraph_char_t *c = (cgraph_char_t *)color;
  if (CGRAPH_ISNSTR(color)) {
    return res;
  }
  if ('#' == *c) {
    c += 1;
  }
  for (; i < RGB_DECLEN; i++) {
    if (CGRAPH_FALSE == cgraph_math_isdec(c[i])) {
      break;
    }
    res = (res * 10) + cgraph_math_dec2dec(c[i]);
  }
  if (!((RGB_MAX < res) || ('\0' != c[i]))) {
    return res;
  }
  res = RGB_MIN;

  return res;
}

/**
 * @brief Convert hexadecimal to color (mathematical)
 */
cgraph_color_t cgraph_math_hex2col(const cgraph_ctype_t ctype,
                                   const cgraph_char_t *color) {
  cgraph_color_t res = RGB_MIN;
  cgraph_size_t i = 0;
  cgraph_char_t *c = (cgraph_char_t *)color;
  if (CGRAPH_ISNSTR(color)) {
    return res;
  }
  if ('#' == *c) {
    c += 1;
  }
  for (; i < RGB_HEXLEN; i++) {
    if (CGRAPH_FALSE == cgraph_math_ishex(c[i])) {
      break;
    }
    res = (res << 4) + cgraph_math_hex2dec(c[i]);
  }
  if (!((RGB_HEXLEN < i) || ('\0' != c[i]))) {
    return res;
  }
  res = RGB_MIN;

  return res;
}

/**
 * @brief Linearly interpolate between two colors
 */
cgraph_color_t cgraph_math_lerpcolor(const cgraph_ctype_t ctype,
                                     const cgraph_color_t s,
                                     const cgraph_color_t e,
                                     const cgraph_int_t times,
                                     const cgraph_int_t step) {
#define COLOR_LERP(x, y, t, s) ((x) + ((y) - (x)) * (s) / (t))
  cgraph_color_t res = UINT32_C(0);
  switch (ctype) {
  case CGRAPH_MATH_RGB555: {
    RGB555_R(res) = COLOR_LERP(RGB555_R(s), RGB555_R(e), times, step);
    RGB555_G(res) = COLOR_LERP(RGB555_G(s), RGB555_G(e), times, step);
    RGB555_B(res) = COLOR_LERP(RGB555_B(s), RGB555_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB565: {
    RGB565_R(res) = COLOR_LERP(RGB565_R(s), RGB565_R(e), times, step);
    RGB565_G(res) = COLOR_LERP(RGB565_G(s), RGB565_G(e), times, step);
    RGB565_B(res) = COLOR_LERP(RGB565_B(s), RGB565_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB4444: {
    RGB4444_A(res) = COLOR_LERP(RGB4444_A(s), RGB4444_A(e), times, step);
    RGB4444_R(res) = COLOR_LERP(RGB4444_R(s), RGB4444_R(e), times, step);
    RGB4444_G(res) = COLOR_LERP(RGB4444_G(s), RGB4444_G(e), times, step);
    RGB4444_B(res) = COLOR_LERP(RGB4444_B(s), RGB4444_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB1555: {
    RGB1555_A(res) = COLOR_LERP(RGB1555_A(s), RGB1555_A(e), times, step);
    RGB1555_R(res) = COLOR_LERP(RGB1555_R(s), RGB1555_R(e), times, step);
    RGB1555_G(res) = COLOR_LERP(RGB1555_G(s), RGB1555_G(e), times, step);
    RGB1555_B(res) = COLOR_LERP(RGB1555_B(s), RGB1555_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB24: {
    RGB24_R(res) = COLOR_LERP(RGB24_R(s), RGB24_R(e), times, step);
    RGB24_G(res) = COLOR_LERP(RGB24_G(s), RGB24_G(e), times, step);
    RGB24_B(res) = COLOR_LERP(RGB24_B(s), RGB24_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB32: {
    RGB32_A(res) = COLOR_LERP(RGB32_A(s), RGB32_A(e), times, step);
    RGB32_R(res) = COLOR_LERP(RGB32_R(s), RGB32_R(e), times, step);
    RGB32_G(res) = COLOR_LERP(RGB32_G(s), RGB32_G(e), times, step);
    RGB32_B(res) = COLOR_LERP(RGB32_B(s), RGB32_B(e), times, step);
    break;
  }
  case CGRAPH_MATH_RGB2TTT: {
    RGB2TTT_A(res) = COLOR_LERP(RGB2TTT_A(s), RGB2TTT_A(e), times, step);
    RGB2TTT_R(res) = COLOR_LERP(RGB2TTT_R(s), RGB2TTT_R(e), times, step);
    RGB2TTT_G(res) = COLOR_LERP(RGB2TTT_G(s), RGB2TTT_G(e), times, step);
    RGB2TTT_B(res) = COLOR_LERP(RGB2TTT_B(s), RGB2TTT_B(e), times, step);
    break;
  }
  default: {
    break;
  }
  }

  return res;
#undef COLOR_LERP
}
