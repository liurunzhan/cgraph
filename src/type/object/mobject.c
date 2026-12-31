#include "cgraph_object_base.h"

/** object cgraph_mobject_t header */
#include "cgraph_mobject.h"

/** template module */
#include "template_object.ct"

/**
 * @brief Return the number of matrix rows for cgraph_mobject_t
 */
__INLINE__ cgraph_size_t FUNCTION(NAME, row)(const TYPE *cthis) {
  return CGRAPH_MATRIX_ROW(cthis);
}

/**
 * @brief Return the number of matrix columns for cgraph_mobject_t
 */
__INLINE__ cgraph_size_t FUNCTION(NAME, column)(const TYPE *cthis) {
  return CGRAPH_MATRIX_COLUMN(cthis);
}
