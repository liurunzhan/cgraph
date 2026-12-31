#include <stdio.h>

#include "cgraph.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("verilog");
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(cgraph_verilog_fsm_gray(stdout, "", 8), "fsm_gray");
  CGRAPH_ASSERT(cgraph_verilog_fsm(stdout, "FSM", 4), "fsm");
  CGRAPH_ASSERT(cgraph_verilog_clkgen_even(stdout, 2), "clkgen_even");
  CGRAPH_ASSERT(cgraph_verilog_clkgen_odd(stdout, 2), "clkgen_odd");
  CGRAPH_ASSERT(cgraph_verilog_clkgen(stdout, 2), "clkgen");
  CGRAPH_ASSERT(cgraph_verilog_sync(stdout, 2), "sync");
  CGRAPH_ASSERT(cgraph_verilog_filter(stdout, 2), "filter");
  CGRAPH_ASSERT(cgraph_verilog_simple(stdout, 2), "simple");
  CGRAPH_ASSERT(cgraph_verilog_edgedect(stdout), "edgedect");
  CGRAPH_ASSERT(cgraph_verilog_fifo(stdout, 8, 16), "fifo");
  CGRAPH_ASSERT(cgraph_verilog_shift(stdout, 8), "shift");
  CGRAPH_ASSERT(cgraph_verilog_crc(stdout, 8), "crc");
  CGRAPH_ASSERT(cgraph_verilog_tbench(stdout, 1000000), "tbench");
  CGRAPH_ASSERT(30 ==
                    cgraph_verilog_handshake_sampletime_min(10, 20, 3),
                "sampletime_min");
  CGRAPH_ASSERT(90 ==
                    cgraph_verilog_handshake_sampletime_max(10, 20, 3),
                "sampletime_max");
  CGRAPH_ASSERT(4 ==
                    cgraph_verilog_handshake_samplecycle_min(100.0, 50.0, 4),
                "samplecycle_min");
  CGRAPH_ASSERT(12 ==
                    cgraph_verilog_handshake_samplecycle_max(100.0, 50.0, 4),
                "samplecycle_max");
  CGRAPH_ASSERT(0 == cgraph_verilog_handshake_sampletime_min(0, 20, 3),
                "sampletime_min guard");
  CGRAPH_ASSERT(0 == cgraph_verilog_handshake_sampletime_max(10, 0, 3),
                "sampletime_max guard");
  CGRAPH_ASSERT(0 ==
                    cgraph_verilog_handshake_samplecycle_min(0.0, 50.0, 4),
                "samplecycle_min guard");
  CGRAPH_ASSERT(0 ==
                    cgraph_verilog_handshake_samplecycle_max(100.0, 50.0, 0),
                "samplecycle_max guard");
  CGRAPH_ASSERT(!cgraph_verilog_fsm(NULL, "", 2), "fsm null");
  CGRAPH_ASSERT(!cgraph_verilog_fsm_gray(NULL, "", 2), "fsm_gray null");
  CGRAPH_ASSERT(!cgraph_verilog_clkgen_even(NULL, 2), "clkgen_even null");
  CGRAPH_ASSERT(!cgraph_verilog_clkgen_odd(NULL, 2), "clkgen_odd null");
  CGRAPH_ASSERT(!cgraph_verilog_clkgen(NULL, 2), "clkgen null");
  CGRAPH_ASSERT(!cgraph_verilog_sync(NULL, 2), "sync null");
  CGRAPH_ASSERT(!cgraph_verilog_filter(NULL, 2), "filter null");
  CGRAPH_ASSERT(!cgraph_verilog_simple(NULL, 2), "simple null");
  CGRAPH_ASSERT(!cgraph_verilog_edgedect(NULL), "edgedect null");
  CGRAPH_ASSERT(!cgraph_verilog_fifo(NULL, 8, 16), "fifo null");
  CGRAPH_ASSERT(!cgraph_verilog_shift(NULL, 8), "shift null");
  CGRAPH_ASSERT(!cgraph_verilog_crc(NULL, 8), "crc null");
  CGRAPH_ASSERT(!cgraph_verilog_tbench(NULL, 1000000), "tbench null");

  return CGRAPH_ASSERT_SUMMARY();
}
