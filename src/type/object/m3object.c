#include "cgraph_object_base.h"

/** object cgraph_m3object_t header */
#include "cgraph_m3object.h"

/** template module */
#include "template_object.ct"

/**
 * @brief Return the first matrix index for cgraph_m3object_t
 */
__INLINE__ cgraph_size_t FUNCTION(NAME, index_i)(const TYPE *cthis) {
  return CGRAPH_MATRIX3D_INDEX_I(cthis);
}

/**
 * @brief Return the second matrix index for cgraph_m3object_t
 */
__INLINE__ cgraph_size_t FUNCTION(NAME, index_j)(const TYPE *cthis) {
  return CGRAPH_MATRIX3D_INDEX_J(cthis);
}

/**
 * @brief Return the third matrix index for cgraph_m3object_t
 */
__INLINE__ cgraph_size_t FUNCTION(NAME, index_k)(const TYPE *cthis) {
  return CGRAPH_MATRIX3D_INDEX_K(cthis);
}
