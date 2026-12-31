#include "cgraph_base.h"
#include "cgraph_object.h"

/** object cgraph_matrix3d_t header */
#include "cgraph_matrix3d.h"

/** template module */
#include "template_matrix3d.ct"

/**
 * @brief Compare two values for equality for cgraph_matrix3d_t
 */
cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_type_t type;
  cgraph_size_t len;
  if ((NULL == x) && (NULL == y)) {
    return CGRAPH_TRUE;
  }
  if ((NULL == x) || (NULL == y)) {
    return flag;
  }

  type = CGRAPH_DTYPE_TYPE(x);
  len = x->len;
  if (!((type == CGRAPH_DTYPE_TYPE(y)) && (len == y->len))) {
    return flag;
  }
  OBJECT(type, cmp)
  (x->data, y->data, &flag, len, OBJECT(type, eq));

  return flag;
}
