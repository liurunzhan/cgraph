/**
 * @file cgraph_assert.h
 * @brief lightweight assertion helpers for test programs
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2026-12-27
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_ASSERT_H__
#define __CGRAPH_ASSERT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>

#include "cgraph_config.h"

/**
 * @brief name of the running test and number of failed assertions
 *
 * The header is included by one standalone test program per translation unit.
 * Keeping the state static lets every test use the same assertion interface
 * without adding a library-wide dependency to the production build.
 */
static cgraph_size_t cgraph_assert_failures = 0;
static const cgraph_char_t *cgraph_assert_name = "";

/**
 * @brief initialize the test name and reset the failure counter
 */
#define CGRAPH_ASSERT_BEGIN(name)                                              \
  do {                                                                         \
    cgraph_assert_name = (name);                                               \
    cgraph_assert_failures = 0;                                                \
  } while (0)

/**
 * @brief record a failed assertion with a fixed message
 */
#define CGRAPH_ASSERT(cond, msg)                                               \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "%s: check failed: %s (line %d)\n",                     \
              cgraph_assert_name, (msg), __LINE__);                            \
      cgraph_assert_failures++;                                                \
    }                                                                          \
  } while (0)

/**
 * @brief record a failed assertion with a printf-style diagnostic
 */
#define CGRAPH_ASSERT_FMT(cond, ...)                                           \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "%s: check failed (line %d): ", cgraph_assert_name,     \
              __LINE__);                                                       \
      fprintf(stderr, __VA_ARGS__);                                            \
      fputc('\n', stderr);                                                     \
      cgraph_assert_failures++;                                                \
    }                                                                          \
  } while (0)

/**
 * @brief whether all assertions in the current test passed
 */
#define CGRAPH_ASSERT_PASSED() (0 == cgraph_assert_failures)

/**
 * @brief process-style result of the current test
 */
#define CGRAPH_ASSERT_RESULT() (CGRAPH_ASSERT_PASSED() ? 0 : 1)

/**
 * @brief print the success summary and return the process-style result
 */
#define CGRAPH_ASSERT_SUMMARY()                                                \
  (CGRAPH_ASSERT_PASSED() ? (printf("%s passed\n", cgraph_assert_name), 0)     \
                          : 1)

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_ASSERT_H__ */
