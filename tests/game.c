#include <stdio.h>

#include "cgraph.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("game");
  cgraph_matrix_t *sudoku = cgraph_sudoku_calloc(9);
  cgraph_matrix_t *small;
  cgraph_int_t *data;
  cgraph_bool_t layout_ok = CGRAPH_TRUE;
  cgraph_size_t i, j;
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(NULL == cgraph_sudoku_calloc(0), "sudoku zero size");
  CGRAPH_ASSERT(NULL == cgraph_sudoku_solve(NULL), "sudoku solve null");
  CGRAPH_ASSERT(0 == cgraph_sudoku_fprintfln(NULL, NULL),
                "sudoku print null matrix");
  CGRAPH_ASSERT(NULL != sudoku, "sudoku_calloc");
  if (NULL != sudoku) {
    CGRAPH_ASSERT((9 == sudoku->row) && (9 == sudoku->column) &&
                  (81 == sudoku->len),
                  "sudoku metadata");
    CGRAPH_ASSERT(0 < cgraph_sudoku_fprintfln(stdout, sudoku),
                  "sudoku print");
    data = (cgraph_int_t *)sudoku->data;
    CGRAPH_ASSERT(1 == data[0] && 2 == data[1] && 9 == data[8],
                  "sudoku first row");
    CGRAPH_ASSERT(2 == data[9] && 3 == data[10] && 8 == data[80],
                  "sudoku shifted rows");
    for (i = 0; i < sudoku->row; i++) {
      for (j = 0; j < sudoku->column; j++) {
        if (data[i * sudoku->column + j] !=
            (cgraph_int_t)((i + j) % 9 + 1)) {
          layout_ok = CGRAPH_FALSE;
        }
      }
    }
    CGRAPH_ASSERT(layout_ok, "sudoku layout pattern");
    CGRAPH_ASSERT(cgraph_sudoku_random(sudoku) == sudoku,
                  "sudoku random repeatable");
    CGRAPH_ASSERT(cgraph_sudoku_solve(sudoku) == sudoku,
                  "sudoku solve pointer");
    cgraph_sudoku_free(sudoku);
  }
  small = cgraph_sudoku_calloc(4);
  CGRAPH_ASSERT(NULL != small, "sudoku small calloc");
  if (NULL != small) {
    CGRAPH_ASSERT((4 == small->row) && (4 == small->column) &&
                      (16 == small->len),
                  "sudoku small metadata");
    data = (cgraph_int_t *)small->data;
    CGRAPH_ASSERT(1 == data[0] && 3 == data[5] && 3 == data[15],
                  "sudoku small layout");
    cgraph_sudoku_free(small);
  }
  cgraph_sudoku_free(NULL);

  return CGRAPH_ASSERT_SUMMARY();
}
