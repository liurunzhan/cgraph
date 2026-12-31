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

  return CGRAPH_ASSERT_SUMMARY();
}
