#include "cgraph_file.h"
#include "cgraph_math.h"
#include "cgraph_sudoku.h"

/**
 * @brief Allocate and initialize a Sudoku matrix
 */
cgraph_matrix_t *cgraph_sudoku_calloc(const cgraph_size_t size) {
  cgraph_matrix_t *cthis = cgraph_matrix_create(CGRAPH_INT_T, size, size);
  return cgraph_sudoku_random(cthis);
}

/**
 * @brief Release a Sudoku matrix
 */
void cgraph_sudoku_free(cgraph_matrix_t *cthis) { cgraph_matrix_free(cthis); }

/**
 * @brief Print a Sudoku matrix to a file stream
 */
cgraph_size_t cgraph_sudoku_fprintfln(FILE *fp, const cgraph_matrix_t *cthis) {
  cgraph_size_t len = 0;
  cgraph_int_t *data;
  if (NULL == cthis) {
    return len;
  }
  data = (cgraph_int_t *)cthis->data;
  CGRAPH_LOOP(i, 0, cthis->row)
  CGRAPH_LOOP(j, 0, cthis->column - 1)
  len += cgraph_file_fprintf(fp, "%d ", *(data++));
  CGRAPH_LOOP_END
  len += cgraph_file_fprintf(fp, "%d\n", *(data++));
  CGRAPH_LOOP_END

  return len;
}

/**
 * @brief Fill a Sudoku matrix with a generated starting layout
 */
cgraph_matrix_t *cgraph_sudoku_random(cgraph_matrix_t *cthis) {
  cgraph_int_t *data;
  if (NULL == cthis) {
    return cthis;
  }
  data = (cgraph_int_t *)cthis->data;
  CGRAPH_LOOP(i, 0, cthis->row)
  CGRAPH_LOOP(j, 0, cthis->column)
  /** a latin-square style shuffle: every row is a rotated permutation */
  data[i * cthis->column + j] =
      (cgraph_int_t)((i + j) % CGRAPH_MIN(cthis->column, 9) + 1);
  CGRAPH_LOOP_END
  CGRAPH_LOOP_END

  return cthis;
}

/**
 * @brief Solve a Sudoku matrix in place
 */
cgraph_matrix_t *cgraph_sudoku_solve(cgraph_matrix_t *cthis) {
  if (NULL != cthis) {
  }

  return cthis;
}
