#include <stdio.h>

#include "cgraph.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("game");
  cgraph_matrix_t *sudoku = cgraph_sudoku_calloc(9);
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(NULL != sudoku, "sudoku_calloc");
  if (NULL != sudoku) {
    CGRAPH_ASSERT((9 == sudoku->row) && (9 == sudoku->column) &&
                  (81 == sudoku->len),
                  "sudoku metadata");
    CGRAPH_ASSERT(0 < cgraph_sudoku_fprintfln(stdout, sudoku),
                  "sudoku print");
    cgraph_sudoku_free(sudoku);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
