#include <string.h>
#include <stdio.h>
#include <math.h>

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
  cgraph_char_t pathbuf[64], namebuf[64], suffixbuf[32], joinbuf[128];
  cgraph_int_t primes[20], flags[20];
  cgraph_size_t nprimes;
  cgraph_size_t *next = (cgraph_size_t *)cgraph_calloc(
      cgraph_strlen(str1) * sizeof(cgraph_size_t));
  cgraph_cmdarg_t *cmdarg = cgraph_cmdarg_calloc(argc, argv);
  char *fake_argv[] = {"prog", "one", "two"};
  cgraph_cmdarg_t *fake_cmdarg;
  cgraph_uint32_t first, second;
  cgraph_uint64_t first64, second64;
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
  CGRAPH_ASSERT(cgraph_file_issuffix(cpath, ".gz"), "issuffix dot");
  CGRAPH_ASSERT(cgraph_file_issuffix(cpath, "gz"), "issuffix bare");
  CGRAPH_ASSERT(!cgraph_file_issuffix(cpath, "z"), "issuffix partial");
  CGRAPH_ASSERT(!cgraph_file_issuffix(cpath, "xyz"), "issuffix missing");
  CGRAPH_ASSERT(cgraph_file_startswith(cpath, "/home"), "startswith");
  CGRAPH_ASSERT(!cgraph_file_startswith(cpath, "home"), "startswith false");
  CGRAPH_ASSERT(cgraph_file_endswith(cpath, "gz"), "endswith");
  CGRAPH_ASSERT(!cgraph_file_endswith(cpath, "fz"), "endswith false");
  CGRAPH_ASSERT(0 == strcmp(cgraph_file_path(pathbuf, sizeof(pathbuf), cpath),
                            "/home/user"),
                "file path");
  CGRAPH_ASSERT(0 == strcmp(cgraph_file_name(namebuf, sizeof(namebuf), cpath),
                            "data.tar.gz.tarx.gz.tar.tar.gz"),
                "file name");
  CGRAPH_ASSERT(0 == strcmp(cgraph_file_suffix(suffixbuf,
                                               sizeof(suffixbuf), cpath),
                            ".gz"),
                "file suffix");
  strcpy(joinbuf, "root");
  CGRAPH_ASSERT(cgraph_file_joinpath(joinbuf, sizeof(joinbuf), "sub",
                                     "file.txt",
                                     (cgraph_char_t *)NULL) == joinbuf &&
                0 == strcmp(joinbuf, "root/sub/file.txt"),
                "joinpath");
  strcpy(joinbuf, "root/");
  CGRAPH_ASSERT(cgraph_file_joinpath(joinbuf, sizeof(joinbuf), "sub",
                                     (cgraph_char_t *)NULL) == joinbuf &&
                0 == strcmp(joinbuf, "root/sub"),
                "joinpath trailing separator");
  CGRAPH_ASSERT(!cgraph_file_ispath(NULL), "ispath null");
  CGRAPH_ASSERT(!cgraph_file_isfile(NULL), "isfile null");
  CGRAPH_ASSERT(!cgraph_file_isdir(NULL), "isdir null");
  CGRAPH_ASSERT(!cgraph_file_isrfile(NULL), "isrfile null");
  CGRAPH_ASSERT(cgraph_file_ispath(".") && cgraph_file_isdir("."),
                "current directory");
  cgraph_file_os(&os, &psep, &lend, &isbigendian);
  CGRAPH_ASSERT((NULL != os) && (NULL != psep) && (NULL != lend), "file_os");
  CGRAPH_ASSERT(NULL != cgraph_file_psplit(), "psplit");
  CGRAPH_ASSERT(NULL != cgraph_file_lend(), "lend");
  CGRAPH_ASSERT(299 == cgraph_math_rdeccnt(987, 1), "rdeccnt");
  for (i = 0; i <= 987; i++) {
    cnt += cgraph_math_deccnt((cgraph_int_t)i, 1);
  }
  CGRAPH_ASSERT(299 == cnt, "deccnt sum");
  CGRAPH_ASSERT(1 == cgraph_math_gcd(31, 256), "gcd");
  CGRAPH_ASSERT(32 == cgraph_math_gcd(32, 256), "gcd power");
  CGRAPH_ASSERT(256 == cgraph_math_lcm(32, 256), "lcm");
  CGRAPH_ASSERT(6 == cgraph_math_gcd(48, 18), "gcd composite");
  CGRAPH_ASSERT(12 == cgraph_math_lcm(4, 6), "lcm composite");
  CGRAPH_ASSERT((0 == cgraph_math_mod2(4)) && (1 == cgraph_math_mod2(5)),
                "mod2");
  CGRAPH_ASSERT((1 == cgraph_math_mod3(7)) && (0 == cgraph_math_mod3(9)),
                "mod3");
  CGRAPH_ASSERT(cgraph_math_isprime(2) && cgraph_math_isprime(13),
                "isprime true");
  CGRAPH_ASSERT(!cgraph_math_isprime(0) && !cgraph_math_isprime(1) &&
                    !cgraph_math_isprime(9),
                "isprime false");
  nprimes = cgraph_math_primes(20, primes, flags);
  CGRAPH_ASSERT(8 == nprimes, "primes count");
  if (8 == nprimes) {
    CGRAPH_ASSERT((2 == primes[0]) && (3 == primes[1]) &&
                      (5 == primes[2]) && (7 == primes[3]) &&
                      (11 == primes[4]) && (13 == primes[5]) &&
                      (17 == primes[6]) && (19 == primes[7]),
                  "primes values");
  }
  CGRAPH_ASSERT(cgraph_math_ispow2i(1) && cgraph_math_ispow2i(8) &&
                    !cgraph_math_ispow2i(0) && !cgraph_math_ispow2i(3),
                "ispow2i");
  CGRAPH_ASSERT((1 == cgraph_math_pow2i(0)) && (8 == cgraph_math_pow2i(3)),
                "pow2i");
  CGRAPH_ASSERT(3 == cgraph_math_log2i(8), "log2i");
  CGRAPH_ASSERT((1 == cgraph_math_mod2i(5)) && (0 == cgraph_math_mod2i(4)),
                "mod2i");
  CGRAPH_ASSERT(1 == cgraph_math_rmod2i(13, 2), "rmod2i");
  CGRAPH_ASSERT(cgraph_math_gray2bin(cgraph_math_bin2gray(7)) == 7,
                "gray roundtrip");
  CGRAPH_ASSERT(cgraph_math_int2bcd(123) == 0x123, "int2bcd");
  CGRAPH_ASSERT(123 == cgraph_math_bcd2int(0x123), "bcd2int");
  CGRAPH_ASSERT(16 == cgraph_math_ceili_pow2(9), "ceili_pow2");
  CGRAPH_ASSERT((3 == cgraph_math_ceili(7, 3)) &&
                (2 == cgraph_math_floori(7, 3)),
                "ceili/floori");
  CGRAPH_ASSERT((1024 == cgraph_math_powi(2, 10)) &&
                (24 == cgraph_math_powi_modi(2, 10, 1000)),
                "powi");
  CGRAPH_ASSERT(5535 == cgraph_math_muli(123, 45), "muli");
  CGRAPH_ASSERT(cgraph_math_iscollatz(27, 0) && cgraph_math_iscollatz(1, 0) &&
                    !cgraph_math_iscollatz(0, 0),
                "collatz");
  CGRAPH_ASSERT(fabs(cgraph_math_agl2rad(180.0) -
                     3.14159265358979323846) < 1e-9,
                "agl2rad");
  CGRAPH_ASSERT(fabs(cgraph_math_rad2agl(cgraph_math_agl2rad(90.0)) - 90.0) <
                    1e-9,
                "rad2agl");
  CGRAPH_ASSERT((fabs(cgraph_math_log2(8.0) - 3.0) < 1e-9) &&
                (2.0 == cgraph_math_ceil(1.2)) &&
                (1.0 == cgraph_math_floor(1.8)),
                "float math helpers");
  CGRAPH_ASSERT((1 == cgraph_math_rotr(1, 2)) &&
                (2 == cgraph_math_rotl(1, 1)) &&
                (4 == cgraph_math_abitlen(8)),
                "bit math helpers");

  cgraph_rand32_init(cgraph_rand32_mt19937);
  cgraph_rand32_srand(12345);
  cgraph_rand32_mt19937_init();
  first = cgraph_rand32_rand();
  cgraph_rand32_srand(12345);
  cgraph_rand32_mt19937_init();
  second = cgraph_rand32_rand();
  CGRAPH_ASSERT(first == second, "mt19937 deterministic");
  CGRAPH_ASSERT(12345 == cgraph_rand32_seed(), "rand seed");
  for (i = 0; i < 32; i++) {
    cgraph_uint32_t value = cgraph_rand32_uniform(10, 20);
    CGRAPH_ASSERT((10 <= value) && (20 > value), "rand32 uniform");
  }
  CGRAPH_ASSERT((0 == cgraph_rand_bool()) || (1 == cgraph_rand_bool()),
                "rand bool");
  CGRAPH_ASSERT(cgraph_rand_logic() <= CGRAPH_LOGIC_MAX, "rand logic");
  CGRAPH_ASSERT(cgraph_rand_size(10) < 10, "rand size");
  cgraph_rand64_init(cgraph_rand64_xorshift);
  cgraph_rand64_srand(12345);
  CGRAPH_ASSERT(12345 == cgraph_rand64_seed(), "rand64 seed");
  first64 = cgraph_rand64_rand();
  cgraph_rand64_srand(12345);
  second64 = cgraph_rand64_rand();
  CGRAPH_ASSERT(first64 == second64, "rand64 deterministic");
  for (i = 0; i < 32; i++) {
    cgraph_uint64_t value = cgraph_rand64_uniform(5, 10);
    CGRAPH_ASSERT((5 <= value) && (10 > value), "rand64 uniform");
  }

  CGRAPH_ASSERT(NULL != cmdarg, "cmdarg_calloc");
  if (NULL != cmdarg) {
    cgraph_cmdarg_free(cmdarg);
  }
  fake_cmdarg = cgraph_cmdarg_calloc(3, fake_argv);
  CGRAPH_ASSERT(NULL != fake_cmdarg, "cmdarg fake calloc");
  if (NULL != fake_cmdarg) {
    CGRAPH_ASSERT(0 == strcmp(cgraph_cmdarg_nam(fake_cmdarg), "prog"),
                  "cmdarg name");
    CGRAPH_ASSERT(cgraph_cmdarg_isarg(fake_cmdarg, "one") &&
                      cgraph_cmdarg_isarg(fake_cmdarg, "two") &&
                      !cgraph_cmdarg_isarg(fake_cmdarg, "three"),
                  "cmdarg isarg");
    CGRAPH_ASSERT(1 == cgraph_cmdarg_argnum(fake_cmdarg, "two"),
                  "cmdarg argnum");
    CGRAPH_ASSERT(0 == strcmp(cgraph_cmdarg_argnam(fake_cmdarg, 0), "one") &&
                      (3 == cgraph_cmdarg_arglen(fake_cmdarg, 0)) &&
                      (NULL == cgraph_cmdarg_argnam(fake_cmdarg, 2)),
                  "cmdarg accessors");
    cgraph_cmdarg_free(fake_cmdarg);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
