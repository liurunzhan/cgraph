#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cgraph_base.h"
#include "cgraph_int32.h"

/** object cgraph_time_t header */
#include "cgraph_time.h"

/** @brief template module */
#include "template_data.ct"

/** @brief common apis */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE cthis) {
  if (TIME_ISTYPE0(cthis)) {
    return FUNCTION(NAME, fprint0)(fp, cthis);
  }
  return FUNCTION(NAME, fprint1)(fp, cthis);
}

/**
 * @brief Format the value into a character buffer for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE cthis) {
  if (TIME_ISTYPE0(cthis)) {
    return FUNCTION(NAME, snprint0)(cbuf, size, cthis);
  }
  return FUNCTION(NAME, snprint1)(cbuf, size, cthis);
}

/**
 * @brief Compute a hash of the value for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, hash)(const TYPE cthis) {
  cgraph_size_t hash = USIZE_C(0);
  if (TIME_ISTYPE0(cthis)) {
    hash = FUNCTION(NAME, hash0)(cthis);
  } else {
    hash = FUNCTION(NAME, hash1)(cthis);
  }

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  if (TIME_ISTYPE0(cthis)) {
    flag = FUNCTION(NAME, check0)(cthis);
  } else {
    flag = FUNCTION(NAME, check1)(cthis);
  }

  return flag;
}

/**
 * @brief Return the zero value for cgraph_time_t
 */
TYPE FUNCTION(NAME, zero)(void) { return FUNCTION(NAME, zero0)(); }

/**
 * @brief Return the one value for cgraph_time_t
 */
TYPE FUNCTION(NAME, one)(void) { return FUNCTION(NAME, one0)(); }

/**
 * @brief Return a value filled with ones for cgraph_time_t
 */
TYPE FUNCTION(NAME, ones)(void) { return FUNCTION(NAME, ones0)(); }

/**
 * @brief Generate a random value for cgraph_time_t
 */
TYPE FUNCTION(NAME, rand)(void) { return FUNCTION(NAME, rand0)(); }

/**
 * @brief Check whether the value is zero for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, iszero)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (TIME_ISTYPE0(cthis)) {
    flag = FUNCTION(NAME, iszero0)(cthis);
  } else {
    flag = FUNCTION(NAME, iszero1)(cthis);
  }

  return flag;
}

/**
 * @brief Check whether the value is one for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, isone)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (TIME_ISTYPE0(cthis)) {
    flag = FUNCTION(NAME, isone0)(cthis);
  } else {
    flag = FUNCTION(NAME, isone1)(cthis);
  }

  return flag;
}

/**
 * @brief Return the sign bit information for cgraph_time_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE cthis) {
  cgraph_int_t flag;
  if (TIME_ISTYPE0(cthis)) {
    flag = FUNCTION(NAME, signbit0)(cthis);
  } else {
    flag = FUNCTION(NAME, signbit1)(cthis);
  }

  return flag;
}

/**
 * @brief Compare two values for equality for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, eq)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return flag;
  }
  if (TIME_ISTYPE0(x)) {
    flag = FUNCTION(NAME, eq0)(x, y);
  } else {
    flag = FUNCTION(NAME, eq1)(x, y);
  }

  return flag;
}

/**
 * @brief Check whether the first value is greater than the second for
 *        cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, gt)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return flag;
  }
  if (TIME_ISTYPE0(x)) {
    flag = FUNCTION(NAME, gr0)(x, y);
  } else {
    flag = FUNCTION(NAME, gr1)(x, y);
  }

  return flag;
}

/**
 * @brief Round up to the nearest integer for cgraph_time_t
 */
TYPE FUNCTION(NAME, ceil)(const TYPE x) { return x; }

/**
 * @brief Round down to the nearest integer for cgraph_time_t
 */
TYPE FUNCTION(NAME, floor)(const TYPE x) { return x; }

/**
 * @brief Raise a value to the given power for cgraph_time_t
 */
TYPE FUNCTION(NAME, pow)(const TYPE x, const TYPE y) { return x; }

/**
 * @brief Compute the sine for cgraph_time_t
 */
TYPE FUNCTION(NAME, sin)(const TYPE x) { return x; }

/**
 * @brief Compute the cosine for cgraph_time_t
 */
TYPE FUNCTION(NAME, cos)(const TYPE x) { return x; }

/**
 * @brief Compute the tangent for cgraph_time_t
 */
TYPE FUNCTION(NAME, tan)(const TYPE x) { return x; }

/**
 * @brief Compute the arcsine for cgraph_time_t
 */
TYPE FUNCTION(NAME, asin)(const TYPE x) { return x; }

/**
 * @brief Compute the arccosine for cgraph_time_t
 */
TYPE FUNCTION(NAME, acos)(const TYPE x) { return x; }

/**
 * @brief Compute the arctangent for cgraph_time_t
 */
TYPE FUNCTION(NAME, atan)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic sine for cgraph_time_t
 */
TYPE FUNCTION(NAME, sinh)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic cosine for cgraph_time_t
 */
TYPE FUNCTION(NAME, cosh)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic tangent for cgraph_time_t
 */
TYPE FUNCTION(NAME, tanh)(const TYPE x) { return x; }

/**
 * @brief Compute the natural logarithm for cgraph_time_t
 */
TYPE FUNCTION(NAME, log)(const TYPE x) { return x; }

/**
 * @brief Compute the base-2 logarithm for cgraph_time_t
 */
TYPE FUNCTION(NAME, log2)(const TYPE x) { return x; }

/**
 * @brief Compute the base-10 logarithm for cgraph_time_t
 */
TYPE FUNCTION(NAME, log10)(const TYPE x) { return x; }

/**
 * @brief Compute the exponential for cgraph_time_t
 */
TYPE FUNCTION(NAME, exp)(const TYPE x) { return x; }

/**
 * @brief Compute the square root for cgraph_time_t
 */
TYPE FUNCTION(NAME, sqrt)(const TYPE x) { return x; }

/** apis of TYPE 0 in cgraph_time_t  */
cgraph_size_t FUNCTION(NAME, hash0)(const TYPE cthis) {
  cgraph_size_t hash = TIME_TYPE(cthis);
  hash += (TIME_VALUE0(cthis) << 13) + (TIME_VALUE1(cthis) << 7);

  return CGRAPH_ABS(hash);
}

/**
 * @brief Print a time type 0 value to a file stream for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, fprint0)(FILE *fp, const TYPE cthis) {
  return fprintf(fp, OUT_FMT0, TIME_VALUE1(cthis), TIME_VALUE0(cthis));
}

/**
 * @brief Print a time type 0 value to standard output for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, print0)(const TYPE cthis) {
  return FUNCTION(NAME, fprint0)(stdout, cthis);
}

/**
 * @brief Print a time type 0 value with newline for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, fprintln0)(FILE *fp, const TYPE cthis) {
  cgraph_size_t len = FUNCTION(NAME, fprint0)(fp, cthis);
  if (!(0 < len)) {
    return len;
  }
  len += cgraph_file_fprintln(fp);

  return len;
}

/**
 * @brief Print a time type 0 value with newline for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, println0)(const TYPE cthis) {
  return FUNCTION(NAME, fprintln0)(stdout, cthis);
}

/**
 * @brief Format a time type 0 value into a buffer for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, snprint0)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE cthis) {
  return cgraph_file_snprintf(cbuf, size, OUT_FMT0, TIME_VALUE1(cthis),
                              TIME_VALUE0(cthis));
}

/**
 * @brief Return the current time as a type 0 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, localtime0)(void) {
  TYPE res = {0};
  time_t current_time;
  time(&current_time);
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = current_time;
  TIME_VALUE1(res) = current_time >> 31;

  return res;
}

/**
 * @brief Initialize a time value of type 0 from text for cgraph_time_t
 */
TYPE FUNCTION(NAME, initc0)(cgraph_char_t *cthis, const cgraph_char_t *sep) {
  TYPE res = {0};
  cgraph_size_t i = 0;
  DATA_TYPE res_tmp[2] = {0};
  if ((NULL != cthis) && (NULL != sep)) {
    char *p = NULL;
    while ((NULL != (p = strtok(cthis, sep))) && (2 > i)) {
      res_tmp[i++] = atoi(p);
    }
  }
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = res_tmp[0];
  TIME_VALUE1(res) = res_tmp[1];

  return res;
}

/**
 * @brief Initialize a time type 0 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, init0)(const DATA_TYPE time0, const DATA_TYPE time1) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = time0;
  TIME_VALUE1(res) = time1;

  return res;
}

/**
 * @brief Return the unit value for time type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, unit0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = 1;
  TIME_VALUE1(res) = 0;

  return res;
}

/**
 * @brief Return the zero value for time type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, zero0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = 0;
  TIME_VALUE1(res) = 0;

  return res;
}

/**
 * @brief Return the one value for time type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, one0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = 0;
  TIME_VALUE1(res) = 1;

  return res;
}

/**
 * @brief Return the ones value for time type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, ones0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = DATA_MIN;
  TIME_VALUE1(res) = DATA_MIN1;

  return res;
}

/**
 * @brief Return the minimum time value of type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, min0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = DATA_MIN;
  TIME_VALUE1(res) = DATA_MIN1;

  return res;
}

/**
 * @brief Return the maximum time value of type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, max0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = DATA_MAX;
  TIME_VALUE1(res) = DATA_MAX1;

  return res;
}

/**
 * @brief Generate a random time value of type 0 for cgraph_time_t
 */
TYPE FUNCTION(NAME, rand0)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = DATA_MIN & FUNCTION(DATA_NAME, urand)();
  TIME_VALUE1(res) = DATA_MIN1 & FUNCTION(DATA_NAME, urand)();

  return res;
}

/**
 * @brief Return the sign bit of a time type 0 value for cgraph_time_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit0)(const TYPE cthis) {
  return (cgraph_int_t)((TIME_VALUE0(cthis) >> 31) & 1U);
}

/**
 * @brief Validate a time type 0 value for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, check0)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  if ((TIME_VALUE0(cthis) | (TIME_VALUE0(cthis) >> 31)) ==
      (TIME_VALUE1(cthis) | (TIME_VALUE1(cthis) >> 30))) {
    return flag;
  }
  flag = CGRAPH_FALSE;

  return flag;
}

/**
 * @brief Check whether a time type 0 value is zero for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, iszero0)(const TYPE cthis) {
  return CGRAPH_TEST((0 == TIME_VALUE0(cthis)) && (0 == TIME_VALUE1(cthis)));
}

/**
 * @brief Check whether a time type 0 value is one for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, isone0)(const TYPE cthis) {
  return CGRAPH_TEST((1 == TIME_VALUE0(cthis)) && (0 == TIME_VALUE1(cthis)));
}

/**
 * @brief Compare two time type 0 values for equality for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, eq0)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((TIME_VALUE0(x) != TIME_VALUE0(y)) ||
      (TIME_VALUE1(x) != TIME_VALUE1(y))) {
    return flag;
  }
  flag = CGRAPH_TRUE;

  return flag;
}

/**
 * @brief Compare two time type 0 values for inequality for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ne0)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, eq0)(x, y));
}

/**
 * @brief Check time type 0 greater-than order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, gr0)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (TIME_VALUE1(x) > TIME_VALUE1(y)) {
    flag = CGRAPH_TRUE;
  } else if ((TIME_VALUE1(x) == TIME_VALUE1(y)) &&
             (TIME_VALUE0(x) > TIME_VALUE0(y))) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

/**
 * @brief Check time type 0 greater-than-or-equal order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ge0)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, ls0)(x, y));
}

/**
 * @brief Check time type 0 less-than order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ls0)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, gr0)(y, x);
}

/**
 * @brief Check time type 0 less-than-or-equal order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, le0)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, gr0)(x, y));
}

/**
 * @brief Add a scalar to a time type 0 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, add0i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  cgraph_uint64_t sum = (cgraph_uint64_t)TIME_VALUE0(x) + (cgraph_uint64_t)y;
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = (DATA_TYPE)(sum & DATA_MAX);
  TIME_VALUE1(res) =
      (DATA_TYPE)((TIME_VALUE1(x) + (cgraph_uint32_t)(sum >> DATA_BITS)) &
                  DATA_MAX1);

  return res;
}

/**
 * @brief Subtract a scalar from a time type 0 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, sub0i)(const TYPE x, const DATA_TYPE y) {
  return FUNCTION(NAME, add0i)(x, -y);
}

/**
 * @brief Multiply a time type 0 value by a scalar for cgraph_time_t
 */
TYPE FUNCTION(NAME, mul0i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = TIME_VALUE0(x) * y;
  TIME_VALUE1(res) = TIME_VALUE1(x) * y;

  return res;
}

/**
 * @brief Divide a time type 0 value by a scalar for cgraph_time_t
 */
TYPE FUNCTION(NAME, div0i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = TIME_VALUE0(x) / y;
  TIME_VALUE1(res) = TIME_VALUE1(x) / y;

  return res;
}

/**
 * @brief Negate a time type 0 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, opp0)(const TYPE x) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = -TIME_VALUE0(x);
  TIME_VALUE1(res) = -TIME_VALUE1(x);

  return res;
}

/**
 * @brief Add two time type 0 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, add0)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  cgraph_uint64_t sum =
      (cgraph_uint64_t)TIME_VALUE0(x) + (cgraph_uint64_t)TIME_VALUE0(y);
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = (DATA_TYPE)(sum & DATA_MAX);
  TIME_VALUE1(res) =
      (DATA_TYPE)((TIME_VALUE1(x) + TIME_VALUE1(y) +
                   (cgraph_uint32_t)(sum >> DATA_BITS)) &
                  DATA_MAX1);

  return res;
}

/**
 * @brief Subtract two time type 0 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, sub0)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, add0)(x, FUNCTION(NAME, opp0)(y));
}

/**
 * @brief Multiply two time type 0 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, mul0)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = TIME_VALUE0(x) * TIME_VALUE0(y);
  TIME_VALUE1(res) = TIME_VALUE1(x) * TIME_VALUE1(y);

  return res;
}

/**
 * @brief Divide two time type 0 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, div0)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = TIME_VALUE0(x) / TIME_VALUE0(y);
  TIME_VALUE1(res) = TIME_VALUE1(x) / TIME_VALUE1(y);

  return res;
}

/** apis of TYPE 1 in cgraph_time_t */
cgraph_size_t FUNCTION(NAME, hash1)(const TYPE cthis) {
  cgraph_size_t hash = TIME_TYPE(cthis);
  hash += (TIME_YEAR(cthis) << 13) + (TIME_MONTH(cthis) << 7) + TIME_DAY(cthis);
  hash += TIME_HOUR(cthis) + TIME_MINUTE(cthis) + TIME_SECOND(cthis);

  return CGRAPH_ABS(hash);
}

/**
 * @brief Print a time type 1 value to a file stream for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, fprint1)(FILE *fp, const TYPE cthis) {
  return fprintf(fp, OUT_FMT1, TIME_YEAR(cthis), TIME_MONTH(cthis),
                 TIME_DAY(cthis), TIME_HOUR(cthis), TIME_MINUTE(cthis),
                 TIME_SECOND(cthis));
}

/**
 * @brief Print a time type 1 value to standard output for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, print1)(const TYPE cthis) {
  return FUNCTION(NAME, fprint1)(stdout, cthis);
}

/**
 * @brief Print a time type 1 value with newline for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, fprintln1)(FILE *fp, const TYPE cthis) {
  cgraph_size_t len = FUNCTION(NAME, fprint1)(fp, cthis);
  if (!(0 < len)) {
    return len;
  }
  len += cgraph_file_fprintln(fp);

  return len;
}

/**
 * @brief Print a time type 1 value with newline for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, println1)(const TYPE cthis) {
  return FUNCTION(NAME, fprintln1)(stdout, cthis);
}

/**
 * @brief Format a time type 1 value into a buffer for cgraph_time_t
 */
cgraph_size_t FUNCTION(NAME, snprint1)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE cthis) {
  return cgraph_file_snprintf(cbuf, size, OUT_FMT1, TIME_YEAR(cthis),
                              TIME_MONTH(cthis), TIME_DAY(cthis),
                              TIME_HOUR(cthis), TIME_MINUTE(cthis),
                              TIME_SECOND(cthis));
}

/**
 * @brief Return the current local time for cgraph_time_t
 */
TYPE FUNCTION(NAME, localtime)(void) {
  return FUNCTION(NAME, localtime0)();
}

/**
 * @brief Initialize from a character buffer for cgraph_time_t
 */
TYPE FUNCTION(NAME, initc)(cgraph_char_t *cthis, const cgraph_char_t *sep) {
  return FUNCTION(NAME, initc0)(cthis, sep);
}

/**
 * @brief Return the current time as a type 1 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, localtime1)(void) {
  TYPE res = {0};
  time_t current_time;
  struct tm *pt;
  time(&current_time);
  pt = localtime(&current_time);
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = pt->tm_year + 1900;
  TIME_MONTH(res) = pt->tm_mon;
  TIME_DAY(res) = pt->tm_mday;
  TIME_HOUR(res) = pt->tm_hour;
  TIME_MINUTE(res) = pt->tm_min;
  TIME_SECOND(res) = pt->tm_sec;

  return res;
}

/**
 * @brief Initialize a time value of type 1 from text for cgraph_time_t
 */
TYPE FUNCTION(NAME, initc1)(cgraph_char_t *cthis, const cgraph_char_t *sep) {
  TYPE res = {0};
  cgraph_size_t i = 0;
  DATA_TYPE res_tmp[6] = {0};
  if ((NULL != cthis) && (NULL != sep)) {
    char *p = NULL;
    while ((NULL != (p = strtok(cthis, sep))) && (6 > i)) {
      res_tmp[i++] = atoi(p);
    }
  }
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = res_tmp[0];
  TIME_MONTH(res) = res_tmp[1];
  TIME_DAY(res) = res_tmp[2];
  TIME_HOUR(res) = res_tmp[3];
  TIME_MINUTE(res) = res_tmp[4];
  TIME_SECOND(res) = res_tmp[5];

  return res;
}

/** supplementary scalar APIs declared by cgraph_template_data.ht */
cgraph_size_t FUNCTION(NAME, cmplen)(const TYPE cthis, const cgraph_size_t len) {
  (void)cthis;

  return (0 < len) ? 1 : 0;
}

/**
 * @brief Add two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, add)(const TYPE x, const TYPE y) {
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return x;
  }

  return TIME_ISTYPE0(x) ? FUNCTION(NAME, add0)(x, y)
                         : FUNCTION(NAME, add1)(x, y);
}

/**
 * @brief Subtract one value from another for cgraph_time_t
 */
TYPE FUNCTION(NAME, sub)(const TYPE x, const TYPE y) {
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return x;
  }

  return TIME_ISTYPE0(x) ? FUNCTION(NAME, sub0)(x, y)
                         : FUNCTION(NAME, sub1)(x, y);
}

/**
 * @brief Multiply two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, mul)(const TYPE x, const TYPE y) {
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return x;
  }

  return TIME_ISTYPE0(x) ? FUNCTION(NAME, mul0)(x, y)
                         : FUNCTION(NAME, mul1)(x, y);
}

/**
 * @brief Divide one value by another for cgraph_time_t
 */
TYPE FUNCTION(NAME, div)(const TYPE x, const TYPE y) {
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return x;
  }

  return TIME_ISTYPE0(x) ? FUNCTION(NAME, div0)(x, y)
                         : FUNCTION(NAME, div1)(x, y);
}

/**
 * @brief Return the additive inverse or opposite value for cgraph_time_t
 */
TYPE FUNCTION(NAME, opp)(const TYPE x) {
  return TIME_ISTYPE0(x) ? FUNCTION(NAME, opp0)(x)
                         : FUNCTION(NAME, opp1)(x);
}

/**
 * @brief Compute the absolute value for cgraph_time_t
 */
TYPE FUNCTION(NAME, abs)(const TYPE x) {
  return FUNCTION(NAME, signbit)(x) ? FUNCTION(NAME, opp)(x) : x;
}

/**
 * @brief Compute the absolute difference of two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, abssub)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, abs)(FUNCTION(NAME, sub)(x, y));
}

/**
 * @brief Divide two values using integer division for cgraph_time_t
 */
TYPE FUNCTION(NAME, idiv)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, div)(x, y);
}

/**
 * @brief Multiply values component-wise for cgraph_time_t
 */
TYPE FUNCTION(NAME, dmul)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, mul)(x, y);
}

/**
 * @brief Divide values component-wise for cgraph_time_t
 */
TYPE FUNCTION(NAME, ddiv)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, div)(x, y);
}

/**
 * @brief Raise values component-wise to a power for cgraph_time_t
 */
TYPE FUNCTION(NAME, dpow)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, pow)(x, y);
}

/**
 * @brief Return the multiplicative inverse for cgraph_time_t
 */
TYPE FUNCTION(NAME, inv)(const TYPE x) {
  return FUNCTION(NAME, div)(FUNCTION(NAME, one)(), x);
}

/**
 * @brief Square a value for cgraph_time_t
 */
TYPE FUNCTION(NAME, pow2)(const TYPE x) {
  return FUNCTION(NAME, mul)(x, x);
}

/**
 * @brief Cube a value for cgraph_time_t
 */
TYPE FUNCTION(NAME, pow3)(const TYPE x) {
  return FUNCTION(NAME, mul)(FUNCTION(NAME, mul)(x, x), x);
}

/**
 * @brief Compute the arithmetic mean of two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, mean)(const TYPE x, const TYPE y) {
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return x;
  }

  return TIME_ISTYPE0(x)
             ? FUNCTION(NAME, div0i)(FUNCTION(NAME, add0)(x, y), 2)
             : FUNCTION(NAME, div1i)(FUNCTION(NAME, add1)(x, y), 2);
}

/**
 * @brief Compute the harmonic mean of two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, hmean)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, div)(FUNCTION(NAME, mul)(x, y),
                             FUNCTION(NAME, add)(x, y));
}

/**
 * @brief Compute the variance-like difference of two values for cgraph_time_t
 */
TYPE FUNCTION(NAME, varsub)(const TYPE x, const TYPE y) {
  TYPE m = FUNCTION(NAME, mean)(x, y);
  TYPE dx = FUNCTION(NAME, sub)(x, m);
  TYPE dy = FUNCTION(NAME, sub)(y, m);
  TYPE sum = FUNCTION(NAME, add)(FUNCTION(NAME, mul)(dx, dx),
                                 FUNCTION(NAME, mul)(dy, dy));
  TYPE two = FUNCTION(NAME, add)(FUNCTION(NAME, one)(),
                                  FUNCTION(NAME, one)());

  return FUNCTION(NAME, div)(sum, two);
}

/**
 * @brief Compute the standard-deviation-like difference of two values for
 *        cgraph_time_t
 */
TYPE FUNCTION(NAME, stdsub)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, sqrt)(FUNCTION(NAME, varsub)(x, y));
}

/**
 * @brief Compute the remainder of a division for cgraph_time_t
 */
TYPE FUNCTION(NAME, mod)(const TYPE x, const TYPE y) {
  TYPE res = x;
  DATA_TYPE y0, y1;
  if (TIME_TYPE(x) != TIME_TYPE(y)) {
    return res;
  }
  if (TIME_ISTYPE0(x)) {
    y0 = TIME_VALUE0(y);
    y1 = TIME_VALUE1(y);
    TIME_VALUE0(res) = y0 ? (DATA_TYPE)(TIME_VALUE0(x) % y0) : 0;
    TIME_VALUE1(res) = y1 ? (DATA_TYPE)(TIME_VALUE1(x) % y1) : 0;
  } else {
    y0 = TIME_YEAR(y);
    TIME_YEAR(res) = y0 ? (DATA_TYPE)(TIME_YEAR(x) % y0) : 0;
    y0 = TIME_MONTH(y);
    TIME_MONTH(res) = y0 ? (DATA_TYPE)(TIME_MONTH(x) % y0) : 0;
    y0 = TIME_DAY(y);
    TIME_DAY(res) = y0 ? (DATA_TYPE)(TIME_DAY(x) % y0) : 0;
    y0 = TIME_HOUR(y);
    TIME_HOUR(res) = y0 ? (DATA_TYPE)(TIME_HOUR(x) % y0) : 0;
    y0 = TIME_MINUTE(y);
    TIME_MINUTE(res) = y0 ? (DATA_TYPE)(TIME_MINUTE(x) % y0) : 0;
    y0 = TIME_SECOND(y);
    TIME_SECOND(res) = y0 ? (DATA_TYPE)(TIME_SECOND(x) % y0) : 0;
  }

  return res;
}

/**
 * @brief Return the minimum representable value for cgraph_time_t
 */
TYPE FUNCTION(NAME, min)(void) { return FUNCTION(NAME, min0)(); }

/**
 * @brief Return the maximum representable value for cgraph_time_t
 */
TYPE FUNCTION(NAME, max)(void) { return FUNCTION(NAME, max0)(); }

/**
 * @brief Return a NaN value for cgraph_time_t
 */
TYPE FUNCTION(NAME, nan)(void) { return FUNCTION(NAME, zero0)(); }

/**
 * @brief Return an infinite value for cgraph_time_t
 */
TYPE FUNCTION(NAME, inf)(void) { return FUNCTION(NAME, max0)(); }

/**
 * @brief Return positive infinity for cgraph_time_t
 */
TYPE FUNCTION(NAME, pinf)(void) { return FUNCTION(NAME, max0)(); }

/**
 * @brief Return negative infinity for cgraph_time_t
 */
TYPE FUNCTION(NAME, ninf)(void) { return FUNCTION(NAME, min0)(); }

/**
 * @brief Normalize the representation of the value for cgraph_time_t
 */
TYPE FUNCTION(NAME, fmt)(const TYPE x) { return x; }

/**
 * @brief Truncate to the integer part for cgraph_time_t
 */
TYPE FUNCTION(NAME, int)(const TYPE x) { return x; }

/**
 * @brief Compute the cube root for cgraph_time_t
 */
TYPE FUNCTION(NAME, cube)(const TYPE x) { return x; }

/**
 * @brief Compute the inverse square root for cgraph_time_t
 */
TYPE FUNCTION(NAME, sqrt_inv)(const TYPE x) {
  return FUNCTION(NAME, div)(FUNCTION(NAME, one)(), x);
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_time_t
 */
TYPE FUNCTION(NAME, std)(const TYPE x) { return x; }

/**
 * @brief Reverse the value or its component order for cgraph_time_t
 */
TYPE FUNCTION(NAME, rev)(const TYPE x) { return x; }

/**
 * @brief Transpose or swap components of the value for cgraph_time_t
 */
TYPE FUNCTION(NAME, trans)(const TYPE x) { return x; }

/**
 * @brief Rotate the value left by the given count for cgraph_time_t
 */
TYPE FUNCTION(NAME, rol)(const TYPE x, const cgraph_size_t len) {
  (void)len;
  return x;
}

/**
 * @brief Rotate the value right by the given count for cgraph_time_t
 */
TYPE FUNCTION(NAME, ror)(const TYPE x, const cgraph_size_t len) {
  (void)len;
  return x;
}

/**
 * @brief Shift the value left by the given count for cgraph_time_t
 */
TYPE FUNCTION(NAME, shl)(const TYPE x, const cgraph_size_t len) {
  (void)len;
  return x;
}

/**
 * @brief Shift the value right by the given count for cgraph_time_t
 */
TYPE FUNCTION(NAME, shr)(const TYPE x, const cgraph_size_t len) {
  (void)len;
  return x;
}

/**
 * @brief Check whether the value is positive for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE x) {
  return CGRAPH_TEST(!FUNCTION(NAME, signbit)(x));
}

/**
 * @brief Check whether the value is negative for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE x) {
  return CGRAPH_TEST(0 != FUNCTION(NAME, signbit)(x));
}

/**
 * @brief Check whether the value is NaN for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE x) {
  (void)x;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is infinite for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE x) {
  (void)x;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is positive infinity for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE x) {
  (void)x;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is negative infinity for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE x) {
  (void)x;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE x) {
  return FUNCTION(NAME, isnan)(x);
}

/**
 * @brief Check whether the value is infinite for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE x) {
  return FUNCTION(NAME, isinf)(x);
}

/**
 * @brief Check whether the value is the maximum value for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismax)(const TYPE x) {
  return CGRAPH_TEST((TIME_ISTYPE0(x)) &&
                     FUNCTION(NAME, eq)(x, FUNCTION(NAME, max0)()));
}

/**
 * @brief Check whether the value is the minimum value for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismin)(const TYPE x) {
  return CGRAPH_TEST((TIME_ISTYPE0(x)) &&
                     FUNCTION(NAME, eq)(x, FUNCTION(NAME, min0)()));
}

/**
 * @brief Check whether the value is even for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE x) {
  if (!TIME_ISTYPE0(x)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(0 == (TIME_VALUE(x) & 1));
}

/**
 * @brief Check whether the value is odd for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE x) {
  if (!TIME_ISTYPE0(x)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(1 == (TIME_VALUE(x) & 1));
}

/**
 * @brief Check whether the value is a power of two for cgraph_time_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE x) {
  cgraph_uint64_t v;
  if (!TIME_ISTYPE0(x)) {
    return CGRAPH_FALSE;
  }
  v = (cgraph_uint64_t)TIME_VALUE(x);

  return CGRAPH_TEST((0 != v) && (0 == (v & (v - 1))));
}

/**
 * @brief Initialize a value from a float32 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, initf32)(const cgraph_float32_t data) {
  TYPE res = {0};
  cgraph_uint64_t v = (cgraph_uint64_t)(cgraph_int64_t)data;
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = (DATA_TYPE)(v & DATA_MAX);
  TIME_VALUE1(res) = (DATA_TYPE)((v >> 32) & DATA_MAX1);

  return res;
}

/**
 * @brief Initialize a value from a float64 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, initf64)(const cgraph_float64_t data) {
  TYPE res = {0};
  cgraph_uint64_t v = (cgraph_uint64_t)(cgraph_int64_t)data;
  TIME_TYPE(res) = CGRAPH_TIME_TYPE0;
  TIME_VALUE0(res) = (DATA_TYPE)(v & DATA_MAX);
  TIME_VALUE1(res) = (DATA_TYPE)((v >> 32) & DATA_MAX1);

  return res;
}

/**
 * @brief Convert the value to float32 for cgraph_time_t
 */
cgraph_float32_t FUNCTION(NAME, tof32)(const TYPE x) {
  return (cgraph_float32_t)TIME_VALUE(x);
}

/**
 * @brief Convert the value to float64 for cgraph_time_t
 */
cgraph_float64_t FUNCTION(NAME, tof64)(const TYPE x) {
  return (cgraph_float64_t)TIME_VALUE(x);
}

/**
 * @brief Encode the value as a string for cgraph_time_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE cthis) {
  static cgraph_char_t cbuf[128];
  FUNCTION(NAME, snprint)(cbuf, sizeof(cbuf), cthis);

  return cbuf;
}

/**
 * @brief Decode a value from a string for cgraph_time_t
 */
TYPE FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                            cgraph_bool_t *error) {
  TYPE res = FUNCTION(NAME, zero0)();
  cgraph_bool_t _error = CGRAPH_TRUE;
  cgraph_char_t *cbuf;
  DATA_TYPE v[6] = {0, 0, 0, 0, 0, 0};
  int hit = 0;
  if ((NULL == cstr) || (0 >= len)) {
    goto done;
  }
  cbuf = (cgraph_char_t *)cgraph_calloc(len + 1);
  if (NULL == cbuf) {
    goto done;
  }
  cgraph_memcpy(cbuf, cstr, len);
  cbuf[len] = '\0';
  hit = sscanf(cbuf, OUT_FMT1, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
  if (6 == hit) {
    res = FUNCTION(NAME, init1)(v[0], v[1], v[2], v[3], v[4], v[5]);
    _error = CGRAPH_FALSE;
  } else {
    hit = sscanf(cbuf, OUT_FMT0, &v[0], &v[1]);
    if (2 == hit) {
      res = FUNCTION(NAME, init0)(v[1], v[0]);
      _error = CGRAPH_FALSE;
    }
  }
  cgraph_free(cbuf);
done:
  if (NULL == error) {
    return res;
  }
  *error = _error;

  return res;
}

/**
 * @brief Initialize a time type 1 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, init1)(const DATA_TYPE year, const DATA_TYPE month,
                           const DATA_TYPE day, const DATA_TYPE hour,
                           const DATA_TYPE minute, const DATA_TYPE second) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = year;
  TIME_MONTH(res) = month;
  TIME_DAY(res) = day;
  TIME_HOUR(res) = hour;
  TIME_MINUTE(res) = minute;
  TIME_SECOND(res) = second;

  return res;
}

/**
 * @brief Return the unit value for time type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, unit1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = 0;
  TIME_MONTH(res) = 0;
  TIME_DAY(res) = 0;
  TIME_HOUR(res) = 0;
  TIME_MINUTE(res) = 0;
  TIME_SECOND(res) = 1;

  return res;
}

/**
 * @brief Return the zero value for time type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, zero1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = 0;
  TIME_MONTH(res) = 0;
  TIME_DAY(res) = 0;
  TIME_HOUR(res) = 0;
  TIME_MINUTE(res) = 0;
  TIME_SECOND(res) = 0;

  return res;
}

/**
 * @brief Return the one value for time type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, one1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = 0;
  TIME_MONTH(res) = 0;
  TIME_DAY(res) = 0;
  TIME_HOUR(res) = 0;
  TIME_MINUTE(res) = 0;
  TIME_SECOND(res) = 1;

  return res;
}

/**
 * @brief Return the ones value for time type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, ones1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = DATA_MAX;
  TIME_MONTH(res) = 12;
  TIME_DAY(res) = 31;
  TIME_HOUR(res) = 23;
  TIME_MINUTE(res) = 59;
  TIME_SECOND(res) = 59;

  return res;
}

/**
 * @brief Return the minimum time value of type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, min1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = DATA_MIN;
  TIME_MONTH(res) = 1;
  TIME_DAY(res) = 1;
  TIME_HOUR(res) = 0;
  TIME_MINUTE(res) = 0;
  TIME_SECOND(res) = 0;

  return res;
}

/**
 * @brief Return the maximum time value of type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, max1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = DATA_MAX;
  TIME_MONTH(res) = 12;
  TIME_DAY(res) = 31;
  TIME_HOUR(res) = 23;
  TIME_MINUTE(res) = 59;
  TIME_SECOND(res) = 59;

  return res;
}

/**
 * @brief Generate a random time value of type 1 for cgraph_time_t
 */
TYPE FUNCTION(NAME, rand1)(void) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_YEAR(res) = DATA_MAX & FUNCTION(DATA_NAME, rand)();
  TIME_MONTH(res) = cgraph_rand32_uniform(-12, 12);
  TIME_DAY(res) = cgraph_rand32_uniform(-31, 31);
  TIME_HOUR(res) = cgraph_rand32_uniform(-23, 23);
  TIME_MINUTE(res) = cgraph_rand32_uniform(-59, 59);
  TIME_SECOND(res) = cgraph_rand32_uniform(-59, 59);

  return res;
}

/**
 * @brief Return the sign bit of a time type 1 value for cgraph_time_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit1)(const TYPE cthis) {
  return (cgraph_int_t)((TIME_SECOND(cthis) >> 6) & 1U);
}

/**
 * @brief Validate a time type 1 value for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, check1)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  cgraph_int_t month = (cgraph_int_t)(TIME_MONTH(cthis) << 27) >> 27,
                day = (cgraph_int_t)(TIME_DAY(cthis) << 26) >> 26,
                hour = (cgraph_int_t)(TIME_HOUR(cthis) << 26) >> 26,
                minute = (cgraph_int_t)(TIME_MINUTE(cthis) << 25) >> 25,
                second = (cgraph_int_t)(TIME_SECOND(cthis) << 25) >> 25;
  if (0 == TIME_YEAR(cthis)) {
    flag = CGRAPH_FALSE;
  } else if ((-12 > month) || (12 < month)) {
    flag = CGRAPH_FALSE;
  } else if ((-31 > day) || (31 < day)) {
    flag = CGRAPH_FALSE;
  } else if ((-24 > hour) || (24 < hour)) {
    flag = CGRAPH_FALSE;
  } else if ((-60 > minute) || (60 < minute)) {
    flag = CGRAPH_FALSE;
  } else if ((-60 > second) || (60 < second)) {
    flag = CGRAPH_FALSE;
  }

  return flag;
}

/**
 * @brief Check whether a time type 1 value is zero for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, iszero1)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((0 != TIME_SECOND(cthis)) || (0 != TIME_MINUTE(cthis)) ||
      (0 != TIME_HOUR(cthis)) || (0 != TIME_DAY(cthis)) ||
      (0 != TIME_MONTH(cthis)) || (0 != TIME_YEAR(cthis))) {
    return flag;
  }
  flag = CGRAPH_TRUE;

  return flag;
}

/**
 * @brief Check whether a time type 1 value is one for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, isone1)(const TYPE cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((1 != TIME_SECOND(cthis)) || (0 != TIME_MINUTE(cthis)) ||
      (0 != TIME_HOUR(cthis)) || (0 != TIME_DAY(cthis)) ||
      (0 != TIME_MONTH(cthis)) || (0 != TIME_YEAR(cthis))) {
    return flag;
  }
  flag = CGRAPH_TRUE;

  return flag;
}

/**
 * @brief Check whether a time type 0 value is the minimum for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ismin0)(const TYPE cthis) {
  return CGRAPH_TEST((DATA_MIN == TIME_VALUE0(cthis)) &&
                     (DATA_MIN1 == TIME_VALUE1(cthis)));
}

/**
 * @brief Check whether a time type 0 value is the maximum for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ismax0)(const TYPE cthis) {
  return CGRAPH_TEST((DATA_MAX == TIME_VALUE0(cthis)) &&
                     (DATA_MAX1 == TIME_VALUE1(cthis)));
}

/**
 * @brief Compare two time type 1 values for equality for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, eq1)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((TIME_TYPE(x) != TIME_TYPE(y)) ||
      (TIME_VALUE0(x) != TIME_VALUE0(y)) ||
      (TIME_VALUE1(x) != TIME_VALUE1(y))) {
    return flag;
  }
  flag = CGRAPH_TRUE;

  return flag;
}

/**
 * @brief Compare two time type 1 values for inequality for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ne1)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, eq1)(x, y));
}

/**
 * @brief Check time type 1 greater-than order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, gr1)(const TYPE x, const TYPE y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (!((TIME_VALUE0(x) > TIME_VALUE0(y)) ||
        (TIME_VALUE1(x) > TIME_VALUE1(y)))) {
    return flag;
  }
  flag = CGRAPH_TRUE;

  return flag;
}

/**
 * @brief Check time type 1 greater-than-or-equal order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ge1)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, ls1)(x, y));
}

/**
 * @brief Check time type 1 less-than order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, ls1)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, gr1)(y, x);
}

/**
 * @brief Check time type 1 less-than-or-equal order for cgraph_time_t
 */
cgraph_bool_t FUNCTION(NAME, le1)(const TYPE x, const TYPE y) {
  return CGRAPH_NTEST(FUNCTION(NAME, gr1)(x, y));
}

/**
 * @brief Add a scalar to a time type 1 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, add1i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_SECOND(res) = TIME_SECOND(x) + y;
  TIME_MINUTE(res) = TIME_MINUTE(x);
  TIME_HOUR(res) = TIME_HOUR(x);
  TIME_DAY(res) = TIME_DAY(x);
  TIME_MONTH(res) = TIME_MONTH(x);
  TIME_YEAR(res) = TIME_YEAR(x);

  return res;
}

/**
 * @brief Subtract a scalar from a time type 1 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, sub1i)(const TYPE x, const DATA_TYPE y) {
  return FUNCTION(NAME, add1i)(x, -y);
}

/**
 * @brief Multiply a time type 1 value by a scalar for cgraph_time_t
 */
TYPE FUNCTION(NAME, mul1i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;

  return res;
}

/**
 * @brief Divide a time type 1 value by a scalar for cgraph_time_t
 */
TYPE FUNCTION(NAME, div1i)(const TYPE x, const DATA_TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;

  return res;
}

/**
 * @brief Negate a time type 1 value for cgraph_time_t
 */
TYPE FUNCTION(NAME, opp1)(const TYPE x) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_SECOND(res) = -TIME_SECOND(x);
  TIME_MINUTE(res) = -TIME_MINUTE(x);
  TIME_HOUR(res) = -TIME_HOUR(x);
  TIME_DAY(res) = -TIME_DAY(x);
  TIME_MONTH(res) = -TIME_MONTH(x);
  TIME_YEAR(res) = -TIME_YEAR(x);

  return res;
}

/**
 * @brief Add two time type 1 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, add1)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  DATA_TYPE tmp = 0;
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  if (59 < (TIME_SECOND(res) = TIME_SECOND(x) + TIME_SECOND(y))) {
    TIME_SECOND(res) = TIME_SECOND(x) - 60 + TIME_SECOND(y);
    tmp = 1;
  } else {
    tmp = 0;
  }
  if (59 < (TIME_MINUTE(res) = tmp + TIME_MINUTE(x) + TIME_MINUTE(y))) {
    TIME_MINUTE(res) = TIME_MINUTE(x) - 60 + TIME_MINUTE(y) + tmp;
    tmp = 1;
  } else {
    tmp = 0;
  }
  if (23 < (TIME_HOUR(res) = tmp + TIME_HOUR(x) + TIME_HOUR(y))) {
    TIME_HOUR(res) = TIME_HOUR(x) - 24 + TIME_HOUR(y) + tmp;
    tmp = 1;
  } else {
    tmp = 0;
  }
  if (31 < (TIME_DAY(res) = tmp + TIME_DAY(x) + TIME_DAY(y))) {
    TIME_DAY(res) = TIME_DAY(x) - 31 + TIME_DAY(y) + tmp;
    tmp = 1;
  } else {
    tmp = 0;
  }
  if (12 < (TIME_MONTH(res) = tmp + TIME_MONTH(x) + TIME_MONTH(y))) {
    TIME_MONTH(res) = TIME_MONTH(x) - 12 + TIME_MONTH(y) + tmp;
    tmp = 1;
  } else {
    tmp = 0;
  }
  if (DATA_MAX < (TIME_YEAR(res) = tmp + TIME_YEAR(x) + TIME_YEAR(y))) {
    TIME_YEAR(res) = TIME_YEAR(x) - 12 + TIME_YEAR(y) + tmp;
    tmp = 1;
  } else {
    tmp = 0;
  }

  return res;
}

/**
 * @brief Subtract two time type 1 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, sub1)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, add1)(x, FUNCTION(NAME, opp1)(y));
}

/**
 * @brief Multiply two time type 1 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, mul1)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_SECOND(res) = TIME_SECOND(x);
  TIME_MINUTE(res) = TIME_MINUTE(x);
  TIME_HOUR(res) = TIME_HOUR(x);
  TIME_DAY(res) = TIME_DAY(x);
  TIME_MONTH(res) = TIME_MONTH(x);
  TIME_YEAR(res) = TIME_YEAR(x);

  return res;
}

/**
 * @brief Divide two time type 1 values for cgraph_time_t
 */
TYPE FUNCTION(NAME, div1)(const TYPE x, const TYPE y) {
  TYPE res = {0};
  TIME_TYPE(res) = CGRAPH_TIME_TYPE1;
  TIME_SECOND(res) = TIME_SECOND(x);
  TIME_MINUTE(res) = TIME_MINUTE(x);
  TIME_HOUR(res) = TIME_HOUR(x);
  TIME_DAY(res) = TIME_DAY(x);
  TIME_MONTH(res) = TIME_MONTH(x);
  TIME_YEAR(res) = TIME_YEAR(x);

  return res;
}
