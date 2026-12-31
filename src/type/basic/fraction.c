#include "cgraph_base.h"
#include "cgraph_int.h"

/** object cgraph_fraction_t header */
#include "cgraph_fraction.h"

/** template module */
#include "template_data.ct"

#define CGRAPH_CBUF_SIZE CGRAPH_FRACTION_CBUF_SIZE
#define CGRAPH_CBUF_PTR cgraph_cbuf_ptr
#include "template_cbuf.ct"

/**
 * @brief Encode the value as a string for cgraph_fraction_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE cthis) {
  if (1 == FRACTION_DEN(cthis)) {
    cgraph_file_snprintf(CGRAPH_CBUF_PTR, CGRAPH_CBUF_SIZE, OUT_FMT_NUM,
                         FRACTION_NUM(cthis));
  } else {
    cgraph_file_snprintf(CGRAPH_CBUF_PTR, CGRAPH_CBUF_SIZE, OUT_FMT,
                         FRACTION_NUM(cthis), FRACTION_DEN(cthis));
  }

  return CGRAPH_CBUF_PTR;
}

/**
 * @brief Decode a value from a string for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                            cgraph_bool_t *error) {
  TYPE res = FUNCTION(NAME, zero)();
  cgraph_bool_t _error = CGRAPH_FALSE;
  if (CGRAPH_ISSTR(cstr)) {
    cgraph_int_t hit =
        sscanf(cstr, IN_FMT, &(FRACTION_NUM(res)), &(FRACTION_DEN(res)));
    _error = CGRAPH_TEST((0 == hit) || (EOF == hit));
  }
  if (NULL == error) {
    return res;
  }
  *error = _error;

  return res;
}

/**
 * @brief Print the value to a file stream for cgraph_fraction_t
 */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE cthis) {
  cgraph_size_t len = 0;
  if (1 == FRACTION_DEN(cthis)) {
    len = cgraph_file_fprintf(fp, OUT_FMT_NUM, FRACTION_NUM(cthis));
  } else {
    len = cgraph_file_fprintf(fp, OUT_FMT, FRACTION_NUM(cthis),
                              FRACTION_DEN(cthis));
  }

  return len;
}

/**
 * @brief Format the value into a character buffer for cgraph_fraction_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE cthis) {
  cgraph_size_t len = 0;
  if (1 == FRACTION_DEN(cthis)) {
    len = cgraph_file_snprintf(cbuf, size, OUT_FMT_NUM, FRACTION_NUM(cthis));
  } else {
    len = cgraph_file_snprintf(cbuf, size, OUT_FMT, FRACTION_NUM(cthis),
                               FRACTION_DEN(cthis));
  }

  return len;
}

/** @brief public apis */
/*
  fnv-1a hash function (Fowler-Noll-Vo hash function, proposed by Glenn
  Fowler，Landon Curt Noll and Phong Vo in 1991): begin_of_algorithm hash =
  offset_basis for byte_of_data in data begin hash = hash ^ byte_of_data
  hash = hash * fnv_prime end return hash end_of_algorithm 32-bit
  offset_basis : 2166136261 32-bit fnv_prime : 16777619 = 2^24 + 2^8 + 0x93
  64-bit offset_basis : 14695981039346656037 64-bit fnv_prime :
  1099511628211 = 2^40 + 2^8 + 0xb3
*/
cgraph_size_t FUNCTION(NAME, hash)(const TYPE cthis) {
  cgraph_size_t hash = USIZE_C(2166136261);
  hash = (hash ^ FRACTION_NUM(cthis)) * USIZE_C(16777619);
  hash = ((hash >> 8) ^ FRACTION_DEN(cthis)) * USIZE_C(16777619);

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_fraction_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE cthis) {
  return CGRAPH_TEST(DATA_ZERO != FRACTION_DEN(cthis));
}

/**
 * @brief Normalize the representation of the value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, fmt)(const TYPE cthis) {
  TYPE res = cthis;
  DATA_TYPE gcd = FRACTION_GCD(cthis);
  if ((1 < gcd)) {
    FRACTION_NUM(res) /= gcd;
    FRACTION_DEN(res) /= gcd;
  }
  if (!(0 > FRACTION_DEN(res))) {
    return res;
  }
  FRACTION_NUM(res) = -FRACTION_NUM(res);
  FRACTION_DEN(res) = -FRACTION_DEN(res);

  return res;
}

/**                              private apis                                 */
__INLINE__ TYPE FUNCTION(NAME, zero)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ZERO;
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Return the one value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, one)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Return a value filled with ones for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, ones)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONES;
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Generate a random value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, rand)(void) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, rand)();
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, rand)();

  return res;
}

/**
 * @brief Return the minimum representable value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, min)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = DATA_MIN;

  return res;
}

/**
 * @brief Return the maximum representable value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, max)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_MAX;
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Return a NaN value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, nan)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ZERO;
  FRACTION_DEN(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return an infinite value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, inf)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return positive infinity for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, pinf)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return negative infinity for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, ninf)(void) {
  TYPE res;
  FRACTION_NUM(res) = -DATA_ONE;
  FRACTION_DEN(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return a value mask for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, mask)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_MASK;
  FRACTION_DEN(res) = DATA_MASK;

  return res;
}

/**
 * @brief Return the comparison epsilon for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, epsilon)(void) {
  TYPE res;
  FRACTION_NUM(res) = 1;
  FRACTION_DEN(res) = DATA_MAX;

  return res;
}

/**
 * @brief Return the acceptance value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, acc)(void) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = DATA_MIN;

  return res;
}

/**
 * @brief Internal helper for initf for cgraph_fraction_t
 */
static TYPE FUNCTION(NAME, _initf)(const cgraph_float64_t data) {
  TYPE res = FUNCTION(NAME, zero)();
  cgraph_float64_t v = data, frac;
  cgraph_bool_t neg = CGRAPH_FALSE;
  long long int_part, num = 0, den = 1;
  cgraph_int_t i;
  if (v != v) {
    return res;
  }
  if (0.0 > v) {
    neg = CGRAPH_TRUE;
    v = -v;
  }
  if ((cgraph_float64_t)DATA_MAX <= v) {
    FRACTION_NUM(res) = (CGRAPH_TRUE == neg) ? DATA_MIN : DATA_MAX;
    FRACTION_DEN(res) = DATA_ONE;
    return res;
  }
  int_part = (long long)floor(v);
  frac = v - (cgraph_float64_t)int_part;
  for (i = 0; (i < 9) && (1e-12 < frac) &&
              (den <= ((long long)DATA_MAX / 10));
       i++) {
    cgraph_int_t digit, g;
    frac *= 10.0;
    digit = (cgraph_int_t)floor(frac + 1e-12);
    if (9 < digit) {
      digit = 9;
    }
    frac -= (cgraph_float64_t)digit;
    num = num * 10 + digit;
    den *= 10;
    g = FUNCTION(DATA_NAME, gcd)((DATA_TYPE)num, (DATA_TYPE)den);
    if (1 < g) {
      num /= g;
      den /= g;
    }
  }
  num += int_part * den;
  FRACTION_DEN(res) = (DATA_TYPE)den;
  FRACTION_NUM(res) = (DATA_TYPE)((CGRAPH_TRUE == neg) ? -num : num);

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Initialize a value from a float32 value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, initf32)(const cgraph_float32_t data) {
  return FUNCTION(NAME, _initf)((cgraph_float64_t)data);
}

/**
 * @brief Initialize a value from a float64 value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, initf64)(const cgraph_float64_t data) {
  return FUNCTION(NAME, _initf)(data);
}

/**
 * @brief Initialize from a numerator and denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, initnd)(const DATA_TYPE num, const DATA_TYPE den) {
  TYPE res;
  FRACTION_NUM(res) = num;
  FRACTION_DEN(res) = den;

  return res;
}

/**
 * @brief Initialize from a numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, initn)(const DATA_TYPE num) {
  TYPE res;
  FRACTION_NUM(res) = num;
  FRACTION_DEN(res) = 1;

  return res;
}

/**
 * @brief Initialize from a denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, initd)(const DATA_TYPE den) {
  TYPE res;
  FRACTION_NUM(res) = 1;
  FRACTION_DEN(res) = den;

  return res;
}

/**
 * @brief Return the sign bit information for cgraph_fraction_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE x) {
  const cgraph_int_t num_flag = CGRAPH_BFLAG(FRACTION_NUM(x), DATA_BITS),
                     den_flag = CGRAPH_BFLAG(FRACTION_DEN(x), DATA_BITS);
  cgraph_int_t flag = -1;
  if ((0 == num_flag) || (0 == den_flag)) {
    flag = 0;
  } else if (num_flag == den_flag) {
    flag = 1;
  }

  return flag;
}

/**
 * @brief Check whether the value is an integer for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isint)(const TYPE x) {
  return CGRAPH_TEST(1 == FRACTION_DEN(x));
}

/**
 * @brief Check whether the value is zero for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iszero)(const TYPE x) {
  return CGRAPH_TEST((!FRACTION_NUM(x)) && FRACTION_DEN(x));
}

/**
 * @brief Check whether the value is odd for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE x) {
  return CGRAPH_TEST((1 == FRACTION_DEN(x)) && (FRACTION_NUM(x) & DATA_LSB));
}

/**
 * @brief Check whether the value is even for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE x) {
  return CGRAPH_TEST((1 == FRACTION_DEN(x)) && ((~FRACTION_NUM(x)) & DATA_LSB));
}

/**
 * @brief Check whether the value is a power of two for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE x) {
  return CGRAPH_TEST(
      ((0 < FRACTION_NUM(x)) && (!(FRACTION_NUM(x) & (FRACTION_NUM(x) - 1)))) &&
      ((0 < FRACTION_DEN(x)) && (!(FRACTION_DEN(x) & (FRACTION_DEN(x) - 1)))));
}

/**
 * @brief Check whether the value is positive for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE x) {
  return CGRAPH_TEST(1 == FUNCTION(NAME, signbit)(x));
}

/**
 * @brief Check whether the value is negative for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE x) {
  return CGRAPH_TEST(-1 == FUNCTION(NAME, signbit)(x));
}

/**
 * @brief Check whether the value is the maximum value for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismax)(const TYPE x) {
  return EQ(x, MAX);
}

/**
 * @brief Check whether the value is the minimum value for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismin)(const TYPE x) {
  return EQ(x, MIN);
}

/**
 * @brief Check whether the value is NaN for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNAN(x));
}

/**
 * @brief Check whether the value is infinite for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISINF(x));
}

/**
 * @brief Check whether the value is positive infinity for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISPINF(x));
}

/**
 * @brief Check whether the value is negative infinity for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNINF(x));
}

/**
 * @brief Compare two values for equality for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, eq)(const TYPE x, const TYPE y) {
  return EQ(x, y);
}

/**
 * @brief Check whether the first value is greater than the second for
 *        cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, gt)(const TYPE x, const TYPE y) {
  return GT(x, y);
}

/**
 * @brief Return the additive inverse or opposite value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, opp)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = -FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Split into integer and fractional parts for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, modf)(const TYPE x, TYPE *y) {
  TYPE res = x;
  DATA_TYPE frac_div, frac_mod;
  if (NULL != y) {
    *y = x;
  }
  if (!DATA_TEST(x)) {
    return res;
  }
  frac_div = FRACTION_NUM(x) / FRACTION_DEN(x);
  frac_mod = FRACTION_NUM(x) % FRACTION_DEN(x);
  FRACTION_NUM(res) = frac_mod;
  FRACTION_DEN(res) = FRACTION_DEN(x);
  if (NULL == y) {
    return res;
  }
  FRACTION_NUM(*y) = frac_div;
  FRACTION_DEN(*y) = DATA_ONE;

  return res;
}

/**
 * @brief Split into mantissa and exponent for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, frexp)(const TYPE x, DATA_TYPE *y) {
  TYPE exp, res = FUNCTION(NAME, modf)(x, &exp);
  if (NULL == y) {
    return res;
  }
  *y = FRACTION_NUM(exp);

  return res;
}

/**
 * @brief Scale a value by a power of two for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ldexp)(const TYPE x, const DATA_TYPE y) {
  /** x * 2^y */
  TYPE res;
  if (0 <= y) {
    FRACTION_NUM(res) = FRACTION_NUM(x) * (DATA_TYPE)pow(2, y);
    FRACTION_DEN(res) = FRACTION_DEN(x);
  } else {
    FRACTION_NUM(res) = FRACTION_NUM(x);
    FRACTION_DEN(res) = FRACTION_DEN(x) * (DATA_TYPE)pow(2, -y);
  }

  return res;
}

/**
 * @brief Transpose or swap components of the value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, trans)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Compute the magnitude as a scalar for cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, fabs)(const TYPE x) { return fabs(FRACTION_VALUE(x)); }

/**
 * @brief Compute the absolute value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, abs)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = CGRAPH_ABS(FRACTION_NUM(x));
  FRACTION_DEN(res) = CGRAPH_ABS(FRACTION_DEN(x));

  return res;
}

/**
 * @brief Return the multiplicative inverse for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, inv)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_DEN(x);
  FRACTION_DEN(res) = FRACTION_NUM(x);

  return res;
}

/**
 * @brief Reverse the value or its component order for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, rev)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_DEN(x);
  FRACTION_DEN(res) = FRACTION_NUM(x);

  return res;
}

/**
 * @brief Square a value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, pow2)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(x);

  return res;
}

/**
 * @brief Cube a value for cgraph_fraction_t
 */
__INLINE__ TYPE FUNCTION(NAME, pow3)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_NUM(x) * FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(x) * FRACTION_DEN(x);

  return res;
}

/**
 * @brief Return the minimum component for cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, dmin)(const TYPE x) {
  return DATA_LT(FRACTION_NUM(x), FRACTION_DEN(x)) ? FRACTION_NUM(x)
                                                   : FRACTION_DEN(x);
}

/**
 * @brief Return the maximum component for cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, dmax)(const TYPE x) {
  return DATA_GT(FRACTION_NUM(x), FRACTION_DEN(x)) ? FRACTION_NUM(x)
                                                   : FRACTION_DEN(x);
}

/**
 * @brief Return the sum of components for cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, dsum)(const TYPE x) {
  return FRACTION_NUM(x) + FRACTION_DEN(x);
}

/**
 * @brief Return the greatest common divisor of the numerator and denominator for
 *        cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, dgcd)(const TYPE x) { return FRACTION_GCD(x); }

/**
 * @brief Return the least common multiple of the numerator and denominator for
 *        cgraph_fraction_t
 */
DATA_TYPE FUNCTION(NAME, dlcm)(const TYPE x) { return FRACTION_LCM(x); }

/**
 * @brief Add two values for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, add)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      (FRACTION_NUM(x) * FRACTION_DEN(y)) + (FRACTION_DEN(x) * FRACTION_NUM(y));
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(y);

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Subtract one value from another for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, sub)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      (FRACTION_NUM(x) * FRACTION_DEN(y)) - (FRACTION_DEN(x) * FRACTION_NUM(y));
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(y);

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Compute the absolute difference of two values for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, abssub)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, abs)(FUNCTION(NAME, sub)(x, y));
}

/**
 * @brief Multiply two values for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, mul)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(y);

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Divide one value by another for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, div)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_DEN(y);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_NUM(y);

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Divide two values using integer division for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, idiv)(const TYPE x, const TYPE y) {
  TYPE res;
  FUNCTION(NAME, modf)(FUNCTION(NAME, div)(x, y), &res);

  return res;
}

/**
 * @brief Add numerators over a common denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ndadd)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) + FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Subtract numerators over a common denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ndsub)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) - FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Multiply numerators over a common denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ndmul)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Divide numerators over a common denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, nddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) / FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Compute a numerator remainder for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ndmod)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      FUNCTION(DATA_NAME, mod)(FRACTION_NUM(x), FRACTION_NUM(y));
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Raise numerators to a power for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ndpow)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      FUNCTION(DATA_NAME, pow)(FRACTION_NUM(x), FRACTION_NUM(y));
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Add denominators over a common numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddadd)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) + FRACTION_DEN(y);

  return res;
}

/**
 * @brief Subtract denominators over a common numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddsub)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) - FRACTION_DEN(y);

  return res;
}

/**
 * @brief Multiply denominators over a common numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddmul)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(y);

  return res;
}

/**
 * @brief Divide denominators over a common numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, dddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) / FRACTION_DEN(y);

  return res;
}

/**
 * @brief Compute a denominator remainder for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddmod)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) =
      FUNCTION(DATA_NAME, mod)(FRACTION_DEN(x), FRACTION_DEN(y));

  return res;
}

/**
 * @brief Raise denominators to a power for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddpow)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x);
  FRACTION_DEN(res) =
      FUNCTION(DATA_NAME, pow)(FRACTION_DEN(x), FRACTION_DEN(y));

  return res;
}

/**
 * @brief Multiply values component-wise for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, dmul)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) * FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x) * FRACTION_DEN(y);

  return res;
}

/**
 * @brief Divide values component-wise for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) / FRACTION_NUM(y);
  FRACTION_DEN(res) = FRACTION_DEN(x) / FRACTION_DEN(y);

  return res;
}

/**
 * @brief Raise values component-wise to a power for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, dpow)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      FUNCTION(DATA_NAME, pow)(FRACTION_NUM(x), FRACTION_NUM(y));
  FRACTION_DEN(res) =
      FUNCTION(DATA_NAME, pow)(FRACTION_DEN(x), FRACTION_DEN(y));

  return res;
}

/**
 * @brief Raise a value to the given power for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, pow)(const TYPE x, const TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) == 0 || FRACTION_NUM(x) == 1)
                          ? FRACTION_NUM(x)
                          : (DATA_TYPE)pow(FRACTION_DEN(x), FRACTION_VALUE(y));
  FRACTION_DEN(res) = (FRACTION_DEN(x) == 0 || FRACTION_DEN(x) == 1)
                          ? FRACTION_DEN(x)
                          : (DATA_TYPE)pow(FRACTION_DEN(x), FRACTION_VALUE(y));

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Compute the remainder of a division for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, mod)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, modf)(FUNCTION(NAME, div)(x, y), NULL);
}

/**
 * @brief Compute the arithmetic mean of two values for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, mean)(const TYPE x, const TYPE y) {
  TYPE res = FUNCTION(NAME, add)(x, y);
  if (FUNCTION(DATA_NAME, isodd)(FRACTION_NUM(res))) {
    FRACTION_DEN(res) = 2 * FRACTION_DEN(res);
  } else {
    FRACTION_DEN(res) = FRACTION_DEN(res) / 2;
  }

  return res;
}

/** hmean(x, y) = 1/(1/x+1/y) = (xy)/(x+y) */
TYPE FUNCTION(NAME, hmean)(const TYPE x, const TYPE y) {
  TYPE mul = FUNCTION(NAME, mul)(x, y), sum = FUNCTION(NAME, add)(x, y);

  return FUNCTION(NAME, fmt)(FUNCTION(NAME, div)(mul, sum));
}

/**
 * @brief Round up to the nearest integer for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ceil)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) / FRACTION_DEN(x)) * FRACTION_DEN(x);
  if (FRACTION_NUM(res) != FRACTION_NUM(x)) {
    FRACTION_NUM(res) += FRACTION_DEN(x);
  }
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Round down to the nearest integer for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, floor)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) / FRACTION_DEN(x)) * FRACTION_DEN(x);
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Compute the sine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, sin)(const TYPE x) { return x; }

/**
 * @brief Compute the cosine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, cos)(const TYPE x) { return x; }

/**
 * @brief Compute the tangent for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, tan)(const TYPE x) { return x; }

/**
 * @brief Compute the arcsine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, asin)(const TYPE x) { return x; }

/**
 * @brief Compute the arccosine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, acos)(const TYPE x) { return x; }

/**
 * @brief Compute the arctangent for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, atan)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic sine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, sinh)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic cosine for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, cosh)(const TYPE x) { return x; }

/**
 * @brief Compute the hyperbolic tangent for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, tanh)(const TYPE x) { return x; }

/**
 * @brief Compute the natural logarithm for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, log)(const TYPE x) { return x; }

/**
 * @brief Compute the base-2 logarithm for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, log2)(const TYPE x) { return x; }

/**
 * @brief Compute the base-10 logarithm for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, log10)(const TYPE x) { return x; }

/**
 * @brief Compute the exponential for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, exp)(const TYPE x) { return x; }

/**
 * @brief Compute the square root for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, sqrt)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, usqrt_s)(FRACTION_NUM(x));
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, usqrt_s)(FRACTION_DEN(x));

  return res;
}

/**
 * @brief Compute the inverse square root for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, sqrt_inv)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, usqrt_s)(FRACTION_DEN(x));
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, usqrt_s)(FRACTION_NUM(x));

  return res;
}

/**
 * @brief Return the multiplicative identity value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, unit)(const DATA_TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = x;
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Return the reciprocal unit value for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, unit_inv)(const DATA_TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = DATA_ONE;
  FRACTION_DEN(res) = x;

  return res;
}

/**
 * @brief Add a scalar numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, addn)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) + FRACTION_DEN(x) * y;
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Subtract a scalar numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, subn)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = FRACTION_NUM(x) - FRACTION_DEN(x) * y;
  FRACTION_DEN(res) = FRACTION_DEN(x);

  return res;
}

/**
 * @brief Multiply by a scalar numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, muln)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE gcd = FUNCTION(DATA_NAME, gcd)(FRACTION_DEN(x), y);
  TYPE res;
  if (1 < gcd) {
    FRACTION_NUM(res) = FRACTION_NUM(x) * (y / gcd);
    FRACTION_DEN(res) = FRACTION_DEN(x) / gcd;
  } else {
    FRACTION_NUM(res) = FRACTION_NUM(x) * y;
    FRACTION_DEN(res) = FRACTION_DEN(x);
  }

  return res;
}

/**
 * @brief Divide by a scalar numerator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, divn)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE gcd = FUNCTION(DATA_NAME, gcd)(FRACTION_NUM(x), y);
  TYPE res;
  if (1 < gcd) {
    FRACTION_NUM(res) = FRACTION_NUM(x) / gcd;
    FRACTION_DEN(res) = FRACTION_DEN(x) * (y / gcd);
  } else {
    FRACTION_NUM(res) = FRACTION_NUM(x);
    FRACTION_DEN(res) = FRACTION_DEN(x) * y;
  }

  return res;
}

/** mod(x, y) = (a/b) % y = (a * b^(-1)) % y = (a * b^(y-2)) % y */
TYPE FUNCTION(NAME, modn)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) =
      FUNCTION(DATA_NAME, div_mod_s)(FRACTION_NUM(x), FRACTION_DEN(x), y);
  FRACTION_DEN(res) = DATA_ONE;

  return res;
}

/**
 * @brief Raise the numerator to a power for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, pown)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) == 0 || FRACTION_NUM(x) == 1)
                          ? FRACTION_NUM(x)
                          : (DATA_TYPE)pow(FRACTION_DEN(x), y);
  FRACTION_DEN(res) = FRACTION_DEN(x) == 1 ? FRACTION_DEN(x)
                                           : (DATA_TYPE)pow(FRACTION_DEN(x), y);

  return res;
}

/**
 * @brief Add a scalar denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, addd)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) * y) + FRACTION_DEN(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) * y;

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Subtract a scalar denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, subd)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) * y) - FRACTION_DEN(x);
  FRACTION_DEN(res) = FRACTION_DEN(x) * y;

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Multiply by a scalar denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, muld)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE gcd = FUNCTION(DATA_NAME, gcd)(FRACTION_NUM(x), y);
  TYPE res;
  if (1 < gcd) {
    FRACTION_NUM(res) = FRACTION_NUM(x) / gcd;
    FRACTION_DEN(res) = FRACTION_DEN(x) * (y / gcd);
  } else {
    FRACTION_NUM(res) = FRACTION_NUM(x);
    FRACTION_DEN(res) = FRACTION_DEN(x) * y;
  }

  return res;
}

/**
 * @brief Divide by a scalar denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, divd)(const TYPE x, const DATA_TYPE y) {
  /** x / y, reduced by the gcd of the numerator and y */
  const DATA_TYPE gcd = FUNCTION(DATA_NAME, gcd)(FRACTION_NUM(x), y);
  TYPE res;
  if (1 < gcd) {
    FRACTION_NUM(res) = FRACTION_NUM(x) / gcd;
    FRACTION_DEN(res) = FRACTION_DEN(x) * (y / gcd);
  } else {
    FRACTION_NUM(res) = FRACTION_NUM(x);
    FRACTION_DEN(res) = FRACTION_DEN(x) * y;
  }

  return res;
}

/**
 * @brief Compute a denominator modulus for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, modd)(const TYPE x, const DATA_TYPE y) {
  /** the fractional part of x / y, like mod(x, y) for a scalar divisor */
  return FUNCTION(NAME, modf)(FUNCTION(NAME, divd)(x, y), NULL);
}

/**
 * @brief Raise using a scalar denominator for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, powd)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  FRACTION_NUM(res) = (FRACTION_NUM(x) == 0 || FRACTION_NUM(x) == 1)
                          ? FRACTION_NUM(x)
                          : (DATA_TYPE)pow(FRACTION_DEN(x), 1.0 / y);
  FRACTION_DEN(res) = FRACTION_DEN(x) == 1
                          ? FRACTION_DEN(x)
                          : (DATA_TYPE)pow(FRACTION_DEN(x), 1.0 / y);

  return res;
}

/** supplementary scalar APIs declared by cgraph_template_data.ht */
cgraph_size_t FUNCTION(NAME, cmplen)(const TYPE cthis, const cgraph_size_t len) {
  (void)cthis;

  return (0 < len) ? 1 : 0;
}

/**
 * @brief Compute the cube root for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, cube)(const TYPE x) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, cube)(FRACTION_NUM(x));
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, cube)(FRACTION_DEN(x));

  return res;
}

/**
 * @brief Truncate to the integer part for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, int)(const TYPE x) {
  TYPE res;
  FUNCTION(NAME, modf)(x, &res);

  return res;
}

/**
 * @brief Check whether the value is one for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isone)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, one)());
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE x) {
  return FUNCTION(NAME, isnan)(x);
}

/**
 * @brief Check whether the value is infinite for cgraph_fraction_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE x) {
  return FUNCTION(NAME, isinf)(x);
}

/**
 * @brief Shift the value left by the given count for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, shl)(const TYPE x, const cgraph_size_t len) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, shl)(FRACTION_NUM(x), len);
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, shl)(FRACTION_DEN(x), len);

  return res;
}

/**
 * @brief Shift the value right by the given count for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, shr)(const TYPE x, const cgraph_size_t len) {
  return FUNCTION(NAME, shl)(x, -len);
}

/**
 * @brief Rotate the value left by the given count for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, rol)(const TYPE x, const cgraph_size_t len) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, rol)(FRACTION_NUM(x), len);
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, rol)(FRACTION_DEN(x), len);

  return res;
}

/**
 * @brief Rotate the value right by the given count for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, ror)(const TYPE x, const cgraph_size_t len) {
  TYPE res;
  FRACTION_NUM(res) = FUNCTION(DATA_NAME, ror)(FRACTION_NUM(x), len);
  FRACTION_DEN(res) = FUNCTION(DATA_NAME, ror)(FRACTION_DEN(x), len);

  return res;
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, std)(const TYPE x) {
  TYPE a = FUNCTION(NAME, abs)(x);
  if (FUNCTION(NAME, iszero)(a)) {
    return FUNCTION(NAME, zero)();
  }

  return FUNCTION(NAME, div)(x, a);
}

/**
 * @brief Compute the variance-like difference of two values for cgraph_fraction_t
 */
TYPE FUNCTION(NAME, varsub)(const TYPE x, const TYPE y) {
  TYPE m = FUNCTION(NAME, mean)(x, y);
  TYPE dx = FUNCTION(NAME, sub)(x, m);
  TYPE dy = FUNCTION(NAME, sub)(y, m);
  TYPE sum = FUNCTION(NAME, add)(FUNCTION(NAME, mul)(dx, dx),
                                 FUNCTION(NAME, mul)(dy, dy));

  return FUNCTION(NAME, div)(sum, FUNCTION(NAME, unit)(2));
}

/**
 * @brief Compute the standard-deviation-like difference of two values for
 *        cgraph_fraction_t
 */
TYPE FUNCTION(NAME, stdsub)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, sqrt)(FUNCTION(NAME, varsub)(x, y));
}

/**
 * @brief Convert the value to float32 for cgraph_fraction_t
 */
cgraph_float32_t FUNCTION(NAME, tof32)(const TYPE x) {
  return (cgraph_float32_t)FRACTION_VALUE(x);
}

/**
 * @brief Convert the value to float64 for cgraph_fraction_t
 */
cgraph_float64_t FUNCTION(NAME, tof64)(const TYPE x) {
  return (cgraph_float64_t)FRACTION_VALUE(x);
}
