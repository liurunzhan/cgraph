#include "cgraph_object_base.h"

/** object cgraph_gobject_t header */
#include "cgraph_gobject.h"

/** template module */
#include "template_object.ct"

/**
 * @brief Check whether graph keys are integer identifiers for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, keyisid)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GKEYISID(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the graph is directed for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, directed)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GDIRECTED(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the graph is weighted for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, weighted)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GWEIGHTED(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the graph allows multiple edges for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, multiple)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GMULTIPLE(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the graph is a hypergraph for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, hyper)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GHYPER(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the graph is dynamic for cgraph_gobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, dynamic)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_GTYPE_GDYNAMIC(cthis) : CGRAPH_FALSE;
}
