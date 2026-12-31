/**
 * @file cgraph_cmdarg.h
 * @brief the apis of the command line arguments
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_CMDARG_H__
#define __CGRAPH_CMDARG_H__

#ifdef __cplusplus
extern "C" {
#endif

/** used to clear common-defined macro variables, except included only */
#ifndef __CGRAPH_MACRO_CFLAG__
#define __CGRAPH_MACRO_CFLAG__
#endif

#include "cgraph_string.h"

/**
 * @struct cgraph_cmdarg_t
 * @brief the object of command line argument
 */
typedef struct {
  cgraph_size_t argc, size;
  cgraph_char_t *name;
  cgraph_char_t **argv;
  cgraph_char_t *data;
} cgraph_cmdarg_t;

#define CMDARG_ISEMPTY(x) ((NULL == (x)) || (0 >= (x)->argc))
#define CMDARG_HASDATA(x) ((NULL != (x)) || (0 < (x)->argc))

/**
 * @brief Allocate and copy the command-line argument structure
 */
extern cgraph_cmdarg_t *cgraph_cmdarg_calloc(int argc, char *argv[]);
/**
 * @brief Release the command-line argument structure
 */
extern void cgraph_cmdarg_free(cgraph_cmdarg_t *cthis);

/**
 * @brief Return the program name
 */
extern cgraph_char_t *cgraph_cmdarg_nam(const cgraph_cmdarg_t *cthis);
/**
 * @brief Return the program name length
 */
extern cgraph_size_t cgraph_cmdarg_namlen(const cgraph_cmdarg_t *cthis);
/**
 * @brief Check whether an argument equals the given string
 */
extern cgraph_bool_t cgraph_cmdarg_isarg(const cgraph_cmdarg_t *cthis,
                                         const cgraph_char_t *arg);
/**
 * @brief Return the index of the first matching argument, or -1
 */
extern cgraph_size_t cgraph_cmdarg_argnum(const cgraph_cmdarg_t *cthis,
                                          const cgraph_char_t *arg);
/**
 * @brief Return the argument string at the given index
 */
extern cgraph_char_t *cgraph_cmdarg_argnam(const cgraph_cmdarg_t *cthis,
                                           const cgraph_size_t argnum);
/**
 * @brief Return the length of the argument at the given index
 */
extern cgraph_size_t cgraph_cmdarg_arglen(const cgraph_cmdarg_t *cthis,
                                          const cgraph_size_t argnum);
/**
 * @brief Print the program name and arguments to a file stream
 */
extern cgraph_size_t cgraph_cmdarg_fprintln(FILE *fp,
                                            const cgraph_cmdarg_t *cthis);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_CMDARG_H__ */
