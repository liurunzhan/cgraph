/**
 * @file cgraph_complex.h
 * @brief the apis of DATA TYPE cgraph_complex_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_COMPLEX_H__
#define __CGRAPH_COMPLEX_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

#include "cgraph_template_off.h"
#define TYPE_COMPLEX
#include "cgraph_template.h"

#define DATA_INUM (2)
#define DATA_NAME float64
#define DATA_TYPE TYPE_T(DATA_NAME)
#define DATA_ID ID_T(FLOAT64)
#define DATA_BITS CGRAPH_FLOAT64_BITS
#define DATA_ZERO DBL_C(0.0)
#define DATA_ONE DBL_C(1.0)
#define DATA_ONES DBL_C(1.0)
#define DATA_MIN CGRAPH_FLOAT64_MIN
#define DATA_MAX CGRAPH_FLOAT64_MAX
#define DATA_NAN CGRAPH_FLOAT64_NAN
#define DATA_INF CGRAPH_FLOAT64_INF
#define DATA_PINF CGRAPH_FLOAT64_PINF
#define DATA_NINF CGRAPH_FLOAT64_NINF
#define DATA_EPSILON CGRAPH_FLOAT64_EPSILON
#define DATA_EPSILON_LEN CGRAPH_FLOAT64_BITS

#define NAME complex
#define TYPE TYPE_T(NAME)
#define ID ID_T(COMPLEX)
#define BITS (sizeof(TYPE))
#define IN_FMT_REAL "%lf"
#define IN_FMT_IMAG "i%lf"
#define IN_FMT IN_FMT_REAL "+" IN_FMT_IMAG
#define OUT_FMT_REAL "%g"
#define OUT_FMT_IMAG "i%g"
#define OUT_FMT OUT_FMT_REAL "+" OUT_FMT_IMAG
#if __STDC_VERSION__ >= 199901L
#define ZERO ((TYPE){{DATA_ZERO, DATA_ZERO}})
#define ONE ((TYPE){{DATA_ONE, DATA_ZERO}})
#define ONES ((TYPE){{DATA_ONE, DATA_ONE}})
#define MIN ((TYPE){{DATA_MIN, DATA_MIN}})
#define MAX ((TYPE){{DATA_MAX, DATA_MAX}})
#define NAN ((TYPE){{DATA_NAN, DATA_NAN}})
#define INF ((TYPE){{DATA_INF, DATA_INF}})
#define PINF ((TYPE){{DATA_PINF, DATA_PINF}})
#define NINF ((TYPE){{DATA_NINF, DATA_NINF}})
#else
#define ZERO FUNCTION(NAME, zero)()
#define ONE FUNCTION(NAME, one)()
#define ONES FUNCTION(NAME, ones)()
#define MIN FUNCTION(NAME, min)()
#define MAX FUNCTION(NAME, max)()
#define NAN FUNCTION(NAME, nan)()
#define INF FUNCTION(NAME, inf)()
#define PINF FUNCTION(NAME, pinf)()
#define NINF FUNCTION(NAME, ninf)()
#endif

/**
 * @struct cgraph_complex_t
 * @brief the object of complex number
 */
typedef struct {
  DATA_TYPE data[DATA_INUM];
} cgraph_complex_t;

#if DATA_INUM != 2
#error DATA_INUM must be defined as 2, or will throw a compilation error
#endif

#define COMPLEX_REAL(x) ((x).data[0])
#define COMPLEX_IMAG(x) ((x).data[1])
#define COMPLEX_MAG2(x)                                                        \
  ((COMPLEX_REAL(x) * COMPLEX_REAL(x)) + (COMPLEX_IMAG(x) * COMPLEX_IMAG(x)))

/** template module */
#define CGRAPH_COMPLEX_CBUF_SIZE CGRAPH_CBUF_SIZE0
#include "cgraph_template_cbuf.ht"

#include "cgraph_template_data.ht"

/** initial function */
extern TYPE FUNCTION(NAME, initma)(const DATA_TYPE mag, const DATA_TYPE angle);
/**
 * @brief Initialize from a magnitude
 */
extern TYPE FUNCTION(NAME, initm)(const DATA_TYPE mag);
/**
 * @brief Initialize from an angle
 */
extern TYPE FUNCTION(NAME, inita)(const DATA_TYPE angle);
/**
 * @brief Initialize from real and imaginary parts
 */
extern TYPE FUNCTION(NAME, initri)(const DATA_TYPE real, const DATA_TYPE imag);
/**
 * @brief Initialize from a real part
 */
extern TYPE FUNCTION(NAME, initr)(const DATA_TYPE real);
/**
 * @brief Initialize from an imaginary part
 */
extern TYPE FUNCTION(NAME, initi)(const DATA_TYPE imag);
/**
 * @brief Return the multiplicative identity value
 */
extern TYPE FUNCTION(NAME, unit)(const cgraph_int_t n, const cgraph_int_t i);
/**
 * @brief Return the reciprocal unit value
 */
extern TYPE FUNCTION(NAME, unit_inv)(const cgraph_int_t n,
                                     const cgraph_int_t i);

/**
 * @brief Initialize from another complex value
 */
extern TYPE FUNCTION(NAME, initcri)(const TYPE x);
/**
 * @brief Initialize from the real part of a complex value
 */
extern TYPE FUNCTION(NAME, initcr)(const TYPE x);
/**
 * @brief Initialize from the imaginary part of a complex value
 */
extern TYPE FUNCTION(NAME, initci)(const TYPE x);

/** complex number mathematical functions */
extern cgraph_bool_t FUNCTION(NAME, isreal)(const TYPE x);
/**
 * @brief Check whether the complex value has no real part
 */
extern cgraph_bool_t FUNCTION(NAME, isimag)(const TYPE x);

/**
 * @brief Compare complex magnitudes with the greater-than rule for
 *        cgraph_complex_t
 */
extern cgraph_bool_t FUNCTION(NAME, mgt)(const TYPE x, const TYPE y);
/**
 * @brief Compare complex magnitudes with the greater-than-or-equal rule for
 *        cgraph_complex_t
 */
extern cgraph_bool_t FUNCTION(NAME, mge)(const TYPE x, const TYPE y);
/**
 * @brief Compare complex magnitudes with the less-than rule
 */
extern cgraph_bool_t FUNCTION(NAME, mlt)(const TYPE x, const TYPE y);
/**
 * @brief Compare complex magnitudes with the less-than-or-equal rule for
 *        cgraph_complex_t
 */
extern cgraph_bool_t FUNCTION(NAME, mle)(const TYPE x, const TYPE y);

/**
 * @brief Compare component values with the greater-than rule
 */
extern cgraph_bool_t FUNCTION(NAME, dgt)(const TYPE x, const TYPE y);
/**
 * @brief Compare component values with the greater-than-or-equal rule for
 *        cgraph_complex_t
 */
extern cgraph_bool_t FUNCTION(NAME, dge)(const TYPE x, const TYPE y);
/**
 * @brief Compare component values with the less-than rule
 */
extern cgraph_bool_t FUNCTION(NAME, dlt)(const TYPE x, const TYPE y);
/**
 * @brief Compare component values with the less-than-or-equal rule for
 *        cgraph_complex_t
 */
extern cgraph_bool_t FUNCTION(NAME, dle)(const TYPE x, const TYPE y);

/**
 * @brief Return the real component
 */
extern DATA_TYPE FUNCTION(NAME, real)(const TYPE x);
/**
 * @brief Return the imaginary component
 */
extern DATA_TYPE FUNCTION(NAME, imag)(const TYPE x);
/**
 * @brief Compute the squared magnitude
 */
extern DATA_TYPE FUNCTION(NAME, mag2)(const TYPE x);
/**
 * @brief Compute the inverse squared magnitude
 */
extern DATA_TYPE FUNCTION(NAME, mag2_inv)(const TYPE x);
/**
 * @brief Compute the magnitude
 */
extern DATA_TYPE FUNCTION(NAME, mag)(const TYPE x);
/**
 * @brief Compute the inverse magnitude
 */
extern DATA_TYPE FUNCTION(NAME, mag_inv)(const TYPE x);
/**
 * @brief Compute the angle
 */
extern DATA_TYPE FUNCTION(NAME, angle)(const TYPE x);
/**
 * @brief Compute the angle between two vectors
 */
extern DATA_TYPE FUNCTION(NAME, inagl)(const TYPE x, const TYPE y);
/**
 * @brief Compute the distance between two values
 */
extern DATA_TYPE FUNCTION(NAME, dist)(const TYPE x, const TYPE y);
/**
 * @brief Compute the magnitude as a scalar
 */
extern DATA_TYPE FUNCTION(NAME, fabs)(const TYPE x);

/**
 * @brief Return the minimum component
 */
extern DATA_TYPE FUNCTION(NAME, dmin)(const TYPE x);
/**
 * @brief Return the maximum component
 */
extern DATA_TYPE FUNCTION(NAME, dmax)(const TYPE x);
/**
 * @brief Return the sum of components
 */
extern DATA_TYPE FUNCTION(NAME, dsum)(const TYPE x);

/**
 * @brief Normalize a value to unit magnitude
 */
extern TYPE FUNCTION(NAME, std)(const TYPE x);
/**
 * @brief Compute the complex conjugate
 */
extern TYPE FUNCTION(NAME, conj)(const TYPE x);
/**
 * @brief Compute the negated conjugate
 */
extern TYPE FUNCTION(NAME, iconj)(const TYPE x);
/**
 * @brief power 2 function : (a+ib)^2 = (a^2-b^2) + i2ab
 */
extern TYPE FUNCTION(NAME, pow2)(const TYPE x);
/**
 * @brief power 3 function : (a+ib)^3 = a^3+i3a^2b-3ab^2-ib3 = a(a^2-3b^2) +
 *        ib(3a^2-b^2)
 */
extern TYPE FUNCTION(NAME, pow3)(const TYPE x);
/**
 * @brief Multiply a complex value by the imaginary unit
 */
extern TYPE FUNCTION(NAME, mul1i)(const TYPE x);
/**
 * @brief Negate a complex value
 */
extern TYPE FUNCTION(NAME, mul2i)(const TYPE x);
/**
 * @brief Multiply a complex value by the negative imaginary unit for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, mul3i)(const TYPE x);
/**
 * @brief Return the complex value unchanged
 */
extern TYPE FUNCTION(NAME, mul4i)(const TYPE x);
/**
 * @brief Compute the dot product
 */
extern TYPE FUNCTION(NAME, dot)(const TYPE x, const TYPE y);
/**
 * @brief Compute the conjugate dot product
 */
extern TYPE FUNCTION(NAME, dotconj)(const TYPE x, const TYPE y);
/**
 * @brief Compute (1 + x) / (1 - x)
 */
extern TYPE FUNCTION(NAME, oxads)(const TYPE x);
/**
 * @brief Compute (x + 1) / (x - 1)
 */
extern TYPE FUNCTION(NAME, adsxo)(const TYPE x);

/**
 * @brief Add the real components
 */
extern TYPE FUNCTION(NAME, rdadd)(const TYPE x, const TYPE y);
/**
 * @brief Subtract the real components
 */
extern TYPE FUNCTION(NAME, rdsub)(const TYPE x, const TYPE y);
/**
 * @brief Multiply the real components
 */
extern TYPE FUNCTION(NAME, rdmul)(const TYPE x, const TYPE y);
/**
 * @brief Divide the real components
 */
extern TYPE FUNCTION(NAME, rddiv)(const TYPE x, const TYPE y);
/**
 * @brief Compute the real-component remainder
 */
extern TYPE FUNCTION(NAME, rdmod)(const TYPE x, const TYPE y);
/**
 * @brief Raise the real components to a power
 */
extern TYPE FUNCTION(NAME, rdpow)(const TYPE x, const TYPE y);

/**
 * @brief Add the imaginary components
 */
extern TYPE FUNCTION(NAME, idadd)(const TYPE x, const TYPE y);
/**
 * @brief Subtract the imaginary components
 */
extern TYPE FUNCTION(NAME, idsub)(const TYPE x, const TYPE y);
/**
 * @brief Multiply the imaginary components
 */
extern TYPE FUNCTION(NAME, idmul)(const TYPE x, const TYPE y);
/**
 * @brief Divide the imaginary components
 */
extern TYPE FUNCTION(NAME, iddiv)(const TYPE x, const TYPE y);
/**
 * @brief Compute the imaginary-component remainder
 */
extern TYPE FUNCTION(NAME, idmod)(const TYPE x, const TYPE y);
/**
 * @brief Raise the imaginary components to a power
 */
extern TYPE FUNCTION(NAME, idpow)(const TYPE x, const TYPE y);

/**
 * @brief Compute the natural logarithm
 */
extern TYPE FUNCTION(NAME, log)(const TYPE x);
/**
 * @brief Compute the base-2 logarithm
 */
extern TYPE FUNCTION(NAME, log2)(const TYPE x);
/**
 * @brief Compute the base-10 logarithm
 */
extern TYPE FUNCTION(NAME, log10)(const TYPE x);
/**
 * @brief Compute the exponential
 */
extern TYPE FUNCTION(NAME, exp)(const TYPE x);
/**
 * @brief Compute the square root
 */
extern TYPE FUNCTION(NAME, sqrt)(const TYPE x);
/**
 * @brief Raise a value to the given power
 */
extern TYPE FUNCTION(NAME, pow)(const TYPE x, const TYPE y);
/**
 * @brief Compute the remainder of a division
 */
extern TYPE FUNCTION(NAME, mod)(const TYPE x, const TYPE y);

/**
 * @brief Compute the sine
 */
extern TYPE FUNCTION(NAME, sin)(const TYPE x);
/**
 * @brief Compute the cosine
 */
extern TYPE FUNCTION(NAME, cos)(const TYPE x);
/**
 * @brief Compute the tangent
 */
extern TYPE FUNCTION(NAME, tan)(const TYPE x);
/**
 * @brief Compute the cotangent
 */
extern TYPE FUNCTION(NAME, cot)(const TYPE x);
/**
 * @brief Compute the secant
 */
extern TYPE FUNCTION(NAME, sec)(const TYPE x);
/**
 * @brief Compute the cosecant
 */
extern TYPE FUNCTION(NAME, csc)(const TYPE x);

/**
 * @brief Compute the hyperbolic sine
 */
extern TYPE FUNCTION(NAME, sinh)(const TYPE x);
/**
 * @brief Compute the hyperbolic cosine
 */
extern TYPE FUNCTION(NAME, cosh)(const TYPE x);
/**
 * @brief Compute the hyperbolic tangent
 */
extern TYPE FUNCTION(NAME, tanh)(const TYPE x);
/**
 * @brief Compute the hyperbolic cotangent
 */
extern TYPE FUNCTION(NAME, coth)(const TYPE x);
/**
 * @brief Compute the hyperbolic secant
 */
extern TYPE FUNCTION(NAME, sech)(const TYPE x);
/**
 * @brief Compute the hyperbolic cosecant
 */
extern TYPE FUNCTION(NAME, csch)(const TYPE x);

/**
 * @brief Compute the arcsine
 */
extern TYPE FUNCTION(NAME, asin)(const TYPE x);
/**
 * @brief Compute the arccosine
 */
extern TYPE FUNCTION(NAME, acos)(const TYPE x);
/**
 * @brief Compute the arctangent
 */
extern TYPE FUNCTION(NAME, atan)(const TYPE x);

/**
 * @brief Compute the hyperbolic inverse sine
 */
extern TYPE FUNCTION(NAME, asinh)(const TYPE x);
/**
 * @brief Compute the inverse hyperbolic cosine
 */
extern TYPE FUNCTION(NAME, acosh)(const TYPE x);
/**
 * @brief Compute the hyperbolic inverse tangent
 */
extern TYPE FUNCTION(NAME, atanh)(const TYPE x);
/**
 * @brief Compute the hyperbolic inverse cotangent
 */
extern TYPE FUNCTION(NAME, acoth)(const TYPE x);

/**
 * @brief Add a real scalar to a complex value
 */
extern TYPE FUNCTION(NAME, addr)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Subtract a real scalar from a complex value
 */
extern TYPE FUNCTION(NAME, subr)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Multiply a complex value by a real scalar
 */
extern TYPE FUNCTION(NAME, mulr)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Divide a complex value by a real scalar
 */
extern TYPE FUNCTION(NAME, divr)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Compute a complex value modulo a real scalar
 */
extern TYPE FUNCTION(NAME, modr)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Raise a complex value to a real power
 */
extern TYPE FUNCTION(NAME, powr)(const TYPE x, const DATA_TYPE y);

/**
 * @brief Add a real scalar to a complex value
 */
extern TYPE FUNCTION(NAME, rxadd)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Subtract a complex value from a real scalar
 */
extern TYPE FUNCTION(NAME, rxsub)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Multiply a complex value by a real scalar
 */
extern TYPE FUNCTION(NAME, rxmul)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Divide a complex value by a real scalar
 */
extern TYPE FUNCTION(NAME, rxdiv)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Reduce a real scalar modulo the magnitude of a complex value for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, rxmod)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Raise a real scalar to a complex power
 */
extern TYPE FUNCTION(NAME, rxpow)(const DATA_TYPE x, const TYPE y);

/**
 * @brief Add a scalar to the imaginary part of a complex value
 */
extern TYPE FUNCTION(NAME, addi)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Subtract a scalar from the imaginary part of a complex value for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, subi)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Multiply a complex value by an imaginary scalar
 */
extern TYPE FUNCTION(NAME, muli)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Divide a complex value by an imaginary scalar
 */
extern TYPE FUNCTION(NAME, divi)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Reduce both components of a complex value modulo a scalar for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, modi)(const TYPE x, const DATA_TYPE y);
/**
 * @brief Raise a complex value to an imaginary power
 */
extern TYPE FUNCTION(NAME, powi)(const TYPE x, const DATA_TYPE y);

/**
 * @brief Add a scalar to the imaginary part of a complex value for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, ixadd)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Subtract a complex value from an imaginary scalar
 */
extern TYPE FUNCTION(NAME, ixsub)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Multiply a complex value by an imaginary scalar
 */
extern TYPE FUNCTION(NAME, ixmul)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Divide an imaginary scalar by a complex value
 */
extern TYPE FUNCTION(NAME, ixdiv)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Reduce an imaginary scalar modulo the magnitude of a complex value for
 *        cgraph_complex_t
 */
extern TYPE FUNCTION(NAME, ixmod)(const DATA_TYPE x, const TYPE y);
/**
 * @brief Raise an imaginary scalar to a complex power
 */
extern TYPE FUNCTION(NAME, ixpow)(const DATA_TYPE x, const TYPE y);

/**
 * @brief Fast Fourier Transform (fft)
 */
extern TYPE *FUNCTION(NAME, fft)(TYPE *cthis, const cgraph_size_t len);
/**
 * @brief Inverse Fast Fourier Transform
 */
extern TYPE *FUNCTION(NAME, ifft)(TYPE *cthis, const cgraph_size_t len);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_MACRO_CFLAG__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_COMPLEX_H__ */
