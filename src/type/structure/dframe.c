#include "cgraph_base.h"
#include "cgraph_object.h"

/** object cgraph_dframe_t header */
#include "cgraph_dframe.h"

/** template module */
#include "template_struct.ct"

/**
 * @brief Compare two values for equality for cgraph_dframe_t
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
  if ((type == CGRAPH_DTYPE_TYPE(y)) && (len == y->len)) {
  }

  return flag;
}
