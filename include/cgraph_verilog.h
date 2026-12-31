/**
 * @file cgraph_verilog.h
 * @brief the verilog code generator
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_VERILOG_H__
#define __CGRAPH_VERILOG_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * TARGET 1 : learn more knowledge about software and hardware
 * TARGET 2 : know more ways to solve cross-field problems
 * TARGET 3 : work harder to catch more opportunities
 */
#include "cgraph_config.h"

/**
 * @brief Return the minimum sampling time of a clock handshake
 */
extern cgraph_size_t
cgraph_verilog_handshake_sampletime_min(const cgraph_size_t clk0_period,
                                        const cgraph_size_t clk1_period,
                                        const cgraph_size_t sync_cycle);

/**
 * @brief Return the maximum sampling time of a clock handshake
 */
extern cgraph_size_t
cgraph_verilog_handshake_sampletime_max(const cgraph_size_t clk0_period,
                                        const cgraph_size_t clk1_period,
                                        const cgraph_size_t sync_cycle);

/**
 * @brief Return the minimum sampling cycle count of a clock handshake
 */
extern cgraph_size_t
cgraph_verilog_handshake_samplecycle_min(const cgraph_float64_t clk0_freq,
                                         const cgraph_float64_t clk1_freq,
                                         const cgraph_size_t sync_cycle);
/**
 * @brief Return the maximum sampling cycle count of a clock handshake
 */
extern cgraph_size_t
cgraph_verilog_handshake_samplecycle_max(const cgraph_float64_t clk0_freq,
                                         const cgraph_float64_t clk1_freq,
                                         const cgraph_size_t sync_cycle);

/**
 * @brief Generate a Verilog finite-state machine module
 */
extern cgraph_bool_t cgraph_verilog_fsm(FILE *fp, const cgraph_char_t *prefix,
                                        const cgraph_int_t states);
/**
 * @brief Generate a Verilog Gray-coded finite-state machine module
 */
extern cgraph_bool_t cgraph_verilog_fsm_gray(FILE *fp,
                                             const cgraph_char_t *prefix,
                                             const cgraph_int_t states);

/**
 * @brief Generate the Verilog clkgen_even module for even clock division
 */
extern cgraph_bool_t cgraph_verilog_clkgen_even(FILE *fp,
                                                const cgraph_size_t len);
/**
 * @brief Generate the Verilog clkgen_odd module for odd clock division
 */
extern cgraph_bool_t cgraph_verilog_clkgen_odd(FILE *fp,
                                               const cgraph_size_t len);
/**
 * @brief Generate the Verilog clkgen module for clock division
 */
extern cgraph_bool_t cgraph_verilog_clkgen(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a Verilog synchronizer module
 */
extern cgraph_bool_t cgraph_verilog_sync(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a Verilog input filter module
 */
extern cgraph_bool_t cgraph_verilog_filter(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a simple Verilog example module
 */
extern cgraph_bool_t cgraph_verilog_simple(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a Verilog edge detector module
 */
extern cgraph_bool_t cgraph_verilog_edgedect(FILE *fp);
/**
 * @brief Generate a Verilog FIFO module
 */
extern cgraph_bool_t cgraph_verilog_fifo(FILE *fp, const cgraph_size_t vlen,
                                         const cgraph_size_t len);
/**
 * @brief Generate a Verilog shift register module
 */
extern cgraph_bool_t cgraph_verilog_shift(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a Verilog cyclic redundancy check module
 */
extern cgraph_bool_t cgraph_verilog_crc(FILE *fp, const cgraph_size_t len);
/**
 * @brief Generate a Verilog testbench
 */
extern cgraph_bool_t cgraph_verilog_tbench(FILE *fp,
                                           const cgraph_size_t delay_time);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_VERILOG_H__ */
