/**
 * @file cgraph_data.h
 * @brief the apis of data types in cgraph
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_DATA_H__
#define __CGRAPH_DATA_H__

#ifdef __cplusplus
extern "C" {
#endif

/** used to clear common-defined macro variables, except included only */
#ifndef __CGRAPH_MACRO_CFLAG__
#define __CGRAPH_MACRO_CFLAG__
#endif

#include "cgraph_bigint.h"
#include "cgraph_bignum.h"
#include "cgraph_bitset.h"
#include "cgraph_bool.h"
#include "cgraph_complex.h"
#include "cgraph_float128.h"
#include "cgraph_float16.h"
#include "cgraph_float32.h"
#include "cgraph_float64.h"
#include "cgraph_float8.h"
#include "cgraph_fraction.h"
#include "cgraph_int.h"
#include "cgraph_int128.h"
#include "cgraph_int16.h"
#include "cgraph_int32.h"
#include "cgraph_int64.h"
#include "cgraph_int8.h"
#include "cgraph_logic.h"
#include "cgraph_long.h"
#include "cgraph_point2d.h"
#include "cgraph_point3d.h"
#include "cgraph_quat.h"
#include "cgraph_string.h"
#include "cgraph_time.h"

/**
 * @brief Convert the value to logic
 */
extern cgraph_logic_t cgraph_bool_to_logic(const cgraph_bool_t x);
/**
 * @brief Convert the value to bool
 */
extern cgraph_bool_t cgraph_logic_to_bool(const cgraph_logic_t x);

/**
 * @brief Convert the value to string
 */
extern cgraph_string_t *cgraph_bool_to_string(const cgraph_bool_t x);
/**
 * @brief Convert the value to bool
 */
extern cgraph_bool_t cgraph_string_to_bool(const cgraph_string_t *cthis);

/**
 * @brief Convert the value to string
 */
extern cgraph_string_t *cgraph_bigint_to_string(const cgraph_bigint_t *cthis);
/**
 * @brief Convert the value to bigint
 */
extern cgraph_bigint_t *cgraph_string_to_bigint(const cgraph_string_t *cthis);

/**
 * @brief Convert the value to bignum
 */
extern cgraph_bignum_t *cgraph_bigint_to_bignum(const cgraph_bigint_t *cthis);
/**
 * @brief Convert the value to bigint
 */
extern cgraph_bigint_t *cgraph_bignum_to_bigint(const cgraph_bignum_t *cthis);

/**
 * @brief Convert the value to bitset
 */
extern cgraph_bitset_t *cgraph_bigint_to_bitset(const cgraph_bigint_t *cthis);
/**
 * @brief Convert the value to bigint
 */
extern cgraph_bigint_t *cgraph_bitset_to_bigint(const cgraph_bitset_t *cthis);

/**
 * @brief Compute the MD5 digest of a string as a big integer
 */
extern cgraph_bigint_t *cgraph_string_md5(const cgraph_string_t *cthis);
/**
 * @brief Compute the SHA-1 digest of a string as a big integer
 */
extern cgraph_bigint_t *cgraph_string_sha1(const cgraph_string_t *cthis);

/**
 * @brief Map a complex number to the unit sphere as a 3D point
 */
extern cgraph_point3d_t cgraph_complex_to_point3d(const cgraph_complex_t x);

/**
 * @brief Convert the value to float16
 */
extern cgraph_float16_t cgraph_float8_to_float16(const cgraph_float8_t x);
/**
 * @brief Convert the value to float32
 */
extern cgraph_float32_t cgraph_float8_to_float32(const cgraph_float8_t x);
/**
 * @brief Convert the value to float64
 */
extern cgraph_float64_t cgraph_float8_to_float64(const cgraph_float8_t x);
/**
 * @brief Convert the value to float128
 */
extern cgraph_float128_t cgraph_float8_to_float128(const cgraph_float8_t x);

/**
 * @brief Convert the value to float8
 */
extern cgraph_float8_t cgraph_float16_to_float8(const cgraph_float16_t x);
/**
 * @brief Convert the value to float32
 */
extern cgraph_float32_t cgraph_float16_to_float32(const cgraph_float16_t x);
/**
 * @brief Convert the value to float64
 */
extern cgraph_float64_t cgraph_float16_to_float64(const cgraph_float16_t x);
/**
 * @brief Convert the value to float128
 */
extern cgraph_float128_t cgraph_float16_to_float128(const cgraph_float16_t x);

/**
 * @brief Convert the value to float8
 */
extern cgraph_float8_t cgraph_float32_to_float8(const cgraph_float32_t x);
/**
 * @brief Convert the value to float16
 */
extern cgraph_float16_t cgraph_float32_to_float16(const cgraph_float32_t x);
/**
 * @brief Convert the value to float64
 */
extern cgraph_float64_t cgraph_float32_to_float64(const cgraph_float32_t x);
/**
 * @brief Convert the value to float128
 */
extern cgraph_float128_t cgraph_float32_to_float128(const cgraph_float32_t x);

/**
 * @brief Convert the value to float8
 */
extern cgraph_float8_t cgraph_float64_to_float8(const cgraph_float64_t x);
/**
 * @brief Convert the value to float16
 */
extern cgraph_float16_t cgraph_float64_to_float16(const cgraph_float64_t x);
/**
 * @brief Convert the value to float32
 */
extern cgraph_float32_t cgraph_float64_to_float32(const cgraph_float64_t x);
/**
 * @brief Convert the value to float128
 */
extern cgraph_float128_t cgraph_float64_to_float128(const cgraph_float64_t x);

/**
 * @brief Compute the 2D dot product and store it in the z component of a 3D point
 */
extern cgraph_point3d_t cgraph_point2d_xmul(const cgraph_point2d_t x,
                                            const cgraph_point2d_t y);
/**
 * @brief Convert the value to point3d
 */
extern cgraph_point3d_t cgraph_point2d_to_point3d(const cgraph_point2d_t x);
/**
 * @brief Spherical coordinate <x, y> => point3d res.x = r * cosx * cosy res.y = r
 *        * cosx * siny res.z = r * sinx
 */
extern cgraph_point3d_t cgraph_point2d_to_point3d_sc(const cgraph_point2d_t x,
                                                     const cgraph_float64_t r);
/**
 * @brief Convert the value to point2d
 */
extern cgraph_point2d_t cgraph_point3d_to_point2d(const cgraph_point3d_t x);
/**
 * @brief Spherical coordinate point3d => <x, y> x = arcsin(res.z / r) y =
 *        arctan(res.x / res.y)
 */
extern cgraph_point2d_t cgraph_point3d_to_point2d_sc(const cgraph_point3d_t x,
                                                     cgraph_float64_t *r);

/**
 * @brief Clarke Transfer [ua, ub] = [[1, -1/2, -1/2], [0, sqrt(3)/2, -sqrt(3)/2]]
 *        * [ua, ub, uc]
 */
extern cgraph_point2d_t
cgraph_point3d_to_point2d_clarke(const cgraph_point3d_t x,
                                 const cgraph_float64_t m);
/**
 * @brief Clarke Inverse Transfer [ua, ub, uc] = m * [[1, 0], [-1/2, sqrt(3)/2],
 *        [-1/2, -sqrt(3)/2]] * [ua, ub]
 */
extern cgraph_point3d_t
cgraph_point2d_to_point3d_clarke_inv(const cgraph_point2d_t x,
                                     const cgraph_float64_t m);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_DATA_H__ */
