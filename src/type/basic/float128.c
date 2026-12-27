#include "cgraph_base.h"

/** object cgraph_float128_t header */
#include "cgraph_float128.h"

/** template module */
#include "template_float.ct"

cgraph_char_t *FUNCTION(NAME, encode_s)(const TYPE x) {
  static cgraph_char_t cbuf[64];
  cgraph_file_snprintf(cbuf, sizeof(cbuf), OUT_FMT, x);

  return cbuf;
}
