#include "cgraph_base.h"
#include "cgraph_m3object.h"

/** object cgraph_spamat3d_t header */
#include "cgraph_spamat3d.h"

/** template module */
#include "template_matrix3d.ct"

/**
 * @brief Compare two values for equality for cgraph_spamat3d_t
 */
cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != x) && (NULL != y) &&
      (CGRAPH_DTYPE_TYPE(x) == CGRAPH_DTYPE_TYPE(y)) &&
      (x->len == y->len)) {
    OBJECT(CGRAPH_DTYPE_TYPE(x), cmp)
    (x->data, y->data, &flag, x->len, OBJECT(CGRAPH_DTYPE_TYPE(x), eq));
  } else if ((NULL == x) && (NULL == y)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}
