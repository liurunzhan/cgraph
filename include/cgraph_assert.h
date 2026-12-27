/**
 * @file cgraph_assert.h
 * @brief lightweight assertion helpers for test programs
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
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

/** number of live allocations made through cgraph_calloc */
extern cgraph_size_t cgraph_memory_count(void);

/**
 * @brief name of the running test and number of failed assertions
 *
 * The header is included by one standalone test program per translation unit.
 * Keeping the state static lets every test use the same assertion interface
 * without adding a library-wide dependency to the production build.
 */
static cgraph_size_t cgraph_assert_failures = 0;
static const cgraph_char_t *cgraph_assert_name = "";
/** live allocations recorded when the test started */
static cgraph_size_t cgraph_assert_mem_base = 0;
/** live allocations recorded by CGRAPH_ASSERT_BEGIN; the final check must
 *  return to this level after every object is released */
static cgraph_size_t cgraph_assert_mem_begin = 0;

/**
 * @brief initialize the test name, reset the failure counter and record the
 *        allocation baseline for the leak check
 */
#define CGRAPH_ASSERT_BEGIN(name)                                              \
  do {                                                                         \
    cgraph_assert_name = (name);                                               \
    cgraph_assert_failures = 0;                                                \
    cgraph_assert_mem_base = cgraph_memory_count();                            \
    cgraph_assert_mem_begin = cgraph_assert_mem_base;                          \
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

/** reset the allocation baseline to the current live count; use it after
 *  creating the objects a test intentionally keeps alive, so that the
 *  following CGRAPH_ASSERT_MEMORY check points only catch fresh leaks */
#define CGRAPH_ASSERT_MEMBASE() (cgraph_assert_mem_base = cgraph_memory_count())

/**
 * @brief verify that no allocation leaks since CGRAPH_ASSERT_BEGIN; usable
 *        as an explicit check point inside a test
 */
#define CGRAPH_ASSERT_MEMORY()                                                 \
  do {                                                                         \
    cgraph_size_t __cnt = cgraph_memory_count();                               \
    if (__cnt != cgraph_assert_mem_base) {                                     \
      fprintf(stderr,                                                         \
              "%s: memory leak: %zu live allocation(s) at exit (line %d)\n", \
              cgraph_assert_name, (size_t)(__cnt - cgraph_assert_mem_base),   \
              __LINE__);                                                       \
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
 * @brief print the success summary and return the process-style result;
 *        the final leak check runs before the verdict
 */
#define CGRAPH_ASSERT_SUMMARY()                                                \
  ((cgraph_memory_count() != cgraph_assert_mem_begin)                          \
       ? (fprintf(stderr,                                                     \
                   "%s: memory leak: %zu live allocation(s) at exit (line %d)"\
                   "\n",                                                      \
                   cgraph_assert_name,                                         \
                   (size_t)(cgraph_memory_count() - cgraph_assert_mem_begin),  \
                   __LINE__),                                                  \
          cgraph_assert_failures++,                                            \
          (CGRAPH_ASSERT_PASSED() ? 0 : 1))                                    \
       : (CGRAPH_ASSERT_PASSED() ? (printf("%s passed\n", cgraph_assert_name), \
                                   0)                                          \
                                 : 1))

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_ASSERT_H__ */
