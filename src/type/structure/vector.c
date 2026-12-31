#include "cgraph_base.h"
#include "cgraph_object.h"

/** object cgraph_vector_t header */
#include "cgraph_vector.h"

/** template module */
#include "template_struct.ct"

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
  if ((type == CGRAPH_DTYPE_TYPE(y)) && (len == y->len)) {
    OBJECT(type, cmp)
    (x->data, y->data, &flag, len, OBJECT(type, eq));
  }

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
