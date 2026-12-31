/**
 * @file cgraph_rand.h
 * @brief the 32-bit and 64-bit random number generator functions
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_RAND_H__
#define __CGRAPH_RAND_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

/** 32-bit random number */
#ifndef RAND32_MAX
#define RAND32_MAX CGRAPH_UINT32_MAX
#endif

/** 32-bit random integer generator */
extern void cgraph_rand32_init(cgraph_uint32_t (*func)(void));
/**
 * @brief Set the 32-bit random seed
 */
extern void cgraph_rand32_srand(const cgraph_uint32_t seed);
/**
 * @brief Return the current 32-bit random seed
 */
extern cgraph_uint32_t cgraph_rand32_seed(void);
/**
 * @brief Generate the next 32-bit random value
 */
extern cgraph_uint32_t cgraph_rand32_rand(void);

/**
 * @brief Generate a 32-bit random value with the Miller generator
 */
extern cgraph_uint32_t cgraph_rand32_miller(void);

/**
 * @brief xorshift-32 Author    : Marsaglia Method    : Xorshift Algorithm
 *        Arguments :
 */
extern cgraph_uint32_t cgraph_rand32_xorshift(void);
/**
 * @brief Advance the xoshiro128 state with the jump polynomial
 */
extern void cgraph_rand32_xoshiro128_jump(cgraph_uint32_t (*xoshiro128)(void));
/**
 * @brief Advance the xoshiro128 state with the long-jump polynomial
 */
extern void
    cgraph_rand32_xoshiro128_longjmp(cgraph_uint32_t (*xoshiro128)(void));
/**
 * @brief Generate a 32-bit random value with xoshiro128++
 */
extern cgraph_uint32_t cgraph_rand32_xoshiro128pp(void);
/**
 * @brief Generate a 32-bit random value with xoshiro128**
 */
extern cgraph_uint32_t cgraph_rand32_xoshiro128ss(void);

/**
 * @brief Initialize the 32-bit MT19937 state
 */
extern void cgraph_rand32_mt19937_init(void);
/**
 * @brief Generate a 32-bit random value with MT19937
 */
extern cgraph_uint32_t cgraph_rand32_mt19937(void);

/**
 * @brief PCG XSH-RR
 */
extern cgraph_uint32_t cgraph_rand32_pcg(void);

/**
 * @brief Generate a 32-bit value uniformly in [min, max)
 */
extern cgraph_uint32_t cgraph_rand32_uniform(const cgraph_uint32_t min,
                                             const cgraph_uint32_t max);
/**
 * @brief Generate a normally distributed 32-bit floating value
 */
extern cgraph_float32_t cgraph_rand32_normal(const cgraph_float32_t mu,
                                             const cgraph_float32_t sigma);

/** 64-bit random number */
#ifndef RAND64_MAX
#define RAND64_MAX CGRAPH_UINT64_MAX
#endif

/** 64-bit random integer generator */
extern void cgraph_rand64_init(cgraph_uint64_t (*func)(void));
/**
 * @brief Set the 64-bit random seed
 */
extern void cgraph_rand64_srand(const cgraph_uint64_t seed);
/**
 * @brief Return the current 64-bit random seed
 */
extern cgraph_uint64_t cgraph_rand64_seed(void);
/**
 * @brief Generate the next 64-bit random value
 */
extern cgraph_uint64_t cgraph_rand64_rand(void);

/**
 * @brief Generate a 64-bit random value with the MMIX generator
 */
extern cgraph_uint64_t cgraph_rand64_mmix(void);

/**
 * @brief xorshift-64
 */
extern cgraph_uint64_t cgraph_rand64_xorshift(void);
/**
 * @brief Generate a 64-bit random value with xorshift64*
 */
extern cgraph_uint64_t cgraph_rand64_xorshift64s(void);
/**
 * @brief Generate a 64-bit random value with xorshift128+
 */
extern cgraph_uint64_t cgraph_rand64_xorshift128p(void);
/**
 * @brief Advance the xoshiro256 state with the jump polynomial
 */
extern void cgraph_rand64_xoshiro256_jump(cgraph_uint64_t (*xoshiro256)(void));
/**
 * @brief Advance the xoshiro256 state with the long-jump polynomial
 */
extern void
    cgraph_rand64_xoshiro256_longjmp(cgraph_uint64_t (*xoshiro256)(void));
/**
 * @brief Generate a 64-bit random value with xoshiro256++
 */
extern cgraph_uint64_t cgraph_rand64_xoshiro256pp(void);
/**
 * @brief Generate a 64-bit random value with xoshiro256**
 */
extern cgraph_uint64_t cgraph_rand64_xoshiro256ss(void);

/**
 * @brief Initialize the 64-bit MT19937 state
 */
extern void cgraph_rand64_mt19937_init(void);
/**
 * @brief Generate a 64-bit random value with MT19937
 */
extern cgraph_uint64_t cgraph_rand64_mt19937(void);

/**
 * @brief Generate a 64-bit random value with PCG XSH-RR
 */
extern cgraph_uint64_t cgraph_rand64_pcg(void);

/**
 * @brief Generate a 64-bit value uniformly in [min, max)
 */
extern cgraph_uint64_t cgraph_rand64_uniform(const cgraph_uint64_t min,
                                             const cgraph_uint64_t max);
/**
 * @brief Generate a normally distributed 64-bit floating value
 */
extern cgraph_float64_t cgraph_rand64_normal(const cgraph_float64_t mu,
                                             const cgraph_float64_t sigma);

/**
 * @brief Generate a random boolean value
 */
extern cgraph_bool_t cgraph_rand_bool(void);
/**
 * @brief Generate a random logic value
 */
extern cgraph_logic_t cgraph_rand_logic(void);
/**
 * @brief Generate a random size below the given limit
 */
extern cgraph_size_t cgraph_rand_size(const cgraph_size_t size);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_RAND_H__ */
