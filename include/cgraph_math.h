/**
 * @file cgraph_math.h
 * @brief the basic mathematical functions
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_MATH_H__
#define __CGRAPH_MATH_H__

#ifdef __cplusplus
extern "C" {
#endif

/** if vc++ is used, define _USE_MATH_DEFINES to use const numbers */
#ifdef _MSC_VER
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#endif
#include <math.h>

#include "cgraph_config.h"

/** C89 does not declare the C99 long double math functions, but the float128
 *  and bigint code relies on them; declare them explicitly so strict C89 builds
 *  resolve the same libm symbols without implicit declarations */
#if (__STDC_VERSION__ < 199901L)
/**
 * @brief Compute the long double arc cosine
 */
extern long double acosl(long double);
/**
 * @brief Compute the long double arc sine
 */
extern long double asinl(long double);
/**
 * @brief Compute the long double four-quadrant arctangent
 */
extern long double atan2l(long double, long double);
/**
 * @brief Compute the long double arctangent
 */
extern long double atanl(long double);
/**
 * @brief Round a long double up
 */
extern long double ceill(long double);
/**
 * @brief Compute the long double cosine
 */
extern long double cosl(long double);
/**
 * @brief Compute the long double hyperbolic cosine
 */
extern long double coshl(long double);
/**
 * @brief Compute the long double exponential
 */
extern long double expl(long double);
/**
 * @brief Compute the absolute value of a long double
 */
extern long double fabsl(long double);
/**
 * @brief Round a long double down
 */
extern long double floorl(long double);
/**
 * @brief Compute the long double floating-point remainder
 */
extern long double fmodl(long double, long double);
/**
 * @brief Split a long double into mantissa and exponent
 */
extern long double frexpl(long double, int *);
/**
 * @brief Compute the long double natural logarithm
 */
extern long double logl(long double);
/**
 * @brief Compute the long double base-10 logarithm
 */
extern long double log10l(long double);
/**
 * @brief Split a long double into integer and fractional parts
 */
extern long double modfl(long double, long double *);
/**
 * @brief Raise a long double to a long double power
 */
extern long double powl(long double, long double);
/**
 * @brief Compute the long double sine
 */
extern long double sinl(long double);
/**
 * @brief Compute the long double hyperbolic sine
 */
extern long double sinhl(long double);
/**
 * @brief Compute the long double square root
 */
extern long double sqrtl(long double);
/**
 * @brief Compute the long double tangent
 */
extern long double tanl(long double);
/**
 * @brief Compute the long double hyperbolic tangent
 */
extern long double tanhl(long double);
/**
 * @brief Truncate a long double toward zero
 */
extern long double truncl(long double);
#endif

/** const numbers defined and used in this library */
#define MATH_ERROR (-1) /**MATH ERROR */

#ifndef M_E
#define M_E (2.7182818284590452354)
#endif /** M_E : e */

#ifndef M_EE
#define M_EE (7.38905609893065022723)
#endif /** M_EE : e * e */

#ifndef M_1_E
#define M_1_E (0.367879441171442321596)
#endif /** M_E : 1/e */

#ifndef M_LOG2E
#define M_LOG2E (1.4426950408889634074)
#endif /** M_LOG2E : log2(e) */

#ifndef M_LOG2T
#define M_LOG2T (3.3219280948873623479)
#endif /** M_LOG2_10 : log2(10) */

#ifndef M_LOG10E
#define M_LOG10E (0.43429448190325182765)
#endif /** M_LOG10E : log10(e) */

#ifndef M_LN2
#define M_LN2 (0.693147180559945309417)
#endif /** M_LN2 : ln(2) */

#ifndef M_INVLN2
#define M_INVLN2 (1.4426950408889633870E0)
#endif /** M_INVLN2 : 1/ln(2) */

#ifndef M_LN10
#define M_LN10 (2.30258509299404568402)
#endif /** M_LN10 : ln(10) */

#ifndef M_IVLN10
#define M_IVLN10 (0.43429448190325182765)
#endif /** M_IVLN10 : 1/ln(10) */

#ifndef M_PI
#define M_PI (3.14159265358979323846)
#endif /** M_PI : pi */

#ifndef M_PIPI
#define M_PIPI (9.86960440108935861883)
#endif /** M_PI_PI : pi * pi */

#ifndef M_TWOPI
#define M_TWOPI (6.28318530717958647693)
#endif /** M_TWOPI : 2 * pi */

#ifndef M_3PI_4
#define M_3PI_4 (2.3561944901923448370E0)
#endif /** M_3PI_4 : 3 * pi / 4 */

#ifndef M_PI_2
#define M_PI_2 (1.57079632679489661923)
#endif /** M_PI_2 : pi/2 */

#ifndef M_PI_4
#define M_PI_4 (0.78539816339744830962)
#endif /** M_PI_4 : pi/4 */

#ifndef M_1_PI
#define M_1_PI (0.31830988618379067154)
#endif /** M_1_PI : 1/pi */

#ifndef M_2_PI
#define M_2_PI (0.63661977236758134308)
#endif /** M_2_PI : 2/pi */

#ifndef M_4_PI
#define M_4_PI (1.27323954473516268615)
#endif /** M_4_PI : 4/pi */

#ifndef M_SQRTPI
#define M_SQRTPI (1.77245385090551602792981)
#endif /** M_SQRTPI : sqrt(pi) */

#ifndef M_2_SQRTPI
#define M_2_SQRTPI (1.12837916709551257390)
#endif /** M_2_SQRTPI : 2/sqrt(pi) */

#ifndef M_LNPI
#define M_LNPI (1.14472988584940017414)
#endif /** M_LNPI : ln(pi) */

#ifndef M_LOG10PI
#define M_LOG10PI (0.497149872694133854351)
#endif /** M_LOG10PI : log10(pi) */

#ifndef M_SQRT2
#define M_SQRT2 (1.41421356237309504880)
#endif /** M_SQRT2 : sqrt(2) */

#ifndef M_SQRT1_2
#define M_SQRT1_2 (0.70710678118654752440)
#endif /** M_SQRT1_2 : sqrt(1/2) */

#ifndef M_SQRT3
#define M_SQRT3 (1.73205080756887719000)
#endif /** M_SQRT3 : sqrt(3) */

#ifndef M_SQRT1_3
#define M_SQRT1_3 (0.577350269189625764509)
#endif /** M_SQRT1_3 : sqrt(1/3) */

#ifndef M_PHI
#define M_PHI (0.618033988749894848205)
#endif /** M_PHI : (sqrt(5)-1)/2 */

#ifndef M_1_PHI
#define M_1_PHI (1.61803398874989484820)
#endif /** M_1_PHI : (sqrt(5)+1)/2 */

#ifndef NAN
#define NAN (0.0 / 0.0)
#endif /** NAN : nan */

#ifndef INFINITY
#define INFINITY (1.0 / 0.0)
#endif /** INFINITY : infinity */

extern cgraph_size_t cgraph_math_subc(cgraph_char_t *x, const cgraph_size_t len,
                                      const cgraph_char_t ch);
/**
 * @brief Compute the KMP prefix table for pattern matching
 */
extern cgraph_size_t *cgraph_math_kmpnext(const cgraph_char_t *y,
                                          cgraph_size_t *next,
                                          const cgraph_size_t len);
/**
 * @brief Count occurrences of a pattern with a precomputed KMP table
 */
extern cgraph_size_t cgraph_math_kmpcnt(const cgraph_char_t *x,
                                        const cgraph_size_t size,
                                        const cgraph_char_t *y,
                                        const cgraph_size_t *next,
                                        const cgraph_size_t len);
/**
 * @brief Remove occurrences of a pattern with a precomputed KMP table
 */
extern cgraph_size_t
cgraph_math_kmpsub(const cgraph_char_t *x, cgraph_char_t *z,
                   const cgraph_size_t size, const cgraph_char_t *y,
                   const cgraph_size_t *next, const cgraph_size_t len);

/* packaged functions in <ctype.h> */
extern cgraph_bool_t cgraph_math_isnum(const cgraph_char_t data);
/**
 * @brief Check whether the value is alphanumeric
 */
extern cgraph_bool_t cgraph_math_isalnum(const cgraph_char_t data);
/**
 * @brief Check whether the value is alphabetic
 */
extern cgraph_bool_t cgraph_math_isalpha(const cgraph_char_t data);
/**
 * @brief Check whether the value is blank
 */
extern cgraph_bool_t cgraph_math_isblank(const cgraph_char_t data);
/**
 * @brief Check whether the value is lowercase
 */
extern cgraph_bool_t cgraph_math_islower(const cgraph_char_t data);
/**
 * @brief Check whether the value is printable
 */
extern cgraph_bool_t cgraph_math_isprint(const cgraph_char_t data);
/**
 * @brief Check whether the value is whitespace
 */
extern cgraph_bool_t cgraph_math_isspace(const cgraph_char_t data);
/**
 * @brief Check whether the value is uppercase
 */
extern cgraph_bool_t cgraph_math_isupper(const cgraph_char_t data);
/**
 * @brief Convert a character to uppercase
 */
extern cgraph_char_t cgraph_math_toupper(const cgraph_char_t data);
/**
 * @brief Convert a character to lowercase
 */
extern cgraph_char_t cgraph_math_tolower(const cgraph_char_t data);
/**
 * @brief Check whether a character is the platform path separator
 */
extern cgraph_bool_t cgraph_math_ispsep(const cgraph_char_t data);
/**
 * @brief Check whether two characters begin a platform newline sequence
 */
extern cgraph_int_t cgraph_math_isendlx(const cgraph_char_t datax,
                                        const cgraph_char_t datay);
/**
 * @brief Check whether two characters end a platform newline sequence
 */
extern cgraph_int_t cgraph_math_isendly(const cgraph_char_t datax,
                                        const cgraph_char_t datay);
#define cgraph_math_isendl(datax, datay) cgraph_math_isendlx(datax, datay)
/**
 * @brief Compare two characters while ignoring ASCII letter case
 */
extern cgraph_bool_t cgraph_math_casematch(const cgraph_char_t datax,
                                           const cgraph_char_t datay);

/** used to parse C-style codes to C-style objects */
extern cgraph_bool_t cgraph_math_islogic(const cgraph_char_t data);
/**
 * @brief Check whether the value is binary
 */
extern cgraph_bool_t cgraph_math_isbin(const cgraph_char_t data);
/**
 * @brief Check whether the value is octal
 */
extern cgraph_bool_t cgraph_math_isoct(const cgraph_char_t data);
/**
 * @brief Check whether the value is decimal
 */
extern cgraph_bool_t cgraph_math_isdec(const cgraph_char_t data);
/**
 * @brief Check whether the value is hexadecimal
 */
extern cgraph_bool_t cgraph_math_ishex(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace or zero before a binary token
 */
extern cgraph_bool_t cgraph_math_isbinhd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of a binary token
 */
extern cgraph_bool_t cgraph_math_isbinst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of a binary token
 */
extern cgraph_bool_t cgraph_math_isbinmd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of a binary token
 */
extern cgraph_bool_t cgraph_math_isbined(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after a binary token
 */
extern cgraph_bool_t cgraph_math_isbintl(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace or zero before an octal token
 */
extern cgraph_bool_t cgraph_math_isocthd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of an octal token
 */
extern cgraph_bool_t cgraph_math_isoctst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of an octal token
 */
extern cgraph_bool_t cgraph_math_isoctmd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of an octal token
 */
extern cgraph_bool_t cgraph_math_isocted(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after an octal token
 */
extern cgraph_bool_t cgraph_math_isocttl(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace or zero before a decimal token
 */
extern cgraph_bool_t cgraph_math_isdechd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of a decimal token
 */
extern cgraph_bool_t cgraph_math_isdecst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of a decimal token
 */
extern cgraph_bool_t cgraph_math_isdecmd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of a decimal token
 */
extern cgraph_bool_t cgraph_math_isdeced(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after a decimal token
 */
extern cgraph_bool_t cgraph_math_isdectl(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace or zero before a hexadecimal token
 */
extern cgraph_bool_t cgraph_math_ishexhd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of a hexadecimal token
 */
extern cgraph_bool_t cgraph_math_ishexst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of a hexadecimal token
 */
extern cgraph_bool_t cgraph_math_ishexmd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of a hexadecimal token
 */
extern cgraph_bool_t cgraph_math_ishexed(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after a hexadecimal token
 */
extern cgraph_bool_t cgraph_math_ishextl(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace or zero before a numeric token
 */
extern cgraph_bool_t cgraph_math_isnumhd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of a numeric token
 */
extern cgraph_bool_t cgraph_math_isnumst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of a numeric token
 */
extern cgraph_bool_t cgraph_math_isnummd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of a numeric token
 */
extern cgraph_bool_t cgraph_math_isnumed(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after a numeric token
 */
extern cgraph_bool_t cgraph_math_isnumtl(const cgraph_char_t data);
/**
 * @brief Check for leading whitespace before an identifier token
 */
extern cgraph_bool_t cgraph_math_isnamhd(const cgraph_char_t data);
/**
 * @brief Check for the first significant character of an identifier token
 */
extern cgraph_bool_t cgraph_math_isnamst(const cgraph_char_t data);
/**
 * @brief Check for an interior character of an identifier token
 */
extern cgraph_bool_t cgraph_math_isnammd(const cgraph_char_t data);
/**
 * @brief Check for a trailing character of an identifier token
 */
extern cgraph_bool_t cgraph_math_isnamed(const cgraph_char_t data);
/**
 * @brief Check for trailing whitespace after an identifier token
 */
extern cgraph_bool_t cgraph_math_isnamtl(const cgraph_char_t data);
/**
 * @brief Check whether a character can start a numeric token
 */
extern cgraph_bool_t cgraph_math_iscopt(const cgraph_char_t data);
/**
 * @brief Check whether two characters form a comment delimiter
 */
extern cgraph_bool_t cgraph_math_iscdoc(const cgraph_char_t datax,
                                        const cgraph_char_t datay);
/**
 * @brief Check whether a character is an opening bracket or quote
 */
extern cgraph_bool_t cgraph_math_isclpair(const cgraph_char_t data);
/**
 * @brief Check whether a character is a closing bracket or quote
 */
extern cgraph_bool_t cgraph_math_iscrpair(const cgraph_char_t data);
/**
 * @brief Check whether a character is any bracket or quote
 */
extern cgraph_bool_t cgraph_math_iscpair(const cgraph_char_t data);

/** translate C-style numbers by base */
extern cgraph_int_t cgraph_math_bin2dec(const cgraph_char_t data);
/**
 * @brief Convert a bit value to a binary character
 */
extern cgraph_char_t cgraph_math_dec2bin(const cgraph_int_t data);
/**
 * @brief Convert a hexadecimal digit character to its numeric value
 */
extern cgraph_int_t cgraph_math_hex2dec(const cgraph_char_t data);
/**
 * @brief Convert a value below 16 to an uppercase hexadecimal character
 */
extern cgraph_char_t cgraph_math_dec2uhex(const cgraph_int_t data);
/**
 * @brief Convert a value below 16 to a lowercase hexadecimal character
 */
extern cgraph_char_t cgraph_math_dec2lhex(const cgraph_int_t data);
#ifndef cgraph_math_dec2hex
#define cgraph_math_dec2hex(data) cgraph_math_dec2uhex((data))
#endif
/**
 * @brief Measure the length of a binary literal at the start of a string
 */
extern cgraph_size_t cgraph_math_binlen(const cgraph_char_t *data,
                                        const cgraph_size_t len,
                                        cgraph_char_t **start);
/**
 * @brief Measure the length of a decimal literal at the start of a string
 */
extern cgraph_size_t cgraph_math_declen(const cgraph_char_t *data,
                                        const cgraph_size_t len,
                                        cgraph_char_t **start);
/**
 * @brief Measure the length of a hexadecimal literal at the start of a string
 */
extern cgraph_size_t cgraph_math_hexlen(const cgraph_char_t *data,
                                        const cgraph_size_t len,
                                        cgraph_char_t **start);
/**
 * @brief Measure the length of a numeric literal at the start of a string
 */
extern cgraph_size_t cgraph_math_numlen(const cgraph_char_t *data,
                                        const cgraph_size_t len,
                                        cgraph_char_t **start);
/**
 * @brief Measure the length of an identifier at the start of a string
 */
extern cgraph_size_t cgraph_math_namlen(const cgraph_char_t *data,
                                        const cgraph_size_t len,
                                        cgraph_char_t **start);
/**
 * @brief Count the digits of an integer in the given base
 */
extern cgraph_size_t cgraph_math_baslen(const cgraph_int_t data,
                                        const cgraph_int_t base);
/**
 * @brief Convert a number from one base to another
 */
extern cgraph_int_t cgraph_math_chbase(cgraph_int_t *old,
                                       const cgraph_size_t old_len,
                                       cgraph_int_t old_base, cgraph_int_t *new,
                                       const cgraph_size_t new_len,
                                       cgraph_int_t new_base);

/** external mathematical functions */
extern cgraph_size_t cgraph_math_mod2(const cgraph_size_t x);
/**
 * @brief Compute a value modulo 3
 */
extern cgraph_size_t cgraph_math_mod3(const cgraph_size_t x);
/**
 * @brief Compute the greatest common divisor
 */
extern cgraph_uint64_t cgraph_math_gcd(const cgraph_uint64_t x,
                                       const cgraph_uint64_t y);
/**
 * @brief Compute the least common multiple
 */
extern cgraph_uint64_t cgraph_math_lcm(const cgraph_uint64_t x,
                                       const cgraph_uint64_t y);
/**
 * @brief Compute a cyclic redundancy check value
 */
extern cgraph_uint64_t cgraph_math_crc(const cgraph_int_t bits,
                                       const cgraph_uint64_t init,
                                       const cgraph_uint64_t data,
                                       const cgraph_uint64_t poly);
/**
 * @brief Rotate the unsigned value right
 */
extern cgraph_uint64_t cgraph_math_rotr(const cgraph_int_t bits,
                                        const cgraph_uint64_t data);
/**
 * @brief Rotate the unsigned value left
 */
extern cgraph_uint64_t cgraph_math_rotl(const cgraph_int_t bits,
                                        const cgraph_uint64_t data);
/**
 * @brief Rotate a bit field right by one bit, inverting the wrapped bit
 */
extern cgraph_uint64_t cgraph_math_roundr(const cgraph_int_t bits,
                                          const cgraph_uint64_t data);
/**
 * @brief Rotate a bit field left by one bit, inverting the wrapped bit
 */
extern cgraph_uint64_t cgraph_math_roundl(const cgraph_int_t bits,
                                          const cgraph_uint64_t data);
/**
 * @brief Reserved helper for a right shift fold; currently returns zero
 */
extern cgraph_uint64_t cgraph_math_lsfrr(const cgraph_int_t bits,
                                         const cgraph_uint64_t data);
/**
 * @brief Reserved helper for a left shift fold; currently returns zero
 */
extern cgraph_uint64_t cgraph_math_lsfrl(const cgraph_int_t bits,
                                         const cgraph_uint64_t data);

#define cgraph_math_crc8(init, data, poly)                                     \
  cgraph_math_crc(8, (init), (data), (poly))
#define cgraph_math_crc16(init, data, poly)                                    \
  cgraph_math_crc(16, (init), (data), (poly))
#define cgraph_math_crc32(init, data, poly)                                    \
  cgraph_math_crc(32, (init), (data), (poly))
#define cgraph_math_crc64(init, data, poly)                                    \
  cgraph_math_crc(64, (init), (data), (poly))

/**
 * @brief Check whether the value is prime
 */
extern cgraph_bool_t cgraph_math_isprime(const cgraph_int_t data);
/**
 * @brief Generate all primes below the given limit
 */
extern cgraph_size_t cgraph_math_primes(const cgraph_int_t data,
                                        cgraph_int_t *primes,
                                        cgraph_int_t *isprime);
#define CGRAPH_MATH_COLLATZ_MAX SIZE_C(10000)
/**
 * @brief Check whether the value follows the Collatz sequence
 */
extern cgraph_bool_t cgraph_math_iscollatz(const cgraph_uint64_t data,
                                           const cgraph_size_t iter);
/**
 * @brief Fill a buffer with the Collatz sequence of an integer
 */
extern cgraph_uint64_t *cgraph_math_collatz(const cgraph_uint64_t data,
                                            cgraph_uint64_t *buffer,
                                            const cgraph_size_t bsize);

/**
 * @brief Convert agl to rad
 */
extern cgraph_float64_t cgraph_math_agl2rad(const cgraph_float64_t angle);
/**
 * @brief Convert rad to agl
 */
extern cgraph_float64_t cgraph_math_rad2agl(const cgraph_float64_t radian);

/**
 * @brief Round up to the nearest integer
 */
extern cgraph_float64_t cgraph_math_ceil(const cgraph_float64_t x);
/**
 * @brief Round down to the nearest integer
 */
extern cgraph_float64_t cgraph_math_floor(const cgraph_float64_t x);
/**
 * @brief Compute the base-2 logarithm
 */
extern cgraph_float64_t cgraph_math_log2(const cgraph_float64_t x);
/**
 * @brief Compute the logarithm with the given base
 */
extern cgraph_float64_t cgraph_math_logn(const cgraph_float64_t n,
                                         const cgraph_float64_t x);
/**
 * @brief Compute the four-quadrant arctangent
 */
extern cgraph_float64_t cgraph_math_atan2(const cgraph_float64_t x,
                                          const cgraph_float64_t y);
/**
 * @brief Compute the arctangent scaled by 2/pi
 */
extern cgraph_float64_t cgraph_math_2pixatan2(const cgraph_float64_t x,
                                              const cgraph_float64_t y);

/**
 * @brief Count occurrences of a digit in a decimal integer
 */
extern cgraph_size_t cgraph_math_deccnt(const cgraph_int_t x,
                                        const cgraph_int_t n);
/**
 * @brief Count occurrences of a digit in all numbers from 0 through x
 */
extern cgraph_size_t cgraph_math_rdeccnt(const cgraph_int_t x,
                                         const cgraph_int_t n);
/**
 * @brief Return the significant bit length
 */
extern cgraph_int_t cgraph_math_abitlen(const cgraph_uint_t data);
/**
 * @brief Check whether an integer is a power of two
 */
extern cgraph_bool_t cgraph_math_ispow2i(const cgraph_int_t x);
/**
 * @brief Compute two raised to the given integer power
 */
extern cgraph_int_t cgraph_math_pow2i(const cgraph_int_t n);
/**
 * @brief Compute the integer base-2 logarithm
 */
extern cgraph_int_t cgraph_math_log2i(const cgraph_int_t n);
/**
 * @brief Compute the integer power-of-two modulus
 */
extern cgraph_int_t cgraph_math_mod2i(const cgraph_int_t x);
/**
 * @brief Reduce an integer modulo two raised to the given power
 */
extern cgraph_int_t cgraph_math_rmod2i(const cgraph_int_t x,
                                       const cgraph_int_t n);
/**
 * @brief Convert binary to gray
 */
extern cgraph_uint_t cgraph_math_bin2gray(const cgraph_uint_t data);
/**
 * @brief Convert gray to binary
 */
extern cgraph_uint_t cgraph_math_gray2bin(const cgraph_uint_t data);
/**
 * @brief Convert int to BCD
 */
extern cgraph_uint_t cgraph_math_int2bcd(const cgraph_uint_t data);
/**
 * @brief Convert BCD to int
 */
extern cgraph_uint_t cgraph_math_bcd2int(const cgraph_uint_t data);

/**
 * @brief Round a positive integer up to the next power of two
 */
extern cgraph_int_t cgraph_math_ceili_pow2(const cgraph_int_t x);
/**
 * @brief Compute the ceiling of an integer division
 */
extern cgraph_int_t cgraph_math_ceili(const cgraph_int_t x,
                                      const cgraph_int_t y);
/**
 * @brief Compute the floor of an integer division
 */
extern cgraph_int_t cgraph_math_floori(const cgraph_int_t x,
                                       const cgraph_int_t y);
/**
 * @brief Raise an integer to a non-negative integer power
 */
extern cgraph_int_t cgraph_math_powi(const cgraph_int_t x,
                                     const cgraph_int_t n);
/**
 * @brief Raise an integer to a non-negative power modulo mod
 */
extern cgraph_int_t cgraph_math_powi_modi(const cgraph_int_t x,
                                          const cgraph_int_t n,
                                          const cgraph_int_t mod);
/**
 * @brief Multiply two integers using bitwise doubling
 */
extern cgraph_int_t cgraph_math_muli(const cgraph_int_t x,
                                     const cgraph_int_t y);
/**
 * @brief Multiply two integers modulo mod using bitwise doubling
 */
extern cgraph_int_t cgraph_math_muli_modi(const cgraph_int_t x,
                                          const cgraph_int_t y,
                                          const cgraph_int_t mod);

/**  function to add and delete nan-type strings */
extern void cgraph_math_addnan(const cgraph_char_t *str);
/**
 * @brief Remove a registered NaN spelling (currently a no-op)
 */
extern void cgraph_math_delnan(void);
/**
 * @brief Check whether a string denotes NaN
 */
extern cgraph_bool_t cgraph_math_isnan(const cgraph_char_t *str);
/**
 * @brief Register an infinity spelling for math parsing (currently a no-op)
 */
extern void cgraph_math_addinf(const cgraph_char_t *str);
/**
 * @brief Remove a registered infinity spelling (currently a no-op)
 */
extern void cgraph_math_delinf(void);
/**
 * @brief Check whether a string denotes infinity
 */
extern cgraph_bool_t cgraph_math_isinf(const cgraph_char_t *str);

/** Activation Functions defined in Neural Networks */
/** Function 1 : sigmoid */
extern cgraph_float64_t cgraph_math_sigmoid(const cgraph_float64_t x);
/** Function 2 : tanh */
extern cgraph_float64_t cgraph_math_tanh(const cgraph_float64_t x);
/** Function 3 : ReLU */
extern cgraph_float64_t cgraph_math_relu(const cgraph_float64_t x);
/** Function 4 : Leaky ReLU */
extern cgraph_float64_t cgraph_math_leaky_relu(const cgraph_float64_t x,
                                               const cgraph_float64_t a);
/** Function 5 : ELU  */
extern cgraph_float64_t cgraph_math_elu(const cgraph_float64_t x,
                                        const cgraph_float64_t a);
/** Function 6 : PReLU */
extern cgraph_float64_t cgraph_math_prelu(const cgraph_float64_t x,
                                          const cgraph_float64_t a);
/** Function 7 : Swish */
extern cgraph_float64_t cgraph_math_swish(const cgraph_float64_t x);
/** Function 8 : Softplus */
extern cgraph_float64_t cgraph_math_softplus(const cgraph_float64_t x);

/** RGB Color Generator */
typedef cgraph_uint32_t cgraph_color_t;
typedef enum {
  /* 15 bits */
  CGRAPH_MATH_RGB555 = 0,
  /* 16 bits */
  CGRAPH_MATH_RGB565 = 1,
  CGRAPH_MATH_RGB4444 = 2,
  CGRAPH_MATH_RGB1555 = 3,
  /* 24 bits */
  CGRAPH_MATH_RGB24 = 4,
  CGRAPH_MATH_RGB888 = 4,
  /* 32 bits */
  CGRAPH_MATH_RGB32 = 5,
  CGRAPH_MATH_RGB8888 = 5,
  CGRAPH_MATH_RGB2TTT = 6
} cgraph_ctype_t;
/**
 * @brief Return the channel mask for a color format
 */
extern cgraph_color_t cgraph_math_rgbmask(cgraph_ctype_t ctype);
/**
 * @brief Return the number of bits in a color format
 */
extern cgraph_size_t cgraph_math_rgbbits(cgraph_ctype_t ctype);

/**
 * @brief Check whether a color has bits outside its format mask
 */
extern cgraph_bool_t cgraph_math_colchk(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Mask a color to the bit width of its format
 */
extern cgraph_color_t cgraph_math_colfmt(const cgraph_ctype_t ctype,
                                         const cgraph_color_t color);
/**
 * @brief Convert RGB to a
 */
extern cgraph_color_t cgraph_math_rgb2a(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Convert RGB to GBR
 */
extern cgraph_color_t cgraph_math_rgb2gbr(const cgraph_ctype_t ctype,
                                          const cgraph_color_t color);
/**
 * @brief Convert RGB to BGR
 */
extern cgraph_color_t cgraph_math_rgb2bgr(const cgraph_ctype_t ctype,
                                          const cgraph_color_t color);
/**
 * @brief Convert ARGB to color
 */
extern cgraph_color_t cgraph_math_argb2col(const cgraph_ctype_t ctype,
                                           const cgraph_color_t a,
                                           const cgraph_color_t r,
                                           const cgraph_color_t g,
                                           const cgraph_color_t b);
#define cgraph_math_rgb2col(ctype, r, g, b)                                    \
  cgraph_math_argb2col((ctype), UINT32_C(0), (r), (g), (b))
#define cgraph_math_rgb2argb(ctype, r, g, b)                                   \
  cgraph_math_argb2col((ctype), ((r) + (g) + (b)) / 3, (r), (g), (b))
#define cgraph_math_rgb2argb_min(ctype, r, g, b)                               \
  cgraph_math_argb2col((ctype), CGRAPH_MIN3V(r, g, b), (r), (g), (b))
#define cgraph_math_rgb2argb_max(ctype, r, g, b)                               \
  cgraph_math_argb2col((ctype), CGRAPH_MAX3V(r, g, b), (r), (g), (b))
/**
 * @brief Add an ARGB alpha channel from RGB grayscale luminance
 */
extern cgraph_color_t cgraph_math_rgb2argb_gray(const cgraph_ctype_t ctype,
                                                const cgraph_color_t r,
                                                const cgraph_color_t g,
                                                const cgraph_color_t b);
/**
 * @brief Add an ARGB alpha channel from RGB Y luminance
 */
extern cgraph_color_t cgraph_math_rgb2argb_y(const cgraph_ctype_t ctype,
                                             const cgraph_color_t r,
                                             const cgraph_color_t g,
                                             const cgraph_color_t b);
/**
 * @brief Convert color to a
 */
extern cgraph_color_t cgraph_math_col2a(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Convert color to r
 */
extern cgraph_color_t cgraph_math_col2r(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Convert color to g
 */
extern cgraph_color_t cgraph_math_col2g(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Convert color to b
 */
extern cgraph_color_t cgraph_math_col2b(const cgraph_ctype_t ctype,
                                        const cgraph_color_t color);
/**
 * @brief Convert color to decimal
 */
extern const cgraph_char_t *cgraph_math_col2dec(const cgraph_ctype_t ctype,
                                                const cgraph_color_t color);
/**
 * @brief Convert color to hexadecimal
 */
extern const cgraph_char_t *cgraph_math_col2hex(const cgraph_ctype_t ctype,
                                                const cgraph_color_t color);
/**
 * @brief Convert decimal to color
 */
extern cgraph_color_t cgraph_math_dec2col(const cgraph_ctype_t ctype,
                                          const cgraph_char_t *color);
/**
 * @brief Convert hexadecimal to color
 */
extern cgraph_color_t cgraph_math_hex2col(const cgraph_ctype_t ctype,
                                          const cgraph_char_t *color);
/**
 * @brief Linearly interpolate between two colors
 */
extern cgraph_color_t cgraph_math_lerpcolor(const cgraph_ctype_t ctype,
                                            const cgraph_color_t s,
                                            const cgraph_color_t e,
                                            const cgraph_int_t times,
                                            const cgraph_int_t step);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_MATH_H__ */
