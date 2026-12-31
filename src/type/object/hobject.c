#include "cgraph_object_base.h"

/** object cgraph_hobject_t header */
#include "cgraph_hobject.h"

/** template module */
#include "template_object.ct"

/**
 * @brief Return the key type for cgraph_hobject_t
 */
__INLINE__ cgraph_type_t FUNCTION(NAME, ktype)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_KTYPE(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check the key access flag for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iskaccess)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_KACCESS(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the key is constant for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iskconst)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_KCONST(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether key hashing is enabled for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iskhash)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_KHASH(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Enable key access for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setkaccess)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KACCESS(cthis) = CGRAPH_TRUE;
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Disable key access for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetkaccess)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KACCESS(cthis) = CGRAPH_FALSE;
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_FALSE;

  return cthis;
}

/**
 * @brief Mark the key as constant for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setkconst)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KACCESS(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Clear the key constant flag for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetkconst)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KACCESS(cthis) = CGRAPH_FALSE;

  return cthis;
}

/**
 * @brief Enable key hashing for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setkhash)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KHASH(cthis) = CGRAPH_TRUE;
  CGRAPH_DTYPE_VHASH(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Disable key hashing for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetkhash)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_KHASH(cthis) = CGRAPH_FALSE;
  CGRAPH_DTYPE_VHASH(cthis) = CGRAPH_FALSE;

  return cthis;
}

/**
 * @brief Return the value type for cgraph_hobject_t
 */
__INLINE__ cgraph_type_t FUNCTION(NAME, vtype)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_VTYPE(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check the value access flag for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isvaccess)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_VACCESS(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is constant for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isvconst)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_VCONST(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Check whether value hashing is enabled for cgraph_hobject_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isvhash)(const TYPE *cthis) {
  return (NULL != cthis) ? CGRAPH_DTYPE_VHASH(cthis) : CGRAPH_FALSE;
}

/**
 * @brief Enable value access for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setvaccess)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Disable value access for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetvaccess)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_FALSE;

  return cthis;
}

/**
 * @brief Mark the value as constant for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setvconst)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Clear the value constant flag for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetvconst)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VACCESS(cthis) = CGRAPH_FALSE;

  return cthis;
}

/**
 * @brief Enable value hashing for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, setvhash)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VHASH(cthis) = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Disable value hashing for cgraph_hobject_t
 */
__INLINE__ TYPE *FUNCTION(NAME, unsetvhash)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DTYPE_VHASH(cthis) = CGRAPH_FALSE;

  return cthis;
}
