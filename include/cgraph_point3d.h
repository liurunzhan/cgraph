/**
 * @file cgraph_point3d.h
 * @brief the apis of DATA TYPE cgraph_pont3d_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_POINT3D_H__
#define __CGRAPH_POINT3D_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

#include "cgraph_template_off.h"
#define TYPE_POINT3D
#include "cgraph_template.h"

/** data details: if needs another data memory, define Macro TYPE_WITH_DATA */
#define DATA_INUM (3)
#define DATA_NAME float64
#define DATA_TYPE TYPE_T(DATA_NAME)
#define DATA_ID ID_T(FLOAT64)
#define DATA_BITS CGRAPH_FLOAT64_BITS
#define DATA_ZERO (0.0)
#define DATA_ONE (1.0)
#define DATA_ONES (1.0)
#define DATA_MIN CGRAPH_FLOAT64_MIN
#define DATA_MAX CGRAPH_FLOAT64_MAX
#define DATA_NAN CGRAPH_FLOAT64_NAN
#define DATA_INF CGRAPH_FLOAT64_INF
#define DATA_PINF CGRAPH_FLOAT64_PINF
#define DATA_NINF CGRAPH_FLOAT64_NINF
#define DATA_EPSILON CGRAPH_FLOAT64_EPSILON
#define DATA_EPSILON_LEN CGRAPH_FLOAT64_BITS

/** type details: */
#define NAME point3d
#define TYPE TYPE_T(NAME)
#define ID ID_T(POINT3D)
#define BITS (sizeof(TYPE))
#define IN_FMT "(%lf,%lf,%lf)"
#define OUT_FMT "(%g,%g,%g)"
#if __STDC_VERSION__ >= 199901L
#define ZERO ((TYPE){{DATA_ZERO, DATA_ZERO, DATA_ZERO}})
#define ONE ((TYPE){{DATA_ONE, DATA_ZERO, DATA_ZERO}})
#define ONES ((TYPE){{DATA_ONE, DATA_ONE, DATA_ONE}})
#define MIN ((TYPE){{DATA_MIN, DATA_MIN, DATA_MIN}})
#define MAX ((TYPE){{DATA_MAX, DATA_MAX, DATA_MAX}})
#define NAN ((TYPE){{DATA_NAN, DATA_NAN, DATA_NAN}})
#define INF ((TYPE){{DATA_INF, DATA_INF, DATA_INF}})
#define PINF ((TYPE){{DATA_PINF, DATA_PINF, DATA_PINF}})
#define NINF ((TYPE){{DATA_NINF, DATA_NINF, DATA_NINF}})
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
 * @struct cgraph_point3d_t
 * @brief the object of 3-d point
 */
typedef struct {
  DATA_TYPE data[DATA_INUM];
} cgraph_point3d_t;

#if DATA_INUM != 3
#error DATA_INUM must be defined as 3, or will throw a compilation error
#endif

#define POINT3D_X(x) ((x).data[0])
#define POINT3D_Y(x) ((x).data[1])
#define POINT3D_Z(x) ((x).data[2])
#define POINT3D_MAG2(x)                                                        \
  ((POINT3D_X(x) * POINT3D_X(x)) + (POINT3D_Y(x) * POINT3D_Y(x)) +             \
   (POINT3D_Z(x) * POINT3D_Z(x)))

/** template module */
#include "cgraph_template_data.ht"

#include "cgraph_template_point.ht"

/**
 * @brief Compute the vector triple product
 */
extern TYPE FUNCTION(NAME, mixed)(const TYPE x, const TYPE y, const TYPE z);
/**
 * @brief Compute the scalar triple product
 */
extern DATA_TYPE FUNCTION(NAME, fmixed)(const TYPE x, const TYPE y,
                                        const TYPE z);
/**
 * @brief Compute the triple vector product
 */
extern TYPE FUNCTION(NAME, triple)(const TYPE x, const TYPE y, const TYPE z);
/**
 * @brief Compute the determinant
 */
extern DATA_TYPE FUNCTION(NAME, det)(const TYPE x, const TYPE y, const TYPE z);

/**
 * @brief Reverse the components in pairs
 */
extern TYPE FUNCTION(NAME, rev2)(const TYPE x);

/**
 * @brief Rotate a point around the x axis by the given angle
 */
extern TYPE FUNCTION(NAME, xrotl)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around the x axis by a negative angle for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, xrotr)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around the y axis by the given angle
 */
extern TYPE FUNCTION(NAME, yrotl)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around the y axis by a negative angle for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, yrotr)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around the z axis by the given angle
 */
extern TYPE FUNCTION(NAME, zrotl)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around the z axis by a negative angle for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, zrotr)(const TYPE x, const DATA_TYPE angle);
/**
 * @brief Rotate a point around an arbitrary axis
 */
extern TYPE FUNCTION(NAME, arol)(const TYPE x, const TYPE r,
                                 const DATA_TYPE angle);
/**
 * @brief Rotate a point around an arbitrary axis in the reverse direction for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, aror)(const TYPE x, const TYPE r,
                                 const DATA_TYPE angle);
/**
 * @brief Apply the inverse rotation around an arbitrary axis
 */
extern TYPE FUNCTION(NAME, arol_inv)(const TYPE x, const TYPE r,
                                     const DATA_TYPE angle);
/**
 * @brief Apply the inverse reverse rotation around an arbitrary axis for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, aror_inv)(const TYPE x, const TYPE r,
                                     const DATA_TYPE angle);

/**
 * @brief Scale a vector by a factor
 */
extern TYPE FUNCTION(NAME, scale)(const TYPE x, const TYPE rate);
/**
 * @brief Transform a point into camera coordinates using a look-at basis for
 *        cgraph_point3d_t
 */
extern TYPE FUNCTION(NAME, lookat)(const TYPE x, const TYPE r, const TYPE u,
                                   const TYPE d, const TYPE p);
/**
 * @brief Perspective Frustum and Normalized Device Coordinates(NDC) For x belongs
 *        to (r, l), y belongs to (t, b) and z belongs to (f, n): GL_PROKECTION =
 *        [[2n/(r-l), 0, (r+l)/(r-l), 0], [0, 2n/(t-b), (t+b)/(t-b), 0], [0, 0,
 *        -(f+n)/(f-n), -2fn/(f-n)], [0, 0, -1, 0]] where r = POINT3D_X(max), l =
 *        POINT3D_X(min), t = POINT3D_Y(max), b = POINT3D_Y(min), f =
 *        POINT3D_Z(max), n = POINT3D_Z(min)
 */
extern TYPE FUNCTION(NAME, glfrustum)(const TYPE x, const TYPE min,
                                      const TYPE max);
/**
 * @brief Orthographic Volume and Normalized Device Coordinates(NDC) For x belongs
 *        to (r, l), y belongs to (t, b) and z belongs to (f, n): GL_PROKECTION =
 *        [[2/(r-l), 0, 0, -(r+l)/(r-l)], [0, 2/(t-b), 0, -(t+b)/(t-b)], [0, 0,
 *        -2/(f-n), -(f+n)/(f-n)], [0, 0, 0, 1]] where r = POINT3D_X(max), l =
 *        POINT3D_X(min), t = POINT3D_Y(max), b = POINT3D_Y(min), f =
 *        POINT3D_Z(max), n = POINT3D_Z(min)
 */
extern TYPE FUNCTION(NAME, glvolume)(const TYPE x, const TYPE min,
                                     const TYPE max);

/**
 * @brief Line Equation Given P1(x1, y1, z1), P2(x2, y2, z2) and P3(x3, y3, z3),
 *        the line between P1 and P2 can be defined as (x - x1) / (x2 - x1) = (y -
 *        y1) / (y2 - y1) = (z - z1) / (z2 - z1) = t x = x1 + mt = x1 + (x2 - x1)t
 *        y = y1 + nt = y1 + (y2 - y1)t z = z1 - pt = z1 + (z2 - z1)t
 */
extern TYPE FUNCTION(NAME, line)(const TYPE x, const TYPE y, TYPE *p);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_MACRO_CFLAG__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_POINT3D_H__ */
