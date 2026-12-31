/**
 * @file cgraph_sudoku.h
 * @brief the apis of Game sudoku
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_SUDOKU_H__
#define __CGRAPH_SUDOKU_H__

#ifdef __cplusplus
extern "C" {
#endif

/** used to clear common-defined macro variables, except included only */
#ifndef __CGRAPH_MACRO_CFLAG__
#define __CGRAPH_MACRO_CFLAG__
#endif

#include "cgraph_matrix.h"

/**
 * @brief Allocate and initialize a Sudoku matrix
 */
extern cgraph_matrix_t *cgraph_sudoku_calloc(const cgraph_size_t size);
/**
 * @brief Release a Sudoku matrix
 */
extern void cgraph_sudoku_free(cgraph_matrix_t *cthis);
/**
 * @brief Print a Sudoku matrix to a file stream
 */
extern cgraph_size_t cgraph_sudoku_fprintfln(FILE *fp,
                                             const cgraph_matrix_t *cthis);
/**
 * @brief Fill a Sudoku matrix with a generated starting layout
 */
extern cgraph_matrix_t *cgraph_sudoku_random(cgraph_matrix_t *cthis);
/**
 * @brief Solve a Sudoku matrix in place
 */
extern cgraph_matrix_t *cgraph_sudoku_solve(cgraph_matrix_t *cthis);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_SUDOKU_H__ */
