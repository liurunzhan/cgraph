#include "cgraph_sir.h"

/**
 * SIR model
 * dS/dt = -beta * S * I
 * dI/dt = beta * S * I - gamma * I
 * dR/dt = gamma * I
 */
cgraph_sir_t cgraph_sir_init(const cgraph_float64_t s, const cgraph_float64_t i,
                             const cgraph_float64_t r) {
  cgraph_sir_t init;
  SIR_S(init) = s;
  SIR_I(init) = i;
  SIR_R(init) = r;

  return init;
}

/**
 * @brief Advance an SIR model by one step
 */
cgraph_sir_t cgraph_sir_next(const cgraph_sir_t current,
                             const cgraph_float64_t beta,
                             const cgraph_float64_t gamma) {
  cgraph_float64_t bSI = beta * SIR_S(current) * SIR_I(current),
                   gI = gamma * SIR_I(current);
  cgraph_sir_t next = current;
  SIR_S(next) -= bSI;
  SIR_I(next) += bSI - gI;
  SIR_R(next) += gI;

  return next;
}

/**
 * @brief Fill a time series by iterating an SIR model
 */
cgraph_sir_t *cgraph_sir_series(cgraph_sir_t *data, const cgraph_size_t len,
                                const cgraph_float64_t beta,
                                const cgraph_float64_t gamma) {
  if (NULL == data) {
    return data;
  }
  CGRAPH_LOOP(i, 1, len)
  data[i] = cgraph_sir_next(data[i - 1], beta, gamma);
  CGRAPH_LOOP_END

  return data;
}

/**
 * SEIR model
 * dS/dt = -beta * S * I
 * dE/dt = beta * S * I - (alpha + gamma) * E
 * dI/dt = alpha * E - delta * I
 * dR/dt = gamma * E + delta * I
 */
cgraph_seir_t cgraph_seir_init(const cgraph_float64_t s,
                               const cgraph_float64_t e,
                               const cgraph_float64_t i,
                               const cgraph_float64_t r) {
  cgraph_seir_t init;
  SEIR_S(init) = s;
  SEIR_E(init) = e;
  SEIR_I(init) = i;
  SEIR_R(init) = r;

  return init;
}

/**
 * @brief Advance an SEIR model by one step
 */
cgraph_seir_t cgraph_seir_next(const cgraph_seir_t current,
                               const cgraph_float64_t alpha,
                               const cgraph_float64_t beta,
                               const cgraph_float64_t gamma,
                               const cgraph_float64_t delta) {
  cgraph_float64_t bSI = beta * SEIR_S(current) * SEIR_I(current),
                   aE = alpha * SEIR_E(current), gE = gamma * SEIR_E(current),
                   dI = delta * SEIR_I(current);
  cgraph_seir_t next = current;
  SEIR_S(next) -= bSI;
  SEIR_E(next) += bSI - aE - gE;
  SEIR_I(next) += aE - dI;
  SEIR_R(next) += gE + dI;

  return next;
}

/**
 * @brief Fill a time series by iterating an SEIR model
 */
cgraph_seir_t *cgraph_seir_series(cgraph_seir_t *data, const cgraph_size_t len,
                                  const cgraph_float64_t alpha,
                                  const cgraph_float64_t beta,
                                  const cgraph_float64_t gamma,
                                  const cgraph_float64_t delta) {
  if (NULL == data) {
    return data;
  }
  CGRAPH_LOOP(i, 1, len)
  data[i] = cgraph_seir_next(data[i - 1], alpha, beta, gamma, delta);
  CGRAPH_LOOP_END

  return data;
}

/**
 * SEIRD model
 * dS/dt = -lambda * beta * S * (I + E)
 * dE/dt = lambda * beta * S * (I + E) - alpha * E
 * dI/dt = alpha * E - (gamma + delta) * I
 * dD/dt = delta * I
 * dR/dt = gamma * I
 */
cgraph_seird_t cgraph_seird_init(const cgraph_float64_t s,
                                 const cgraph_float64_t e,
                                 const cgraph_float64_t i,
                                 const cgraph_float64_t r,
                                 const cgraph_float64_t d) {
  cgraph_seird_t init;
  SEIRD_S(init) = s;
  SEIRD_E(init) = e;
  SEIRD_I(init) = i;
  SEIRD_R(init) = r;
  SEIRD_D(init) = d;

  return init;
}

/**
 * @brief Advance an SEIRD model by one step
 */
cgraph_seird_t
cgraph_seird_next(const cgraph_seird_t current, const cgraph_float64_t alpha,
                  const cgraph_float64_t beta, const cgraph_float64_t gamma,
                  const cgraph_float64_t delta, const cgraph_float64_t lambda) {
  cgraph_float64_t lbSIE = lambda * beta * SEIRD_S(current) *
                           (SEIRD_I(current) + SEIRD_E(current)),
                   aE = alpha * SEIRD_E(current), gI = gamma * SEIRD_I(current),
                   dI = delta * SEIRD_I(current);
  cgraph_seird_t next = current;
  SEIRD_S(next) -= lbSIE;
  SEIRD_E(next) += lbSIE - aE;
  SEIRD_I(next) += aE - gI - dI;
  SEIRD_D(next) += dI;
  SEIRD_R(next) += gI;

  return next;
}

/**
 * @brief Fill a time series by iterating an SEIRD model
 */
cgraph_seird_t *
cgraph_seird_series(cgraph_seird_t *data, const cgraph_size_t len,
                    const cgraph_float64_t alpha, const cgraph_float64_t beta,
                    const cgraph_float64_t gamma, const cgraph_float64_t delta,
                    const cgraph_float64_t lambda) {
  if (NULL == data) {
    return data;
  }
  CGRAPH_LOOP(i, 1, len)
  data[i] = cgraph_seird_next(data[i - 1], alpha, beta, gamma, delta, lambda);
  CGRAPH_LOOP_END

  return data;
}
