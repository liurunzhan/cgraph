#include <stdlib.h>

#include "cgraph_base.h"

/** object cgraph_int128_t header */
#include "cgraph_int128.h"

/** template module */
#include "template_int.ct"

#define CGRAPH_CBUF_SIZE CGRAPH_INT128_CBUF_SIZE
#define CGRAPH_CBUF_PTR cgraph_cbuf_ptr
#include "template_cbuf.ct"

/**
 * @brief Encode the value as a string for cgraph_int128_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE cthis) {
  /** the magnitude via unsigned arithmetic: ABS(MIN) would overflow */
  cgraph_uint128_t data = (cgraph_uint128_t)cthis;
  cgraph_size_t len = 0;
  if (0 > cthis) {
    data = (cgraph_uint128_t)0 - data;
  }
  for (; data; len++) {
    CGRAPH_CBUF_PTR[len] = (cgraph_char_t)(data % 10) + '0';
    data /= 10;
  }
  if (0 > cthis) {
    CGRAPH_CBUF_PTR[len++] = '-';
  }
  CGRAPH_CBUF_PTR[len] = '\0';
  cgraph_strnrev(CGRAPH_CBUF_PTR, len);

  return CGRAPH_CBUF_PTR;
}

/**
 * @brief Decode a value from a string for cgraph_int128_t
 */
TYPE FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                            cgraph_bool_t *error) {
  TYPE res = 0;
  cgraph_char_t *cbuf;
  if ((NULL == cstr) || (0 >= len)) {
    return res;
  }
  cbuf = (cgraph_char_t *)cgraph_calloc(len + 1);
  if (NULL == cbuf) {
    return res;
  }
  cgraph_memcpy(cbuf, cstr, len);
  cbuf[len] = '\0';
  /** strtol is 64-bit on the LP64 targets where uint64_t is unsigned long */
  res = (TYPE)strtol(cbuf, NULL, 10);
  cgraph_free(cbuf);
  if (NULL == error) {
    return res;
  }
  *error = CGRAPH_FALSE;

  return res;
}