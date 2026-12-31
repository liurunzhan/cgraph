#include "cgraph_base.h"
#include "cgraph_float64.h"

/** object cgraph_point3d_t header */
#include "cgraph_point3d.h"

/** template module */
#include "template_point.ct"

/**
 * @brief Print the value to a file stream for cgraph_point3d_t
 */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE cthis) {
  return cgraph_file_fprintf(fp, OUT_FMT, POINT3D_X(cthis), POINT3D_Y(cthis),
                             POINT3D_Z(cthis));
}

/**
 * @brief Compute a hash of the value for cgraph_point3d_t
 */
cgraph_size_t FUNCTION(NAME, hash)(const TYPE cthis) {
  cgraph_size_t hash = USIZE_C(314159);
  hash *= POINT3D_X(cthis);
  hash += hash * POINT3D_Y(cthis);
  hash += hash * POINT3D_Z(cthis);

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_point3d_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE cthis) {
  return CGRAPH_NTEST(DATA_ISNAN(cthis));
}

/**
 * @brief Return the sign bit information for cgraph_point3d_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE x) {
  return DATA_GT(0.0, POINT3D_X(x)) + DATA_GT(0.0, POINT3D_Y(x)) + 1;
}

/**
 * @brief Check whether the value is zero for cgraph_point3d_t
 */
cgraph_bool_t FUNCTION(NAME, iszero)(const TYPE cthis) {
  return CGRAPH_TEST(DATA_EQ(0.0, POINT3D_X(cthis)) &&
                     DATA_EQ(0.0, POINT3D_Y(cthis)) &&
                     DATA_EQ(0.0, POINT3D_Z(cthis)));
}

/**
 * @brief Compute the squared magnitude for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, mag2)(const TYPE x) { return POINT3D_MAG2(x); }

/**
 * @brief Compute the inverse squared magnitude for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, mag2_inv)(const TYPE x) {
  return DATA_ONE / POINT3D_MAG2(x);
}

/**
 * @brief Compute the magnitude for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, mag)(const TYPE x) { return sqrt(POINT3D_MAG2(x)); }

/**
 * @brief Compute the inverse magnitude for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, mag_inv)(const TYPE x) {
  return DATA_ONE / FUNCTION(NAME, mag)(x);
}

/**
 * @brief Compute the angle for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, angle)(const TYPE x) {
  return FUNCTION(NAME, xangle)(x);
}

/**
 * @brief Compute the angle around the x axis for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, xangle)(const TYPE x) {
  return acos(POINT3D_X(x) / FUNCTION(NAME, mag)(x));
}

/**
 * @brief Compute the angle around the y axis for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, yangle)(const TYPE x) {
  return acos(POINT3D_Y(x) / FUNCTION(NAME, mag)(x));
}

/**
 * @brief Compute the angle around the z axis for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, zangle)(const TYPE x) {
  return acos(POINT3D_Z(x) / FUNCTION(NAME, mag)(x));
}

/**
 * @brief Return the minimum component for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, dmin)(const TYPE x) {
  DATA_TYPE min =
      DATA_LT(POINT3D_X(x), POINT3D_Y(x)) ? POINT3D_X(x) : POINT3D_Y(x);

  return DATA_LT(min, POINT3D_Z(x)) ? min : POINT3D_Z(x);
}

/**
 * @brief Return the maximum component for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, dmax)(const TYPE x) {
  DATA_TYPE max =
      DATA_GT(POINT3D_X(x), POINT3D_Y(x)) ? POINT3D_X(x) : POINT3D_Y(x);

  return DATA_GT(max, POINT3D_Z(x)) ? max : POINT3D_Z(x);
}

/**
 * @brief Return the sum of components for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, dsum)(const TYPE x) {
  return POINT3D_X(x) + POINT3D_Y(x) + POINT3D_Z(x);
}

/**
 * @brief Initialize from the x component for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpx)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Initialize from the y component for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpy)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = DATA_ZERO;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Initialize from the z component for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpz)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = DATA_ZERO;
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Initialize from the x and y components for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpxy)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Initialize from the x and z components for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpxz)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Initialize from the y and z components for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, initpyz)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = DATA_ZERO;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Return the zero value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zero)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_ZERO;
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return the one value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, one)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_ONE;
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return a value filled with ones for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ones)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_ONE;
  POINT3D_Y(res) = DATA_ONE;
  POINT3D_Z(res) = DATA_ONE;

  return res;
}

/**
 * @brief Generate a random value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, rand)(void) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, rand)();
  POINT3D_Y(res) = FUNCTION(DATA_NAME, rand)();
  POINT3D_Z(res) = FUNCTION(DATA_NAME, rand)();

  return res;
}

/**
 * @brief Return the minimum representable value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, min)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_MIN;
  POINT3D_Y(res) = DATA_MIN;
  POINT3D_Z(res) = DATA_MIN;

  return res;
}

/**
 * @brief Return the maximum representable value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, max)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_MAX;
  POINT3D_Y(res) = DATA_MAX;
  POINT3D_Z(res) = DATA_MAX;

  return res;
}

/**
 * @brief Return a NaN value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, nan)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_NAN;
  POINT3D_Y(res) = DATA_NAN;
  POINT3D_Z(res) = DATA_NAN;

  return res;
}

/**
 * @brief Return an infinite value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, inf)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_INF;
  POINT3D_Y(res) = DATA_INF;
  POINT3D_Z(res) = DATA_INF;

  return res;
}

/**
 * @brief Return positive infinity for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, pinf)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_PINF;
  POINT3D_Y(res) = DATA_PINF;
  POINT3D_Z(res) = DATA_PINF;

  return res;
}

/**
 * @brief Return negative infinity for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ninf)(void) {
  TYPE res;
  POINT3D_X(res) = DATA_NINF;
  POINT3D_Y(res) = DATA_NINF;
  POINT3D_Z(res) = DATA_NINF;

  return res;
}

/**
 * @brief Reverse the value or its component order for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, rev)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_Z(x);
  POINT3D_Y(res) = POINT3D_X(x);
  POINT3D_Z(res) = POINT3D_Y(x);

  return res;
}

/**
 * @brief Reverse the components in pairs for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, rev2)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_Y(x);
  POINT3D_Y(res) = POINT3D_Z(x);
  POINT3D_Z(res) = POINT3D_X(x);

  return res;
}

/**
 * @brief Transpose or swap components of the value for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, trans)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_Z(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_X(x);

  return res;
}

/**
 * @brief Return the additive inverse or opposite value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, opp)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = -POINT3D_X(x);
  POINT3D_Y(res) = -POINT3D_Y(x);
  POINT3D_Z(res) = -POINT3D_Z(x);

  return res;
}

/**
 * @brief Compute the absolute value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, abs)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, abs)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, abs)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, abs)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Return the multiplicative inverse for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, inv)(const TYPE x) {
  const DATA_TYPE mag2_inv = FUNCTION(NAME, mag2_inv)(x);
  TYPE res;
  POINT3D_X(res) = mag2_inv * POINT3D_X(x);
  POINT3D_Y(res) = mag2_inv * POINT3D_Y(x);
  POINT3D_Z(res) = mag2_inv * POINT3D_Z(x);

  return res;
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, std)(const TYPE x) {
  const DATA_TYPE mag_inv = FUNCTION(NAME, mag_inv)(x);
  TYPE res;
  POINT3D_X(res) = mag_inv * POINT3D_X(x);
  POINT3D_Y(res) = mag_inv * POINT3D_Y(x);
  POINT3D_Z(res) = mag_inv * POINT3D_Z(x);

  return res;
}

/**
 * @brief Square a value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, pow2)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(x);

  return res;
}

/**
 * @brief Cube a value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, pow3)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(x) * POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(x) * POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(x) * POINT3D_Z(x);

  return res;
}

/**
 * @brief Compute the square root for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, sqrt)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, sqrt)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, sqrt)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, sqrt)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the cube root for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, cube)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, cube)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, cube)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, cube)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Shift the value left by the given count for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, shl)(const TYPE x, const cgraph_size_t len) {
  TYPE res = x;
  if (1 == len) {
    POINT3D_X(res) = DATA_ZERO;
    POINT3D_Y(res) = POINT3D_X(x);
    POINT3D_Z(res) = POINT3D_Y(x);
  } else if (2 == len) {
    POINT3D_X(res) = DATA_ZERO;
    POINT3D_Y(res) = DATA_ZERO;
    POINT3D_Z(res) = POINT3D_X(x);
  } else if (-1 == len) {
    POINT3D_X(res) = POINT3D_Y(x);
    POINT3D_Y(res) = POINT3D_Z(x);
    POINT3D_Z(res) = DATA_ZERO;
  } else if (-2 == len) {
    POINT3D_X(res) = POINT3D_Z(x);
    POINT3D_Y(res) = DATA_ZERO;
    POINT3D_Z(res) = DATA_ZERO;
  } else if (0 != len) {
    POINT3D_X(res) = DATA_ZERO;
    POINT3D_Y(res) = DATA_ZERO;
  }

  return res;
}

/**
 * @brief Rotate the value left by the given count for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, rol)(const TYPE x, const cgraph_size_t len) {
  cgraph_size_t len_mod = cgraph_math_mod3(len);
  TYPE res = x;
  if (1 == len_mod) {
    POINT3D_X(res) = POINT3D_Z(x);
    POINT3D_Y(res) = POINT3D_X(x);
    POINT3D_Z(res) = POINT3D_Y(x);
  } else if (2 == len_mod) {
    POINT3D_X(res) = POINT3D_Z(x);
    POINT3D_Y(res) = POINT3D_Y(x);
    POINT3D_Z(res) = POINT3D_X(x);
  } else if (-1 == len_mod) {
    POINT3D_X(res) = POINT3D_Y(x);
    POINT3D_Y(res) = POINT3D_Z(x);
    POINT3D_Z(res) = POINT3D_X(x);
  } else if (-2 == len_mod) {
    POINT3D_X(res) = POINT3D_Z(x);
    POINT3D_Y(res) = POINT3D_Y(x);
    POINT3D_Z(res) = POINT3D_X(x);
  }

  return res;
}

/**
 * det(x, y, z) = |[[x1, y1, z1], [x2, y2, z2], [x3, y3, z3]]| =
 * x1*(y2*z3-z2*y3) - y1*(x1*z3-x3*z1) + z1*(x1*y2-x2*y1)
 */
DATA_TYPE FUNCTION(NAME, det)(const TYPE x, const TYPE y, const TYPE z) {
  return POINT3D_X(x) *
             (POINT3D_Y(y) * POINT3D_Z(z) - POINT3D_Y(z) * POINT3D_Z(y)) -
         POINT3D_Y(x) *
             (POINT3D_X(x) * POINT3D_Z(z) - POINT3D_X(z) * POINT3D_Z(x)) +
         POINT3D_Z(x) *
             (POINT3D_X(x) * POINT3D_Y(y) - POINT3D_X(y) * POINT3D_Y(x));
}

/**
 * @brief Add two values for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, add)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) + POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) + POINT3D_Z(y);

  return res;
}

/**
 * @brief Subtract one value from another for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, sub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) - POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) - POINT3D_Z(y);

  return res;
}

/**
 * x * y = [x1, y1, z1] * [x2, y2, z2] =
 * [ [i, j, k], [x1, y1, z1], [x2, y2, z2] ] =
 * i(y1*z2-y2*z1) - j(x1*z2-x2*z1) + k(x1*y2-x2*y1)
 */
TYPE FUNCTION(NAME, mul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) =
      (POINT3D_Y(x) * POINT3D_Z(y)) - (POINT3D_Y(y) * POINT3D_Z(x));
  POINT3D_Y(res) =
      -(POINT3D_X(x) * POINT3D_Z(y)) + (POINT3D_X(y) * POINT3D_Z(x));
  POINT3D_Z(res) =
      (POINT3D_X(x) * POINT3D_Y(y)) - (POINT3D_X(y) * POINT3D_Y(x));

  return res;
}

/**
 * @brief Compute the cross-product magnitude for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, fmul)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, mag)(FUNCTION(NAME, mul)(x, y));
}

/**
 * @brief Compute the dot product for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, dot)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(NAME, fdot)(x, y);
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Compute a scaled vector addition for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, saxpy)(const TYPE x, const TYPE y, const DATA_TYPE a) {
  TYPE res;
  POINT3D_X(res) = a * POINT3D_X(x) + POINT3D_X(y);
  POINT3D_Y(res) = a * POINT3D_Y(x) + POINT3D_Y(y);
  POINT3D_Z(res) = a * POINT3D_Z(x) + POINT3D_Z(y);

  return res;
}

/**
 * @brief Compute the dot product as a scalar for cgraph_point3d_t
 */
__INLINE__ DATA_TYPE FUNCTION(NAME, fdot)(const TYPE x, const TYPE y) {
  return (POINT3D_X(x) * POINT3D_X(y)) + (POINT3D_Y(x) * POINT3D_Y(y)) +
         (POINT3D_Z(x) * POINT3D_Z(y));
}

/**
 * @brief Compute the vector triple product for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mixed)(const TYPE x, const TYPE y, const TYPE z) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(NAME, fmixed)(x, y, z);
  POINT3D_Y(res) = DATA_ZERO;
  POINT3D_Z(res) = DATA_ZERO;

  return res;
}

/**
 * mixed(x, y, z) = x <x> y * z = |[[x1, y1, z1], [x2, y2, z2], [x3, y3, z3]]|
 */
DATA_TYPE FUNCTION(NAME, fmixed)(const TYPE x, const TYPE y, const TYPE z) {
  return FUNCTION(NAME, fdot)(FUNCTION(NAME, mul)(x, y), z);
}

/**
 * @brief Compute the triple vector product for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, triple)(const TYPE x, const TYPE y, const TYPE z) {
  return FUNCTION(NAME, mul)(FUNCTION(NAME, mul)(x, y), z);
}

/** res = x / y = x (x) y / (y (x) y)  */
TYPE FUNCTION(NAME, div)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, divf)(FUNCTION(NAME, mul)(x, y),
                              FUNCTION(NAME, mag2)(y));
}

/**
 * @brief Add the x components of two points, keeping the other components of the
 *        first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xdadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract the x components of the second point from the first, keeping
 *        the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xdsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the x components of two points, keeping the other components of
 *        the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xdmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the x components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) / POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the x components of the first point modulo those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xdmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the x components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xdpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add the y components of two points, keeping the other components of the
 *        first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ydadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) + POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract the y components of the second point from the first, keeping
 *        the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ydsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) - POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the y components of two points, keeping the other components of
 *        the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ydmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the y components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) / POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the y components of the first point modulo those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ydmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the y components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ydpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add the z components of two points, keeping the other components of the
 *        first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zdadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) + POINT3D_Z(y);

  return res;
}

/**
 * @brief Subtract the z components of the second point from the first, keeping
 *        the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zdsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) - POINT3D_Z(y);

  return res;
}

/**
 * @brief Multiply the z components of two points, keeping the other components of
 *        the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zdmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(y);

  return res;
}

/**
 * @brief Divide the z components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) / POINT3D_Z(y);

  return res;
}

/**
 * @brief Reduce the z components of the first point modulo those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zdmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Raise the z components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zdpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Add the x and y components of two points, keeping the other components
 *        of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xydadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) + POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract the x and y components of the second point from the first,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xydsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) - POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the x and y components of two points, keeping the other
 *        components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xydmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the x and y components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xyddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) / POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) / POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the x and y components of the first point modulo those of the
 *        second, keeping the other components of the first point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xydmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the x and y components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xydpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add the x and z components of two points, keeping the other components
 *        of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzdadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) + POINT3D_Z(y);

  return res;
}

/**
 * @brief Subtract the x and z components of the second point from the first,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzdsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) - POINT3D_Z(y);

  return res;
}

/**
 * @brief Multiply the x and z components of two points, keeping the other
 *        components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzdmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(y);

  return res;
}

/**
 * @brief Divide the x and z components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) / POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) / POINT3D_Z(y);

  return res;
}

/**
 * @brief Reduce the x and z components of the first point modulo those of the
 *        second, keeping the other components of the first point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzdmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Raise the x and z components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xzdpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Add the y and z components of two points, keeping the other components
 *        of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzdadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) + POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) + POINT3D_Z(y);

  return res;
}

/**
 * @brief Subtract the y and z components of the second point from the first,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzdsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) - POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) - POINT3D_Z(y);

  return res;
}

/**
 * @brief Multiply the y and z components of two points, keeping the other
 *        components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzdmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(y);

  return res;
}

/**
 * @brief Divide the y and z components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) / POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) / POINT3D_Z(y);

  return res;
}

/**
 * @brief Reduce the y and z components of the first point modulo those of the
 *        second, keeping the other components of the first point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzdmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Raise the y and z components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yzdpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Multiply values component-wise for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, dmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(y);

  return res;
}

/**
 * @brief Divide values component-wise for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, ddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) / POINT3D_X(y);
  POINT3D_Y(res) = POINT3D_Y(x) / POINT3D_Y(y);
  POINT3D_Z(res) = POINT3D_Z(x) / POINT3D_Z(y);

  return res;
}

/**
 * @brief Add a scalar to every component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + y;
  POINT3D_Y(res) = POINT3D_Y(x) + y;
  POINT3D_Z(res) = POINT3D_Z(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from every component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - y;
  POINT3D_Y(res) = POINT3D_Y(x) - y;
  POINT3D_Z(res) = POINT3D_Z(x) - y;

  return res;
}

/**
 * @brief Multiply every component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y;
  POINT3D_Y(res) = POINT3D_Y(x) * y;
  POINT3D_Z(res) = POINT3D_Z(x) * y;

  return res;
}

/**
 * @brief Divide every component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divf)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE y_inv = 1.0 / y;
  TYPE res;
  POINT3D_X(res) = y_inv * POINT3D_X(x);
  POINT3D_Y(res) = y_inv * POINT3D_Y(x);
  POINT3D_Z(res) = y_inv * POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce every coordinate of a point modulo a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), y);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), y);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Raise every component of a point to a scalar power for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), y);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), y);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Add a scalar to the x component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract a scalar from the x component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the x component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the x component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) / y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the x component of a point modulo a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the x component of a point to a scalar power for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add a scalar to the y component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) + y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract a scalar from the y component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, suby)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) - y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the y component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, muly)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the y component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) / y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the y component of a point modulo a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mody)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the y component of a point to a scalar power for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add a scalar to the z component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from the z component of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) - y;

  return res;
}

/**
 * @brief Multiply the z component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * y;

  return res;
}

/**
 * @brief Divide the z component of a point by a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) / y;

  return res;
}

/**
 * @brief Reduce the z component of a point modulo a scalar for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Raise the z component of a point to a scalar power for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Add a scalar to the x and y components of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addxy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + y;
  POINT3D_Y(res) = POINT3D_Y(x) + y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Subtract a scalar from the x and y components of a point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subxy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - y;
  POINT3D_Y(res) = POINT3D_Y(x) - y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Multiply the x and y components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulxy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y;
  POINT3D_Y(res) = POINT3D_Y(x) * y;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Divide the x and y components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divxy)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE y_inv = 1.0 / y;
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y_inv;
  POINT3D_Y(res) = POINT3D_Y(x) * y_inv;
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Reduce the x and y components of a point modulo a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modxy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), y);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Raise the x and y components of a point to a scalar power for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powxy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), y);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), y);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Add a scalar to the x and z components of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addxz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) + y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from the x and z components of a point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subxz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) - y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) - y;

  return res;
}

/**
 * @brief Multiply the x and z components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulxz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * y;

  return res;
}

/**
 * @brief Divide the x and z components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divxz)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE y_inv = 1.0 / y;
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * y_inv;
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x) * y_inv;

  return res;
}

/**
 * @brief Reduce the x and z components of a point modulo a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modxz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Raise the x and z components of a point to a scalar power for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powxz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), y);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Add a scalar to the y and z components of a point for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, addyz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) + y;
  POINT3D_Z(res) = POINT3D_Z(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from the y and z components of a point for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, subyz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) - y;
  POINT3D_Z(res) = POINT3D_Z(x) - y;

  return res;
}

/**
 * @brief Multiply the y and z components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, mulyz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * y;
  POINT3D_Z(res) = POINT3D_Z(x) * y;

  return res;
}

/**
 * @brief Divide the y and z components of a point by a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, divyz)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE y_inv = 1.0 / y;
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = POINT3D_Y(x) * y_inv;
  POINT3D_Z(res) = POINT3D_Z(x) * y_inv;

  return res;
}

/**
 * @brief Reduce the y and z components of a point modulo a scalar for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, modyz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), y);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Raise the y and z components of a point to a scalar power for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, powyz)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), y);
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), y);

  return res;
}

/**
 * @brief Rotate a point around the x axis by the negative angle for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, rotr)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, xrotr)(x, angle);
}

/**
 * @brief Rotate a point around the x axis by the given angle for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, rotl)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, xrotl)(x, angle);
}

/* res = [[1, 0, 0], [0, cosy, -siny], [0, siny, cosy]] x */
TYPE FUNCTION(NAME, xrotl)(const TYPE x, const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), sin_angle = sin(angle);
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x);
  POINT3D_Y(res) = cos_angle * POINT3D_Y(x) - sin_angle * POINT3D_Z(x);
  POINT3D_Z(res) = sin_angle * POINT3D_Y(x) + cos_angle * POINT3D_Z(x);

  return res;
}

/**
 * @brief Rotate a point around the x axis by a negative angle for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, xrotr)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, xrotl)(x, -angle);
}

/* res = [[cosy, 0, siny], [0, 1, 0], [-siny, 0, cosy]] x */
TYPE FUNCTION(NAME, yrotl)(const TYPE x, const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), sin_angle = sin(angle);
  TYPE res;
  POINT3D_X(res) = cos_angle * POINT3D_X(x) + sin_angle * POINT3D_Z(x);
  POINT3D_Y(res) = POINT3D_Y(x);
  POINT3D_Z(res) = -sin_angle * POINT3D_X(x) + cos_angle * POINT3D_Z(x);

  return res;
}

/**
 * @brief Rotate a point around the y axis by a negative angle for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, yrotr)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, yrotl)(x, -angle);
}

/* res = [[cosy, -siny, 0], [siny, cosy, 0], [0, 0, 1]] x */
TYPE FUNCTION(NAME, zrotl)(const TYPE x, const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), sin_angle = sin(angle);
  TYPE res;
  POINT3D_X(res) = cos_angle * POINT3D_X(x) - sin_angle * POINT3D_Y(x);
  POINT3D_Y(res) = sin_angle * POINT3D_X(x) + cos_angle * POINT3D_Y(x);
  POINT3D_Z(res) = POINT3D_Z(x);

  return res;
}

/**
 * @brief Rotate a point around the z axis by a negative angle for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, zrotr)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, zrotl)(x, -angle);
}

/**
 * @brief Rotate a point around an arbitrary axis for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, arol)(const TYPE x, const TYPE r, const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), cos_angle1 = 1 - cos_angle,
                  sin_angle = sin(angle);
  const DATA_TYPE r_x = POINT3D_X(r) * sin_angle,
                  r_y = POINT3D_Y(r) * sin_angle,
                  r_z = POINT3D_Z(r) * sin_angle,
                  r_xy = POINT3D_X(r) * POINT3D_Y(r) * cos_angle1,
                  r_xz = POINT3D_X(r) * POINT3D_Z(r) * cos_angle1,
                  r_yz = POINT3D_Y(r) * POINT3D_Z(r) * cos_angle1;
  TYPE res;
  POINT3D_X(res) =
      POINT3D_X(x) * (cos_angle + POINT3D_X(r) * POINT3D_X(r) * cos_angle1) +
      POINT3D_Y(x) * (r_xy - r_z) + POINT3D_Z(x) * (r_xz + r_y);
  POINT3D_Y(res) =
      POINT3D_X(x) * (r_xy + r_z) +
      POINT3D_Y(x) * (cos_angle + POINT3D_Y(r) * POINT3D_Y(r) * cos_angle1) +
      POINT3D_Z(x) * (r_yz - r_x);
  POINT3D_Z(res) =
      POINT3D_X(x) * (r_xz - r_y) + POINT3D_Y(x) * (r_yz + r_x) +
      POINT3D_Z(x) * (cos_angle + POINT3D_Z(r) * POINT3D_Z(r) * cos_angle1);

  return res;
}

/**
 * @brief Rotate a point around an arbitrary axis in the reverse direction for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, aror)(const TYPE x, const TYPE r, const DATA_TYPE angle) {
  return FUNCTION(NAME, arol)(x, r, -angle);
}

/** res = sin(angle) * [[0, -rz, ry], [rz, 0, -rx], [-ry, rx, 0]] * x */
TYPE FUNCTION(NAME, arol_inv)(const TYPE x, const TYPE r,
                              const DATA_TYPE angle) {
  const DATA_TYPE sin_angle = sin(angle), rs_x = POINT3D_X(r) * sin_angle,
                  rs_y = POINT3D_Y(r) * sin_angle,
                  rs_z = POINT3D_Z(r) * sin_angle;
  TYPE res;
  POINT3D_X(res) = -rs_z * POINT3D_Y(x) + rs_y * POINT3D_Z(x);
  POINT3D_Y(res) = rs_z * POINT3D_X(x) - rs_x * POINT3D_Z(x);
  POINT3D_Z(res) = -rs_y * POINT3D_X(x) + rs_x * POINT3D_Y(x);

  return res;
}

/**
 * @brief Apply the inverse reverse rotation around an arbitrary axis for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, aror_inv)(const TYPE x, const TYPE r,
                              const DATA_TYPE angle) {
  return FUNCTION(NAME, arol_inv)(x, r, -angle);
}

/**
 * @brief Scale a vector by a factor for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, scale)(const TYPE x, const TYPE rate) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * POINT3D_X(rate);
  POINT3D_Y(res) = POINT3D_Y(x) * POINT3D_Y(rate);
  POINT3D_Z(res) = POINT3D_Z(x) * POINT3D_Z(rate);

  return res;
}

/**
 * LookAt = [[Rx, Ry, Rz, 0], [Ux, Uy, Uz, 0], [Dx, Dy, Dz, 0], [0, 0, 0, 1]] *
 * [[1, 0, 0, -Px], [0, 1, 0, -Py], [0, 0, 1, -Pz], [0, 0, 0, 1]] =
 * [[Rx, Ry, Rz, -Rx*Px-Ry*Py-Rz*Pz], [Ux, Uy, Uz, -Ux*Px-Uy*Py-Uz*Pz], [Dx, Dy,
 * Dz, -Dx*Px-Dy*Py-Dz*Pz], [0, 0, 0, 1]]
 */
#define LOOKAT_XxP(x, p)                                                       \
  (POINT3D_X((x)) * POINT3D_X((p)) + POINT3D_Y((x)) * POINT3D_Y((p)) +         \
   POINT3D_Z((x)) * POINT3D_Z((p)))
/**
 * @brief Transform a point into camera coordinates using a look-at basis for
 *        cgraph_point3d_t
 */
TYPE FUNCTION(NAME, lookat)(const TYPE x, const TYPE r, const TYPE u,
                            const TYPE d, const TYPE p) {
  TYPE res;
  POINT3D_X(res) = POINT3D_X(r) * POINT3D_X(x) + POINT3D_Y(r) * POINT3D_Y(x) +
                   POINT3D_Z(r) * POINT3D_Z(x) - LOOKAT_XxP(r, p);
  POINT3D_Y(res) = POINT3D_X(u) * POINT3D_X(x) + POINT3D_Y(u) * POINT3D_Y(x) +
                   POINT3D_Z(u) * POINT3D_Z(x) - LOOKAT_XxP(u, p);
  POINT3D_Z(res) = POINT3D_X(d) * POINT3D_X(x) + POINT3D_Y(d) * POINT3D_Y(x) +
                   POINT3D_Z(d) * POINT3D_Z(x) - LOOKAT_XxP(d, p);

  return res;
}
#undef LOOKAT_XxP

/**
 * @brief Perspective Frustum and Normalized Device Coordinates(NDC)
 * For x belongs to (r, l), y belongs to (t, b) and z belongs to (f, n):
 * GL_PROKECTION = [[2n/(r-l), 0, (r+l)/(r-l), 0], [0, 2n/(t-b), (t+b)/(t-b),
 * 0], [0, 0, -(f+n)/(f-n), -2fn/(f-n)], [0, 0, -1, 0]]
 * where
 * r = POINT3D_X(max), l = POINT3D_X(min),
 * t = POINT3D_Y(max), b = POINT3D_Y(min),
 * f = POINT3D_Z(max), n = POINT3D_Z(min)
 */
TYPE FUNCTION(NAME, glfrustum)(const TYPE x, const TYPE min, const TYPE max) {
  const DATA_TYPE sx = POINT3D_X(max) + POINT3D_X(min),
                  sy = POINT3D_Y(max) + POINT3D_Y(min),
                  sz = POINT3D_Z(max) + POINT3D_Z(min),
                  dx_1 = 1.0 / (POINT3D_X(max) - POINT3D_X(min)),
                  dy_1 = 1.0 / (POINT3D_Y(max) - POINT3D_Y(min)),
                  dz_1 = 1.0 / (POINT3D_Z(max) - POINT3D_Z(min)),
                  z_2min = 2.0 * POINT3D_Z(min);
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * (z_2min * dx_1) + POINT3D_Z(x) * (sx * dx_1);
  POINT3D_Y(res) = POINT3D_Y(x) * (z_2min * dy_1) + POINT3D_Z(x) * (sy * dy_1);
  POINT3D_Z(res) =
      POINT3D_Z(x) * (-sz * dz_1) - (POINT3D_Z(max) * z_2min * dz_1);

  return res;
}

/**
 * @brief Orthographic Volume and Normalized Device Coordinates(NDC)
 * For x belongs to (r, l), y belongs to (t, b) and z belongs to (f, n):
 * GL_PROKECTION = [[2/(r-l), 0, 0, -(r+l)/(r-l)], [0, 2/(t-b), 0,
 * -(t+b)/(t-b)], [0, 0, -2/(f-n), -(f+n)/(f-n)], [0, 0, 0, 1]]
 * where
 * r = POINT3D_X(max), l = POINT3D_X(min),
 * t = POINT3D_Y(max), b = POINT3D_Y(min),
 * f = POINT3D_Z(max), n = POINT3D_Z(min)
 */
TYPE FUNCTION(NAME, glvolume)(const TYPE x, const TYPE min, const TYPE max) {
  const DATA_TYPE sx = POINT3D_X(max) + POINT3D_X(min),
                  sy = POINT3D_Y(max) + POINT3D_Y(min),
                  sz = POINT3D_Z(max) + POINT3D_Z(min),
                  dx_1 = 1.0 / (POINT3D_X(max) - POINT3D_X(min)),
                  dy_1 = 1.0 / (POINT3D_Y(max) - POINT3D_Y(min)),
                  dz_1 = 1.0 / (POINT3D_Z(max) - POINT3D_Z(min));
  TYPE res;
  POINT3D_X(res) = POINT3D_X(x) * (2.0 * dx_1) - (sx * dx_1);
  POINT3D_Y(res) = POINT3D_Y(x) * (2.0 * dy_1) - (sy * dy_1);
  POINT3D_Z(res) = -POINT3D_Z(x) * (2.0 * dz_1) - (sz * dz_1);

  return res;
}

/**
 * @brief Line Equation
 * Given P1(x1, y1, z1), P2(x2, y2, z2) and P3(x3, y3, z3), the line between P1
 * and P2 can be defined as
 * (x - x1) / (x2 - x1) = (y - y1) / (y2 - y1) = (z - z1) / (z2 - z1) = t
 * x = x1 + mt = x1 + (x2 - x1)t
 * y = y1 + nt = y1 + (y2 - y1)t
 * z = z1 - pt = z1 + (z2 - z1)t
 */
TYPE FUNCTION(NAME, line)(const TYPE x, const TYPE y, TYPE *p) {
  TYPE res = FUNCTION(NAME, sub)(y, x);
  if (NULL == p) {
    return res;
  }
  *p = x;

  return res;
}

/** supplementary scalar APIs declared by cgraph_template_data.ht */
cgraph_size_t FUNCTION(NAME, cmplen)(const TYPE cthis, const cgraph_size_t len) {
  (void)cthis;

  return (0 < len) ? 1 : 0;
}

/**
 * @brief Format the value into a character buffer for cgraph_point3d_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE cthis) {
  return cgraph_file_snprintf(cbuf, size, OUT_FMT, POINT3D_X(cthis),
                              POINT3D_Y(cthis), POINT3D_Z(cthis));
}

/**
 * @brief Encode the value as a string for cgraph_point3d_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE cthis) {
  static cgraph_char_t cbuf[192];
  FUNCTION(NAME, snprint)(cbuf, sizeof(cbuf), cthis);

  return cbuf;
}

/**
 * @brief Decode a value from a string for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                            cgraph_bool_t *error) {
  TYPE res = FUNCTION(NAME, zero)();
  cgraph_bool_t _error = CGRAPH_TRUE;
  cgraph_char_t *cbuf;
  if ((NULL == cstr) || (0 >= len)) {
    goto done;
  }
  cbuf = (cgraph_char_t *)cgraph_calloc(len + 1);
  if (NULL == cbuf) {
    goto done;
  }
  cgraph_memcpy(cbuf, cstr, len);
  cbuf[len] = '\0';
  if (3 == sscanf(cbuf, IN_FMT, &POINT3D_X(res), &POINT3D_Y(res),
                  &POINT3D_Z(res))) {
    _error = CGRAPH_FALSE;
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
 * @brief Normalize the representation of the value for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, fmt)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, fmt)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, fmt)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, fmt)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Truncate to the integer part for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, int)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, int)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, int)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, int)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Round up to the nearest integer for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, ceil)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, ceil)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, ceil)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, ceil)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Round down to the nearest integer for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, floor)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, floor)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, floor)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, floor)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the sine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sin)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, sin)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, sin)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, sin)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the cosine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, cos)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, cos)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, cos)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, cos)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the tangent for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, tan)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, tan)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, tan)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, tan)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the arcsine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, asin)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, asin)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, asin)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, asin)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the arccosine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, acos)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, acos)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, acos)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, acos)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the arctangent for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, atan)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, atan)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, atan)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, atan)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the hyperbolic sine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sinh)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, sinh)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, sinh)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, sinh)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the hyperbolic cosine for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, cosh)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, cosh)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, cosh)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, cosh)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the hyperbolic tangent for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, tanh)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, tanh)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, tanh)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, tanh)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the natural logarithm for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, log)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, log)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, log)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the base-2 logarithm for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log2)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, log2)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, log2)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, log2)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the base-10 logarithm for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log10)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, log10)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, log10)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, log10)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the exponential for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, exp)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, exp)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, exp)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, exp)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the inverse square root for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sqrt_inv)(const TYPE x) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, sqrt_inv)(POINT3D_X(x));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, sqrt_inv)(POINT3D_Y(x));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, sqrt_inv)(POINT3D_Z(x));

  return res;
}

/**
 * @brief Compute the remainder of a division for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, mod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, mod)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, mod)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Raise a value to the given power for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, pow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, pow)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, pow)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Raise values component-wise to a power for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, dpow)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, pow)(x, y);
}

/**
 * @brief Divide two values using integer division for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, idiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, idiv)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, idiv)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, idiv)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Compute the harmonic mean of two values for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, hmean)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT3D_X(res) = FUNCTION(DATA_NAME, hmean)(POINT3D_X(x), POINT3D_X(y));
  POINT3D_Y(res) = FUNCTION(DATA_NAME, hmean)(POINT3D_Y(x), POINT3D_Y(y));
  POINT3D_Z(res) = FUNCTION(DATA_NAME, hmean)(POINT3D_Z(x), POINT3D_Z(y));

  return res;
}

/**
 * @brief Initialize a value from a float32 value for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, initf32)(const cgraph_float32_t data) {
  TYPE res = FUNCTION(NAME, zero)();
  POINT3D_X(res) = (DATA_TYPE)data;

  return res;
}

/**
 * @brief Initialize a value from a float64 value for cgraph_point3d_t
 */
__INLINE__ TYPE FUNCTION(NAME, initf64)(const cgraph_float64_t data) {
  TYPE res = FUNCTION(NAME, zero)();
  POINT3D_X(res) = (DATA_TYPE)data;

  return res;
}

/**
 * @brief Convert the value to float32 for cgraph_point3d_t
 */
__INLINE__ cgraph_float32_t FUNCTION(NAME, tof32)(const TYPE x) {
  return (cgraph_float32_t)POINT3D_X(x);
}

/**
 * @brief Convert the value to float64 for cgraph_point3d_t
 */
__INLINE__ cgraph_float64_t FUNCTION(NAME, tof64)(const TYPE x) {
  return (cgraph_float64_t)POINT3D_X(x);
}

/**
 * @brief Check whether the first value is greater than the second for
 *        cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, gt)(const TYPE x, const TYPE y) {
  return GT(x, y);
}

/**
 * @brief Check whether the value is one for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isone)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, one)());
}

/**
 * @brief Check whether the value is positive for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISPOS(x));
}

/**
 * @brief Check whether the value is negative for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNEG(x));
}

/**
 * @brief Check whether the value is the maximum value for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismax)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, max)());
}

/**
 * @brief Check whether the value is the minimum value for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismin)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, min)());
}

/**
 * @brief Check whether the value is NaN for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNAN(x));
}

/**
 * @brief Check whether the value is infinite for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISINF(x));
}

/**
 * @brief Check whether the value is positive infinity for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISPINF(x));
}

/**
 * @brief Check whether the value is negative infinity for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNINF(x));
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE x) {
  return FUNCTION(NAME, isnan)(x);
}

/**
 * @brief Check whether the value is infinite for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE x) {
  return FUNCTION(NAME, isinf)(x);
}

/**
 * @brief Check whether the value is even for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, iseven)(POINT3D_X(x)) &&
                     FUNCTION(DATA_NAME, iseven)(POINT3D_Y(x)) &&
                     FUNCTION(DATA_NAME, iseven)(POINT3D_Z(x)));
}

/**
 * @brief Check whether the value is odd for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, isodd)(POINT3D_X(x)) &&
                     FUNCTION(DATA_NAME, isodd)(POINT3D_Y(x)) &&
                     FUNCTION(DATA_NAME, isodd)(POINT3D_Z(x)));
}

/**
 * @brief Check whether the value is a power of two for cgraph_point3d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, ispow2)(POINT3D_X(x)) &&
                     FUNCTION(DATA_NAME, ispow2)(POINT3D_Y(x)) &&
                     FUNCTION(DATA_NAME, ispow2)(POINT3D_Z(x)));
}

/**
 * @brief Check whether three points form a triangle for cgraph_point3d_t
 */
cgraph_bool_t FUNCTION(NAME, istriangle)(const TYPE a, const TYPE b,
                                         const TYPE c) {
  return CGRAPH_TEST(
      DATA_GT(FUNCTION(NAME, triangle_size)(a, b, c), 0.0));
}

/**
 * @brief Check whether three points are collinear for cgraph_point3d_t
 */
cgraph_bool_t FUNCTION(NAME, isconcurrent)(const TYPE a, const TYPE b,
                                           const TYPE c) {
  return CGRAPH_TEST(
      DATA_EQ(FUNCTION(NAME, triangle_size)(a, b, c), 0.0));
}

/**
 * @brief Check whether three points are coplanar for cgraph_point3d_t
 */
cgraph_bool_t FUNCTION(NAME, iscoplanar)(const TYPE a, const TYPE b,
                                         const TYPE c) {
  return CGRAPH_TEST(DATA_EQ(FUNCTION(NAME, det)(a, b, c), 0.0));
}

/**
 * @brief Compute the centroid of a triangle for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, triangle_gcenter)(const TYPE a, const TYPE b,
                                      const TYPE c) {
  TYPE sum = FUNCTION(NAME, add)(FUNCTION(NAME, add)(a, b), c);

  return FUNCTION(NAME, divf)(sum, 3.0);
}

/**
 * @brief Compute the area of a triangle for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, triangle_size)(const TYPE a, const TYPE b,
                                        const TYPE c) {
  TYPE ab = FUNCTION(NAME, sub)(b, a), ac = FUNCTION(NAME, sub)(c, a);

  return 0.5 * FUNCTION(NAME, fmul)(ab, ac);
}

/**
 * @brief Compute the center of a circle through three points for cgraph_point3d_t
 */
TYPE FUNCTION(NAME, circle_center)(const TYPE x, const TYPE y, const TYPE z) {
  DATA_TYPE ax = POINT3D_X(y) - POINT3D_X(x),
            ay = POINT3D_Y(y) - POINT3D_Y(x),
            az = POINT3D_Z(y) - POINT3D_Z(x),
            bx = POINT3D_X(z) - POINT3D_X(x),
            by = POINT3D_Y(z) - POINT3D_Y(x),
            bz = POINT3D_Z(z) - POINT3D_Z(x);
  DATA_TYPE A = ax * ax + ay * ay + az * az,
            B = bx * bx + by * by + bz * bz,
            C = ax * bx + ay * by + az * bz;
  DATA_TYPE delta = A * B - C * C;
  TYPE res = x;
  if (DATA_EQ(delta, 0.0)) {
    return res;
  }
  {
    DATA_TYPE alpha = B * (A - C) / (2.0 * delta),
              beta = A * (B - C) / (2.0 * delta);
    POINT3D_X(res) += alpha * ax + beta * bx;
    POINT3D_Y(res) += alpha * ay + beta * by;
    POINT3D_Z(res) += alpha * az + beta * bz;
  }

  return res;
}

/**
 * @brief Compute the radius of a circle through three points for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, circle_radius)(const TYPE x, const TYPE y,
                                        const TYPE z) {
  TYPE center = FUNCTION(NAME, circle_center)(x, y, z);

  return FUNCTION(NAME, dist)(center, x);
}

/**
 * @brief Compute the area of a circle from its radius for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, circle_size)(const DATA_TYPE radian) {
  return FUNCTION(DATA_NAME, pi)() * radian * radian;
}

/**
 * @brief Compute the circumference of a circle for cgraph_point3d_t
 */
DATA_TYPE FUNCTION(NAME, circle_circumference)(const DATA_TYPE radian) {
  return 2.0 * FUNCTION(DATA_NAME, pi)() * radian;
}
