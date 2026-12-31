#include "cgraph_memory.h"

/** object cgraph_snode_t header */
#include "cgraph_snode.h"

/**
 * @brief Allocate a zero-initialized object (singly-linked node)
 */
cgraph_snode1_t *cgraph_snode1_calloc(void) {
  return cgraph_calloc(sizeof(cgraph_snode1_t));
}

/**
 * @brief Initialize the object from another object (singly-linked node)
 */
cgraph_snode1_t *cgraph_snode1_init(cgraph_snode1_t *cthis, cgraph_snode1_t *p1,
                                    void *data) {
  if (NULL == cthis) {
    return cthis;
  }
  if (NULL != p1) {
    cthis->p1 = p1;
  }
  if (NULL == data) {
    return cthis;
  }
  cthis->data = data;

  return cthis;
}

/**
 * @brief Release the object and its resources (singly-linked node)
 */
void cgraph_snode1_free(cgraph_snode1_t *cthis) {
  if (NULL == cthis) {
    return;
  }
  cgraph_free(cthis);
}

/**
 * @brief Return a pointer to the underlying data (singly-linked node)
 */
__INLINE__ void *cgraph_snode1_data(const cgraph_snode1_t *cthis) {
  return NULL != cthis ? cthis->data : NULL;
}

/**
 * @brief Return the first successor node
 */
__INLINE__ cgraph_snode1_t *cgraph_snode1_p1(const cgraph_snode1_t *cthis) {
  return NULL != cthis ? cthis->p1 : NULL;
}

/**
 * @brief Allocate a zero-initialized object (doubly-linked node)
 */
cgraph_snode2_t *cgraph_snode2_calloc(void) {
  return cgraph_calloc(sizeof(cgraph_snode2_t));
}

/**
 * @brief Initialize the object from another object (doubly-linked node)
 */
cgraph_snode2_t *cgraph_snode2_init(cgraph_snode2_t *cthis, cgraph_snode2_t *p1,
                                    cgraph_snode2_t *p2, void *data) {
  if (NULL == cthis) {
    return cthis;
  }
  if (NULL != p1) {
    cthis->p1 = p1;
  }
  if (NULL != p2) {
    cthis->p2 = p2;
  }
  if (NULL == data) {
    return cthis;
  }
  cthis->data = data;

  return cthis;
}

/**
 * @brief Release the object and its resources (doubly-linked node)
 */
void cgraph_snode2_free(cgraph_snode2_t *cthis) {
  if (NULL == cthis) {
    return;
  }
  cgraph_free(cthis);
}

/**
 * @brief Return a pointer to the underlying data (doubly-linked node)
 */
__INLINE__ void *cgraph_snode2_data(const cgraph_snode2_t *cthis) {
  return NULL != cthis ? cthis->data : NULL;
}

/**
 * @brief Return the first successor node
 */
__INLINE__ cgraph_snode2_t *cgraph_snode2_p1(const cgraph_snode2_t *cthis) {
  return NULL != cthis ? cthis->p1 : NULL;
}

/**
 * @brief Return the second successor node
 */
__INLINE__ cgraph_snode2_t *cgraph_snode2_p2(const cgraph_snode2_t *cthis) {
  return NULL != cthis ? cthis->p2 : NULL;
}
