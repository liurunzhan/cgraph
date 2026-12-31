#include "cgraph_base.h"
#include "cgraph_object.h"

/** object cgraph_vector_t header */
#include "cgraph_vector.h"

/** template module */
#include "template_struct.ct"

/**
 * @brief Create a vector with the requested length
 */
TYPE *FUNCTION(NAME, create)(const cgraph_type_t type,
                             const cgraph_size_t size) {
  TYPE *cthis = FUNCTION(NAME, calloc)(type, size);
  if (NULL == cthis) {
    return cthis;
  }
  cthis->len = size;

  return cthis;
}

/**
 * @brief Change the element type of a vector
 */
TYPE *FUNCTION(NAME, retype)(TYPE *cthis, const cgraph_type_t type) {
  cgraph_bool_t error = CGRAPH_FALSE;

  return FUNCTION(NAME, realloc)(cthis, type, CGRAPH_SIZE(cthis),
                                 CGRAPH_SIZE(cthis), &error);
}

/**
 * @brief Resize the vector capacity and length
 */
TYPE *FUNCTION(NAME, resize)(TYPE *cthis, const cgraph_type_t type,
                             const cgraph_size_t size) {
  cgraph_bool_t error = CGRAPH_FALSE;
  cgraph_size_t old_len;
  if (NULL == cthis) {
    return FUNCTION(NAME, create)(type, size);
  }
  old_len = cthis->len;
  if (0 >= size) {
    FUNCTION(NAME, _free_range)(cthis, 0, cthis->len,
                                CGRAPH_DTYPE_TYPE(cthis));
    cthis->len = 0;
    return cthis;
  }
  cthis = FUNCTION(NAME, realloc)(cthis, type, cthis->size, size, &error);
  if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
    return cthis;
  }
  if (size > old_len) {
    cgraph_memset(
        (cgraph_addr_t)cthis->data + old_len * FUNCTION(NAME, _stride)(type), 0,
        (size - old_len) * FUNCTION(NAME, _stride)(type));
  }
  cthis->len = size;

  return cthis;
}

/**
 * @brief Compare two values for equality for cgraph_vector_t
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

/**
 * @brief Generate all primes below the given limit for cgraph_vector_t
 */
TYPE *FUNCTION(NAME, primes)(const cgraph_int_t data) {
  TYPE *primes = FUNCTION(NAME, calloc)(CGRAPH_INT_T, data);
  TYPE *isprime = FUNCTION(NAME, calloc)(CGRAPH_BOOL_T, data);
  if (NULL == isprime) {
    return primes;
  }
  if (NULL != primes) {
    primes->len = cgraph_math_primes(data, primes->data, isprime->data);
  }
  cgraph_vector_free(isprime);

  return primes;
}
