#include <string.h>
#include <stdio.h>

#include "cgraph.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("cgraph");
  cgraph_char_t *data = " abc[20] | _abc123", *name = &data[1];
  cgraph_int_t old[10], new[20], old_base = 10, new_base = 16;
  cgraph_size_t new_len = 20, len, cnt = 0, i;
  cgraph_char_t *cstr = "hello world world world wordl", *str1 = "world";
  cgraph_char_t *cpath = "/home/user/data.tar.gz.tarx.gz.tar.tar.gz";
  cgraph_char_t *csuffix = "tar.gz";
  cgraph_size_t *next = (cgraph_size_t *)cgraph_calloc(
      cgraph_strlen(str1) * sizeof(cgraph_size_t));
  cgraph_cmdarg_t *cmdarg = cgraph_cmdarg_calloc(argc, argv);
  cgraph_uint32_t first, second;
  cgraph_bool_t isbigendian = CGRAPH_FALSE;
  cgraph_char_t *os = NULL, *psep = NULL, *lend = NULL;

  CGRAPH_ASSERT(cgraph_math_crc(8, 0xFF, 0x55, 0x07) == 0x5F, "crc");
  CGRAPH_ASSERT(0 < cgraph_file_fprintfln(stdout, "hello world"),
                "fprintfln");
  CGRAPH_ASSERT(3 == cgraph_math_namlen(name, cgraph_strlen(name), NULL),
                "namlen");
  old[0] = 1;
  old[1] = 1;
  old[2] = 2;
  len = cgraph_math_chbase(old, 3, old_base, new, new_len, new_base);
  CGRAPH_ASSERT(2 == len && 7 == new[1] && 0 == new[0], "chbase");
  if (NULL != next) {
    cgraph_math_kmpnext(str1, next, cgraph_strlen(str1));
    CGRAPH_ASSERT(3 == cgraph_math_kmpcnt(cstr, cgraph_strlen(cstr), str1, next,
                  cgraph_strlen(str1)),
                  "kmpcnt");
    cgraph_free(next);
  } else {
    CGRAPH_ASSERT(CGRAPH_FALSE, "kmp buffer allocation");
  }
  CGRAPH_ASSERT(cgraph_file_issuffix(cpath, csuffix), "issuffix");
  cgraph_file_os(&os, &psep, &lend, &isbigendian);
  CGRAPH_ASSERT((NULL != os) && (NULL != psep) && (NULL != lend), "file_os");
  CGRAPH_ASSERT(299 == cgraph_math_rdeccnt(987, 1), "rdeccnt");
  for (i = 0; i <= 987; i++) {
    cnt += cgraph_math_deccnt((cgraph_int_t)i, 1);
  }
  CGRAPH_ASSERT(299 == cnt, "deccnt sum");
  CGRAPH_ASSERT(1 == cgraph_math_gcd(31, 256), "gcd");
  CGRAPH_ASSERT(32 == cgraph_math_gcd(32, 256), "gcd power");
  CGRAPH_ASSERT(256 == cgraph_math_lcm(32, 256), "lcm");

  cgraph_rand32_init(cgraph_rand32_mt19937);
  cgraph_rand32_srand(12345);
  cgraph_rand32_mt19937_init();
  first = cgraph_rand32_rand();
  cgraph_rand32_srand(12345);
  cgraph_rand32_mt19937_init();
  second = cgraph_rand32_rand();
  CGRAPH_ASSERT(first == second, "mt19937 deterministic");
  CGRAPH_ASSERT(12345 == cgraph_rand32_seed(), "rand seed");

  CGRAPH_ASSERT(NULL != cmdarg, "cmdarg_calloc");
  if (NULL != cmdarg) {
    cgraph_cmdarg_free(cmdarg);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
