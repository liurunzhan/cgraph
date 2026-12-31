#include "cgraph_base.h"
#include "cgraph_float64.h"

/** object cgraph_point2d_t header */
#include "cgraph_point2d.h"

/** template module */
#include "template_point.ct"

/**
 * @brief Print the value to a file stream for cgraph_point2d_t
 */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE cthis) {
  return cgraph_file_fprintf(fp, OUT_FMT, POINT2D_X(cthis), POINT2D_Y(cthis));
}

/**
 * @brief Compute a hash of the value for cgraph_point2d_t
 */
cgraph_size_t FUNCTION(NAME, hash)(const TYPE cthis) {
  cgraph_size_t hash = USIZE_C(58979323);
  hash *= POINT2D_X(cthis);
  hash += hash * POINT2D_Y(cthis);

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_point2d_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE cthis) {
  return CGRAPH_NTEST(DATA_ISNAN(cthis));
}

/**
 * @brief Return the sign bit information for cgraph_point2d_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE x) {
  return DATA_GT(0.0, POINT2D_X(x)) + DATA_GT(0.0, POINT2D_Y(x)) + 1;
}

/**
 * @brief Check whether the value is zero for cgraph_point2d_t
 */
cgraph_bool_t FUNCTION(NAME, iszero)(const TYPE cthis) {
  return CGRAPH_TEST(DATA_EQ(0.0, POINT2D_X(cthis)) &&
                     DATA_EQ(0.0, POINT2D_Y(cthis)));
}

/**
 * @brief Compute the squared magnitude for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, mag2)(const TYPE x) { return POINT2D_MAG2(x); }

/**
 * @brief Compute the inverse squared magnitude for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, mag2_inv)(const TYPE x) {
  return DATA_ONE / POINT2D_MAG2(x);
}

/**
 * @brief Compute the magnitude for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, mag)(const TYPE x) {
#if __STDC_VERSION__ >= 199901L
  return hypot(POINT2D_X(x), POINT2D_Y(x));
#else
  return sqrt(POINT2D_MAG2(x));
#endif
}

/**
 * @brief Compute the inverse magnitude for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, mag_inv)(const TYPE x) {
  return DATA_ONE / FUNCTION(NAME, mag)(x);
}

/**
 * @brief Compute the angle for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, angle)(const TYPE x) {
  return FUNCTION(NAME, xangle)(x);
}

/**
 * @brief Compute the angle around the x axis for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, xangle)(const TYPE x) {
  return atan2(POINT2D_Y(x), POINT2D_X(x));
}

/**
 * @brief Compute the angle around the y axis for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, yangle)(const TYPE x) {
  return atan2(POINT2D_X(x), POINT2D_Y(x));
}

/**
 * @brief Return the minimum component for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, dmin)(const TYPE x) {
  return DATA_LT(POINT2D_X(x), POINT2D_Y(x)) ? POINT2D_X(x) : POINT2D_Y(x);
}

/**
 * @brief Return the maximum component for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, dmax)(const TYPE x) {
  return DATA_GT(POINT2D_X(x), POINT2D_Y(x)) ? POINT2D_X(x) : POINT2D_Y(x);
}

/**
 * @brief Return the sum of components for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, dsum)(const TYPE x) {
  return POINT2D_X(x) + POINT2D_Y(x);
}

/**
 * @brief Initialize from the x component for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, initpx)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Initialize from the y component for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, initpy)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = DATA_ZERO;
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Return the zero value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, zero)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_ZERO;
  POINT2D_Y(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return the one value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, one)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_ONE;
  POINT2D_Y(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Return a value filled with ones for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ones)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_ONE;
  POINT2D_Y(res) = DATA_ONE;

  return res;
}

/**
 * @brief Generate a random value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, rand)(void) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, rand)();
  POINT2D_Y(res) = FUNCTION(DATA_NAME, rand)();

  return res;
}

/**
 * @brief Return the minimum representable value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, min)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_MIN;
  POINT2D_Y(res) = DATA_MIN;

  return res;
}

/**
 * @brief Return the maximum representable value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, max)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_MAX;
  POINT2D_Y(res) = DATA_MAX;

  return res;
}

/**
 * @brief Return a NaN value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, nan)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_NAN;
  POINT2D_Y(res) = DATA_NAN;

  return res;
}

/**
 * @brief Return an infinite value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, inf)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_INF;
  POINT2D_Y(res) = DATA_INF;

  return res;
}

/**
 * @brief Return positive infinity for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, pinf)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_PINF;
  POINT2D_Y(res) = DATA_PINF;

  return res;
}

/**
 * @brief Return negative infinity for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ninf)(void) {
  TYPE res;
  POINT2D_X(res) = DATA_NINF;
  POINT2D_Y(res) = DATA_NINF;

  return res;
}

/**
 * @brief Reverse the value or its component order for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, rev)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = POINT2D_Y(x);
  POINT2D_Y(res) = POINT2D_X(x);

  return res;
}

/**
 * @brief Transpose or swap components of the value for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, trans)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = POINT2D_Y(x);
  POINT2D_Y(res) = POINT2D_X(x);

  return res;
}

/**
 * @brief Return the additive inverse or opposite value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, opp)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = -POINT2D_X(x);
  POINT2D_Y(res) = -POINT2D_Y(x);

  return res;
}

/**
 * @brief Compute the absolute value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, abs)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, abs)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, abs)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Return the multiplicative inverse for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, inv)(const TYPE x) {
  const DATA_TYPE mag2_inv = FUNCTION(NAME, mag2_inv)(x);
  TYPE res;
  POINT2D_X(res) = mag2_inv * POINT2D_X(x);
  POINT2D_Y(res) = mag2_inv * POINT2D_Y(x);

  return res;
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, std)(const TYPE x) {
  const DATA_TYPE mag_inv = FUNCTION(NAME, mag_inv)(x);
  TYPE res;
  POINT2D_X(res) = mag_inv * POINT2D_X(x);
  POINT2D_Y(res) = mag_inv * POINT2D_Y(x);

  return res;
}

/**
 * @brief Square a value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, pow2)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) * POINT2D_Y(x);

  return res;
}

/**
 * @brief Cube a value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, pow3)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * POINT2D_X(x) * POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) * POINT2D_Y(x) * POINT2D_Y(x);

  return res;
}

/**
 * @brief Compute the square root for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, sqrt)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, sqrt)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, sqrt)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the cube root for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, cube)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, cube)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, cube)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Shift the value left by the given count for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, shl)(const TYPE x, const cgraph_size_t len) {
  TYPE res = x;
  if (1 == len) {
    POINT2D_X(res) = DATA_ZERO;
    POINT2D_Y(res) = POINT2D_X(x);
  } else if (-1 == len) {
    POINT2D_X(res) = POINT2D_Y(x);
    POINT2D_Y(res) = DATA_ZERO;
  } else if (0 != len) {
    POINT2D_X(res) = DATA_ZERO;
    POINT2D_Y(res) = DATA_ZERO;
  }

  return res;
}

/**
 * @brief Rotate the value left by the given count for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, rol)(const TYPE x, const cgraph_size_t len) {
  TYPE res = x;
  if (!(len & USIZE_C(1))) {
    return res;
  }
  POINT2D_X(res) = POINT2D_Y(x);
  POINT2D_Y(res) = POINT2D_X(x);

  return res;
}

/**
 * @brief
 * d = 2d*argsin( sqrt( sin((lat2-lat1)/2)^2 +
 * cos(lat2)cos(lat1)sin((lon2-lon1)/2)^2 ) )
 */
DATA_TYPE FUNCTION(NAME, havedist)(const TYPE x, const TYPE y) {
  const DATA_TYPE dx = 0.5 * (POINT2D_X(y) - POINT2D_X(x)), sindx = sin(dx),
                  dy = 0.5 * (POINT2D_Y(y) - POINT2D_Y(x)), sindy = sin(dy);
  DATA_TYPE dist =
      (sindy * sindy) + (cos(POINT2D_Y(y)) * cos(POINT2D_Y(x)) * sindx * sindx);
  return 2 * 6378 * 1000 * asin(sqrt(dist));
}

/**
 * @brief distance in spherical coordinate
 * cos<x, y> = sin(x.x) * sin(y.x) + cos(x.x) * cos(y.x) * cos(y.y - x.y)
 */
DATA_TYPE FUNCTION(NAME, scdist)(const TYPE x, const TYPE y) {
  return acos(sin(POINT2D_X(x)) * sin(POINT2D_X(y)) +
              cos(POINT2D_X(x)) * cos(POINT2D_X(y)) *
                  cos(POINT2D_Y(y) - POINT2D_Y(x)));
}

/**
 * @brief det
 * det(x, y) = |[[x1, y1], [x2, y2]]| = x1*y2 - x2*y1
 */
DATA_TYPE FUNCTION(NAME, det)(const TYPE x, const TYPE y) {
  return POINT2D_X(x) * POINT2D_Y(y) - POINT2D_X(y) * POINT2D_Y(x);
}

/**
 * @brief Add two values for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, add)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) + POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x) + POINT2D_Y(y);

  return res;
}

/**
 * @brief Subtract one value from another for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, sub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) - POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x) - POINT2D_Y(y);

  return res;
}

/**
 * @brief Multiply two values for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, mul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(NAME, fmul)(x, y);
  POINT2D_Y(res) = DATA_ZERO;

  return res;
}

/* |x <x> y| = |[x1, y1] x [x2, y2]|= x1*y2 - x2*y1 */
DATA_TYPE FUNCTION(NAME, fmul)(const TYPE x, const TYPE y) {
  return (POINT2D_X(x) * POINT2D_Y(y)) - (POINT2D_X(y) * POINT2D_Y(x));
}

/**
 * @brief Compute the dot product for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, dot)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(NAME, fdot)(x, y);
  POINT2D_Y(res) = DATA_ZERO;

  return res;
}

/**
 * @brief Compute a scaled vector addition for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, saxpy)(const TYPE x, const TYPE y, const DATA_TYPE a) {
  TYPE res;
  POINT2D_X(res) = a * POINT2D_X(x) + POINT2D_X(y);
  POINT2D_Y(res) = a * POINT2D_Y(x) + POINT2D_Y(y);

  return res;
}

/* x * y = [x1, y1] * [x2, y2] = x1*y1 + x2*y2 */
__INLINE__ DATA_TYPE FUNCTION(NAME, fdot)(const TYPE x, const TYPE y) {
  return (POINT2D_X(x) * POINT2D_X(y)) + (POINT2D_Y(x) * POINT2D_Y(y));
}

/*
 * res = x / y = x <x> y / (y <x> y) =
 * [(x1*x2+y1*y2)/(x2*x2+y2*y2), (x2*y1-x1*y2)/(x2*x2+y2*y2)]
 */
TYPE FUNCTION(NAME, div)(const TYPE x, const TYPE y) {
  const DATA_TYPE mag2_inv = FUNCTION(NAME, mag2_inv)(x);
  TYPE res;
  POINT2D_X(res) =
      mag2_inv * (POINT2D_X(x) * POINT2D_X(y) + POINT2D_Y(x) * POINT2D_Y(y));
  POINT2D_Y(res) =
      mag2_inv * (POINT2D_X(y) * POINT2D_Y(x) - POINT2D_X(x) * POINT2D_Y(y));

  return res;
}

/**
 * @brief Add the x components of two points, keeping the other components of the
 *        first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xdadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) + POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Subtract the x components of the second point from the first, keeping
 *        the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xdsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) - POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Multiply the x components of two points, keeping the other components of
 *        the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xdmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Divide the x components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) / POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Reduce the x components of the first point modulo those of the second,
 *        keeping the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xdmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, mod)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Raise the x components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, xdpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, pow)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Add the y components of two points, keeping the other components of the
 *        first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ydadd)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) + POINT2D_Y(y);

  return res;
}

/**
 * @brief Subtract the y components of the second point from the first, keeping
 *        the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ydsub)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) - POINT2D_Y(y);

  return res;
}

/**
 * @brief Multiply the y components of two points, keeping the other components of
 *        the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ydmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) * POINT2D_Y(y);

  return res;
}

/**
 * @brief Divide the y components of the first point by those of the second,
 *        keeping the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, yddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) / POINT2D_Y(y);

  return res;
}

/**
 * @brief Reduce the y components of the first point modulo those of the second,
 *        keeping the other components of the first point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ydmod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Raise the y components of the first point to the corresponding
 *        components of the second, keeping the other components of the first
 *        point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ydpow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Multiply values component-wise for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, dmul)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x) * POINT2D_Y(y);

  return res;
}

/**
 * @brief Divide values component-wise for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, ddiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) / POINT2D_X(y);
  POINT2D_Y(res) = POINT2D_Y(x) / POINT2D_Y(y);

  return res;
}

/**
 * @brief Add a scalar to every component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, addf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) + y;
  POINT2D_Y(res) = POINT2D_Y(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from every component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, subf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) - y;
  POINT2D_Y(res) = POINT2D_Y(x) - y;

  return res;
}

/**
 * @brief Multiply every component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, mulf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * y;
  POINT2D_Y(res) = POINT2D_Y(x) * y;

  return res;
}

/**
 * @brief Divide every component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, divf)(const TYPE x, const DATA_TYPE y) {
  const DATA_TYPE y_inv = 1.0 / y;
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * y_inv;
  POINT2D_Y(res) = POINT2D_Y(x) * y_inv;

  return res;
}

/**
 * @brief Reduce both coordinates of a point modulo a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, modf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, mod)(POINT2D_X(x), y);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT2D_Y(x), y);

  return res;
}

/**
 * @brief Raise every component of a point to a scalar power for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, powf)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, pow)(POINT2D_X(x), y);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT2D_Y(x), y);

  return res;
}

/**
 * @brief Add a scalar to the x component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, addx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) + y;
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Subtract a scalar from the x component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, subx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) - y;
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Multiply the x component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, mulx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) * y;
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Divide the x component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, divx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x) / y;
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Reduce the x component of a point modulo a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, modx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, mod)(POINT2D_X(x), y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Raise the x component of a point to a scalar power for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, powx)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, pow)(POINT2D_X(x), y);
  POINT2D_Y(res) = POINT2D_Y(x);

  return res;
}

/**
 * @brief Add a scalar to the y component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, addy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) + y;

  return res;
}

/**
 * @brief Subtract a scalar from the y component of a point for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, suby)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) - y;

  return res;
}

/**
 * @brief Multiply the y component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, muly)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) * y;

  return res;
}

/**
 * @brief Divide the y component of a point by a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, divy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = POINT2D_Y(x) / y;

  return res;
}

/**
 * @brief Reduce the y component of a point modulo a scalar for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, mody)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT2D_Y(x), y);

  return res;
}

/**
 * @brief Raise the y component of a point to a scalar power for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, powy)(const TYPE x, const DATA_TYPE y) {
  TYPE res;
  POINT2D_X(res) = POINT2D_X(x);
  POINT2D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT2D_Y(x), y);

  return res;
}

/* res = [[cosy -siny], [siny cosy]] x */
TYPE FUNCTION(NAME, rotl)(const TYPE x, const DATA_TYPE angle) {
  const DATA_TYPE sin_angle = sin(angle), cos_angle = cos(angle);
  TYPE res;
  POINT2D_X(res) = cos_angle * POINT2D_X(x) - sin_angle * POINT2D_Y(x);
  POINT2D_Y(res) = sin_angle * POINT2D_X(x) + cos_angle * POINT2D_Y(x);

  return res;
}

/* res = [[cosy -siny], [siny cosy]] x */
TYPE FUNCTION(NAME, rotr)(const TYPE x, const DATA_TYPE angle) {
  return FUNCTION(NAME, rotl)(x, -angle);
}

/**
 * @brief Check whether three points form a triangle for cgraph_point2d_t
 */
cgraph_bool_t FUNCTION(NAME, istriangle)(const TYPE a, const TYPE b,
                                         const TYPE c) {
  const DATA_TYPE mul0 = (POINT2D_X(b) - POINT2D_X(a)) *
                         (POINT2D_Y(c) - POINT2D_Y(a)),
                  mul1 = (POINT2D_X(c) - POINT2D_X(a)) *
                         (POINT2D_Y(b) - POINT2D_Y(a));

  return DATA_NE(mul0, mul1);
}

/* three point concurrent fofmula (x2-x1)(y3-y1)=(x3-x1)(y2-y1) */
cgraph_bool_t FUNCTION(NAME, isconcurrent)(const TYPE a, const TYPE b,
                                           const TYPE c) {
  const DATA_TYPE mul0 = (POINT2D_X(b) - POINT2D_X(a)) *
                         (POINT2D_Y(c) - POINT2D_Y(a)),
                  mul1 = (POINT2D_X(c) - POINT2D_X(a)) *
                         (POINT2D_Y(b) - POINT2D_Y(a));

  return DATA_EQ(mul0, mul1);
}

/**
 * @brief Check whether three points are coplanar for cgraph_point2d_t
 */
cgraph_bool_t FUNCTION(NAME, iscoplanar)(const TYPE a, const TYPE b,
                                         const TYPE c) {
  return CGRAPH_TRUE;
}

/* triangle size fofmula S = 0.5 * |(x2-x1)(y3-y1)-(x3-x1)(y2-y1)| */
DATA_TYPE FUNCTION(NAME, triangle_size)(const TYPE a, const TYPE b,
                                        const TYPE c) {
  const DATA_TYPE mul0 = (POINT2D_X(b) - POINT2D_X(a)) *
                         (POINT2D_Y(c) - POINT2D_Y(a)),
                  mul1 = (POINT2D_X(c) - POINT2D_X(a)) *
                         (POINT2D_Y(b) - POINT2D_Y(a));

  return 0.5 * FUNCTION(DATA_NAME, abs)(mul0 - mul1);
}

/**
 * @brief Compute the centroid of a triangle for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, triangle_gcenter)(const TYPE a, const TYPE b,
                                      const TYPE c) {
  TYPE res = FUNCTION(NAME, add)(FUNCTION(NAME, add)(a, b), c);

  return FUNCTION(NAME, divf)(res, 3.0);
}

/**
 * Given P1(x1, y1), P2(x2, y2) and P3(x3, y3), the circle among them is defined
 * as AX2 + Ay2 + Bx + Cy + D = 0
 * where
 * A = x1*(y2 - y3) - y1*(x2 - x3) + x2*y3 - x3*y2
 * B = (x1*x1 + y1*y1)*(y3 - y2) + (x2*x2 + y2*y2)*(y1 - y3) + (x3*x3 + y3*y3) *
 * (y2 - y1)
 * C = (x1*x1 + y1*y1)*(x2 - x3) + (x2*x2 + y2*y2)*(x3 - x1) + (x3*x3 + y3*y3) *
 * (x1 - x2)
 * D = (x1*x1 + y1*y1)*(x3*y2 - x2*y3) + (x2*x2 + y2*y2)*(x1*y3 -
 * x3*y1) + (x3*x3 + y3*y3)*(x2*y1 - x1*y2)
 * The circle details is
 * x = -B/2A
 * y = -C/2A
 * r = sqrt((B*B+C*C-4*A*D)/(4*A*A))
 */
TYPE FUNCTION(NAME, circle_center)(const TYPE x, const TYPE y, const TYPE z) {
  const DATA_TYPE sx2 =
                      POINT2D_X(x) * POINT2D_X(x) + POINT2D_Y(x) * POINT2D_Y(x),
                  sy2 =
                      POINT2D_X(y) * POINT2D_X(y) + POINT2D_Y(y) * POINT2D_Y(y),
                  sz2 =
                      POINT2D_X(z) * POINT2D_X(z) + POINT2D_Y(z) * POINT2D_Y(z),
                  dx_yz = POINT2D_X(y) - POINT2D_X(z),
                  dy_yz = POINT2D_Y(y) - POINT2D_Y(z);

  const DATA_TYPE A = POINT2D_X(x) * dy_yz - POINT2D_Y(x) * dx_yz +
                      POINT2D_X(y) * POINT2D_Y(z) - POINT2D_X(z) * POINT2D_Y(y),
                  B = sx2 * (-dy_yz) + sy2 * (POINT2D_Y(x) - POINT2D_Y(z)) +
                      sz2 * (POINT2D_Y(y) - POINT2D_Y(x)),
                  C = sx2 * dx_yz + sy2 * (POINT2D_X(z) - POINT2D_X(x)) +
                      sz2 * (POINT2D_X(x) - POINT2D_X(y));
  const DATA_TYPE A_1_half = 0.5 / A;
  TYPE res;
  POINT2D_X(res) = -B * A_1_half;
  POINT2D_Y(res) = -C * A_1_half;

  return res;
}

/**
 * @brief Compute the radius of a circle through three points for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, circle_radius)(const TYPE x, const TYPE y,
                                        const TYPE z) {
  const DATA_TYPE sx2 =
                      POINT2D_X(x) * POINT2D_X(x) + POINT2D_Y(x) * POINT2D_Y(x),
                  sy2 =
                      POINT2D_X(y) * POINT2D_X(y) + POINT2D_Y(y) * POINT2D_Y(y),
                  sz2 =
                      POINT2D_X(z) * POINT2D_X(z) + POINT2D_Y(z) * POINT2D_Y(z),
                  dx_yz = POINT2D_X(y) - POINT2D_X(z),
                  dy_yz = POINT2D_Y(y) - POINT2D_Y(z);

  const DATA_TYPE A = POINT2D_X(x) * dy_yz - POINT2D_Y(x) * dx_yz +
                      POINT2D_X(y) * POINT2D_Y(z) - POINT2D_X(z) * POINT2D_Y(y),
                  B = sx2 * (-dy_yz) + sy2 * (POINT2D_Y(x) - POINT2D_Y(z)) +
                      sz2 * (POINT2D_Y(y) - POINT2D_Y(x)),
                  C = sx2 * dx_yz + sy2 * (POINT2D_X(z) - POINT2D_X(x)) +
                      sz2 * (POINT2D_X(x) - POINT2D_X(y)),
                  D = sx2 * (POINT2D_X(z) * POINT2D_Y(y) -
                             POINT2D_X(y) * POINT2D_Y(z)) +
                      sy2 * (POINT2D_X(x) * POINT2D_Y(z) -
                             POINT2D_X(z) * POINT2D_Y(x)) +
                      sz2 * (POINT2D_X(y) * POINT2D_Y(x) -
                             POINT2D_X(x) * POINT2D_Y(y));

  return sqrt((B * B + C * C - 4.0 * A * D) / (4 * A * A));
}

/**
 * @brief Park Transfer: alpha-beta to d-q
 * [ud, uq] = m*[[cos(angle), sin(angle)], [-sin(angle), cos(angle)]] * [ua, ub]
 */
TYPE FUNCTION(NAME, park)(const TYPE x, const DATA_TYPE m,
                          const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), sin_angle = sin(angle);
  TYPE res;
  POINT2D_X(res) = m * (POINT2D_X(x) * cos_angle + POINT2D_Y(x) * sin_angle);
  POINT2D_Y(res) = m * (-POINT2D_X(x) * sin_angle + POINT2D_Y(x) * cos_angle);

  return res;
}

/**
 * @brief Park Inverse Transfer: d-q to alpha-beta
 * [ua, ub] = m*[[cos(angle), -sin(angle)], [sin(angle), cos(angle)]] * [ud, uq]
 */
TYPE FUNCTION(NAME, park_inv)(const TYPE x, const DATA_TYPE m,
                              const DATA_TYPE angle) {
  const DATA_TYPE cos_angle = cos(angle), sin_angle = sin(angle);
  TYPE res;
  POINT2D_X(res) = m * (POINT2D_X(x) * cos_angle - POINT2D_Y(x) * sin_angle);
  POINT2D_Y(res) = m * (POINT2D_X(x) * sin_angle + POINT2D_Y(x) * cos_angle);

  return res;
}

/**
 * @brief Line Equation
 * Given P1(x1, y1) and P2(x2, y2), the line between P1 and P2 can be defined as
 * Ax + By + C = 0
 * where
 * A = y2 - y1
 * B = x1 - x2
 * C = x2*y1 - x1*y2
 */
TYPE FUNCTION(NAME, line)(const TYPE x, const TYPE y, DATA_TYPE *z) {
  TYPE res;
  POINT2D_X(res) = POINT2D_Y(y) - POINT2D_Y(x);
  POINT2D_Y(res) = POINT2D_X(x) - POINT2D_X(y);
  if (NULL == z) {
    return res;
  }
  *z = POINT2D_X(y) * POINT2D_Y(x) - POINT2D_X(x) * POINT2D_Y(y);

  return res;
}

/** supplementary scalar APIs declared by cgraph_template_data.ht */
cgraph_size_t FUNCTION(NAME, cmplen)(const TYPE cthis, const cgraph_size_t len) {
  (void)cthis;

  return (0 < len) ? 1 : 0;
}

/**
 * @brief Format the value into a character buffer for cgraph_point2d_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE cthis) {
  return cgraph_file_snprintf(cbuf, size, OUT_FMT, POINT2D_X(cthis),
                              POINT2D_Y(cthis));
}

/**
 * @brief Encode the value as a string for cgraph_point2d_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE cthis) {
  static cgraph_char_t cbuf[128];
  FUNCTION(NAME, snprint)(cbuf, sizeof(cbuf), cthis);

  return cbuf;
}

/**
 * @brief Decode a value from a string for cgraph_point2d_t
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
  if (2 == sscanf(cbuf, IN_FMT, &POINT2D_X(res), &POINT2D_Y(res))) {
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
 * @brief Normalize the representation of the value for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, fmt)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, fmt)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, fmt)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Truncate to the integer part for cgraph_point2d_t
 */
TYPE FUNCTION(NAME, int)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, int)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, int)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Round up to the nearest integer for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, ceil)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, ceil)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, ceil)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Round down to the nearest integer for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, floor)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, floor)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, floor)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the sine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sin)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, sin)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, sin)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the cosine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, cos)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, cos)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, cos)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the tangent for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, tan)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, tan)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, tan)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the arcsine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, asin)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, asin)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, asin)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the arccosine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, acos)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, acos)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, acos)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the arctangent for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, atan)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, atan)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, atan)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the hyperbolic sine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sinh)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, sinh)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, sinh)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the hyperbolic cosine for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, cosh)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, cosh)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, cosh)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the hyperbolic tangent for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, tanh)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, tanh)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, tanh)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the natural logarithm for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, log)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, log)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the base-2 logarithm for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log2)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, log2)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, log2)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the base-10 logarithm for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, log10)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, log10)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, log10)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the exponential for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, exp)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, exp)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, exp)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the inverse square root for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, sqrt_inv)(const TYPE x) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, sqrt_inv)(POINT2D_X(x));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, sqrt_inv)(POINT2D_Y(x));

  return res;
}

/**
 * @brief Compute the remainder of a division for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, mod)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, mod)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, mod)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Raise a value to the given power for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, pow)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, pow)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, pow)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Raise values component-wise to a power for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, dpow)(const TYPE x, const TYPE y) {
  return FUNCTION(NAME, pow)(x, y);
}

/**
 * @brief Divide two values using integer division for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, idiv)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, idiv)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, idiv)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Compute the harmonic mean of two values for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, hmean)(const TYPE x, const TYPE y) {
  TYPE res;
  POINT2D_X(res) = FUNCTION(DATA_NAME, hmean)(POINT2D_X(x), POINT2D_X(y));
  POINT2D_Y(res) = FUNCTION(DATA_NAME, hmean)(POINT2D_Y(x), POINT2D_Y(y));

  return res;
}

/**
 * @brief Initialize a value from a float32 value for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, initf32)(const cgraph_float32_t data) {
  TYPE res = FUNCTION(NAME, zero)();
  POINT2D_X(res) = (DATA_TYPE)data;

  return res;
}

/**
 * @brief Initialize a value from a float64 value for cgraph_point2d_t
 */
__INLINE__ TYPE FUNCTION(NAME, initf64)(const cgraph_float64_t data) {
  TYPE res = FUNCTION(NAME, zero)();
  POINT2D_X(res) = (DATA_TYPE)data;

  return res;
}

/**
 * @brief Convert the value to float32 for cgraph_point2d_t
 */
__INLINE__ cgraph_float32_t FUNCTION(NAME, tof32)(const TYPE x) {
  return (cgraph_float32_t)POINT2D_X(x);
}

/**
 * @brief Convert the value to float64 for cgraph_point2d_t
 */
__INLINE__ cgraph_float64_t FUNCTION(NAME, tof64)(const TYPE x) {
  return (cgraph_float64_t)POINT2D_X(x);
}

/**
 * @brief Check whether the first value is greater than the second for
 *        cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, gt)(const TYPE x, const TYPE y) {
  return GT(x, y);
}

/**
 * @brief Check whether the value is one for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isone)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, one)());
}

/**
 * @brief Check whether the value is positive for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISPOS(x));
}

/**
 * @brief Check whether the value is negative for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNEG(x));
}

/**
 * @brief Check whether the value is the maximum value for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismax)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, max)());
}

/**
 * @brief Check whether the value is the minimum value for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ismin)(const TYPE x) {
  return FUNCTION(NAME, eq)(x, FUNCTION(NAME, min)());
}

/**
 * @brief Check whether the value is NaN for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNAN(x));
}

/**
 * @brief Check whether the value is infinite for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISINF(x));
}

/**
 * @brief Check whether the value is positive infinity for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISPINF(x));
}

/**
 * @brief Check whether the value is negative infinity for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE x) {
  return CGRAPH_TEST(DATA_ISNINF(x));
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE x) {
  return FUNCTION(NAME, isnan)(x);
}

/**
 * @brief Check whether the value is infinite for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE x) {
  return FUNCTION(NAME, isinf)(x);
}

/**
 * @brief Check whether the value is even for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, iseven)(POINT2D_X(x)) &&
                     FUNCTION(DATA_NAME, iseven)(POINT2D_Y(x)));
}

/**
 * @brief Check whether the value is odd for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, isodd)(POINT2D_X(x)) &&
                     FUNCTION(DATA_NAME, isodd)(POINT2D_Y(x)));
}

/**
 * @brief Check whether the value is a power of two for cgraph_point2d_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE x) {
  return CGRAPH_TEST(FUNCTION(DATA_NAME, ispow2)(POINT2D_X(x)) &&
                     FUNCTION(DATA_NAME, ispow2)(POINT2D_Y(x)));
}

/**
 * @brief Compute the area of a circle from its radius for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, circle_size)(const DATA_TYPE radian) {
  return FUNCTION(DATA_NAME, pi)() * radian * radian;
}

/**
 * @brief Compute the circumference of a circle for cgraph_point2d_t
 */
DATA_TYPE FUNCTION(NAME, circle_circumference)(const DATA_TYPE radian) {
  return 2.0 * FUNCTION(DATA_NAME, pi)() * radian;
}
