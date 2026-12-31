/**
 * @file cgraph_sir.h
 * @brief SIR virus propagation model
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_SIR_H__
#define __CGRAPH_SIR_H__

#ifdef __cplusplus
extern "C" {
#endif

/** used to clear common-defined macro variables, except included only */
#ifndef __CGRAPH_MACRO_CFLAG__
#define __CGRAPH_MACRO_CFLAG__
#endif

#include "cgraph_config.h"

typedef struct {
  cgraph_float64_t s, i, r;
} cgraph_sir_t;

#define SIR_S(t) (t).s
#define SIR_I(t) (t).i
#define SIR_R(t) (t).r

/**
 * @brief Initialize an SIR model state
 */
extern cgraph_sir_t cgraph_sir_init(const cgraph_float64_t s,
                                    const cgraph_float64_t i,
                                    const cgraph_float64_t r);
/**
 * @brief Advance an SIR model by one step
 */
extern cgraph_sir_t cgraph_sir_next(const cgraph_sir_t current,
                                    const cgraph_float64_t beta,
                                    const cgraph_float64_t gamma);
/**
 * @brief Fill a time series by iterating an SIR model
 */
extern cgraph_sir_t *cgraph_sir_series(cgraph_sir_t *data,
                                       const cgraph_size_t len,
                                       const cgraph_float64_t beta,
                                       const cgraph_float64_t gamma);

typedef struct {
  cgraph_float64_t s, e, i, r;
} cgraph_seir_t;

#define SEIR_S(t) (t).s
#define SEIR_E(t) (t).e
#define SEIR_I(t) (t).i
#define SEIR_R(t) (t).r

/**
 * @brief Initialize an SEIR model state
 */
extern cgraph_seir_t cgraph_seir_init(const cgraph_float64_t s,
                                      const cgraph_float64_t e,
                                      const cgraph_float64_t i,
                                      const cgraph_float64_t r);
/**
 * @brief Advance an SEIR model by one step
 */
extern cgraph_seir_t cgraph_seir_next(const cgraph_seir_t current,
                                      const cgraph_float64_t alpha,
                                      const cgraph_float64_t beta,
                                      const cgraph_float64_t gamma,
                                      const cgraph_float64_t delta);
/**
 * @brief Fill a time series by iterating an SEIR model
 */
extern cgraph_seir_t *
cgraph_seir_series(cgraph_seir_t *data, const cgraph_size_t len,
                   const cgraph_float64_t alpha, const cgraph_float64_t beta,
                   const cgraph_float64_t gamma, const cgraph_float64_t delta);

typedef struct {
  cgraph_float64_t s, e, i, r, d;
} cgraph_seird_t;

#define SEIRD_S(t) (t).s
#define SEIRD_E(t) (t).e
#define SEIRD_I(t) (t).i
#define SEIRD_R(t) (t).r
#define SEIRD_D(t) (t).d

/**
 * @brief Initialize an SEIRD model state
 */
extern cgraph_seird_t cgraph_seird_init(const cgraph_float64_t s,
                                        const cgraph_float64_t e,
                                        const cgraph_float64_t i,
                                        const cgraph_float64_t r,
                                        const cgraph_float64_t d);
/**
 * @brief Advance an SEIRD model by one step
 */
extern cgraph_seird_t
cgraph_seird_next(const cgraph_seird_t current, const cgraph_float64_t alpha,
                  const cgraph_float64_t beta, const cgraph_float64_t gamma,
                  const cgraph_float64_t delta, const cgraph_float64_t lambda);
/**
 * @brief Fill a time series by iterating an SEIRD model
 */
extern cgraph_seird_t *
cgraph_seird_series(cgraph_seird_t *data, const cgraph_size_t len,
                    const cgraph_float64_t alpha, const cgraph_float64_t beta,
                    const cgraph_float64_t gamma, const cgraph_float64_t delta,
                    const cgraph_float64_t lambda);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_SIR_H__ */
