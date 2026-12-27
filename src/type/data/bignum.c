#include <ctype.h>

#include "cgraph_base.h"

#include "cgraph_float32.h"
#include "cgraph_float64.h"

/** object cgraph_bignum_t header */
#include "cgraph_bignum.h"

#define CGRAPH_CBUF_SIZE CGRAPH_BIGNUM_CBUF_SIZE
#define CGRAPH_CBUF_PTR cgraph_cbuf_ptr
#include "template_cbuf.ct"

static cgraph_int_t FUNCTION(NAME, _datcmp)(const TYPE *x, const TYPE *y);
static void FUNCTION(NAME, _datdiv)(DATA_TYPE *d, const cgraph_size_t dlen,
                                    const DATA_TYPE *e,
                                    const cgraph_size_t elen, DATA_TYPE *q);
static cgraph_size_t FUNCTION(NAME, _fpoint)(const TYPE *x);
static cgraph_bool_t FUNCTION(NAME, _iszero)(const TYPE *x);

/** guard digits carried by the series beyond the requested precision */
#define CGRAPH_BIGNUM_SERIES_GUARD (8)

/**
 * @brief global precision control
 *
 * The precision is the decimal point position: the number of fractional
 * digits kept by the floating-point operations. When set (setpoint),
 * `div` and the unary transcendental functions keep exactly that many
 * fractional digits. When unset (0), the precision is adjusted
 * automatically from the operand's current point: unary results keep
 * x->point fractional digits and `div` keeps the dividend's point.
 */
static cgraph_size_t _point = 0;

void FUNCTION(NAME, setpoint)(const cgraph_size_t point) { _point = point; }

cgraph_size_t FUNCTION(NAME, getpoint)(void) { return _point; }

void FUNCTION(NAME, unsetpoint)(void) { _point = 0; }

/**
 * @brief compare the absolute values of two normalized bignums:
 *        -1 for |x| < |y|, 0 for equal, 1 for |x| > |y|
 */
static cgraph_int_t FUNCTION(NAME, _datcmp)(const TYPE *x, const TYPE *y) {
  cgraph_size_t intx = x->len - x->point, inty = y->len - y->point;
  cgraph_size_t int_len = CGRAPH_MAX(intx, inty),
                float_len = CGRAPH_MAX(x->point, y->point), i;
  /** integer part, most significant digit first */
  for (i = int_len; 0 < i; i--) {
    DATA_TYPE xd = (i <= intx) ? CGRAPH_DATA(x, x->point + i - 1) : DATA_ZERO;
    DATA_TYPE yd = (i <= inty) ? CGRAPH_DATA(y, y->point + i - 1) : DATA_ZERO;
    if (xd != yd) {
      return (xd > yd) ? 1 : -1;
    }
  }
  /** fractional part, most significant digit first */
  for (i = 1; i <= float_len; i++) {
    DATA_TYPE xd = (i <= x->point) ? CGRAPH_DATA(x, x->point - i) : DATA_ZERO;
    DATA_TYPE yd = (i <= y->point) ? CGRAPH_DATA(y, y->point - i) : DATA_ZERO;
    if (xd != yd) {
      return (xd > yd) ? 1 : -1;
    }
  }

  return 0;
}

/**
 * @brief decimal long division: d / e -> q, digits stored least-significant
 *        first; d is the dividend of dlen digits, e the divisor of elen
 *        digits whose most significant digit is nonzero; the quotient gets
 *        dlen digits (leading zeros included) and the remainder is left
 *        unchanged in the scratch buffer only.
 */
static void FUNCTION(NAME, _datdiv)(DATA_TYPE *d, const cgraph_size_t dlen,
                                    const DATA_TYPE *e,
                                    const cgraph_size_t elen, DATA_TYPE *q) {
  cgraph_size_t i, j;
  DATA_TYPE *rem = (DATA_TYPE *)cgraph_calloc(elen + 1);
  if (NULL == rem) {
    q[0] = DATA_ZERO;

    return;
  }
  for (i = dlen; 0 < i; i--) {
    DATA_TYPE digit = 0;
    /** rem = rem * 10 + d[i-1] */
    for (j = elen; 0 < j; j--) {
      rem[j] = rem[j - 1];
    }
    rem[0] = d[i - 1];
    for (;;) {
      /** compare rem with e from the most significant digit */
      for (j = elen + 1; 0 < j; j--) {
        DATA_TYPE ej = (j - 1 < elen) ? e[j - 1] : DATA_ZERO;
        if (rem[j - 1] != ej) {
          break;
        }
      }
      if ((0 < j) &&
          (rem[j - 1] < ((j - 1 < elen) ? e[j - 1] : DATA_ZERO))) {
        break;
      }
      /** rem -= e */
      {
        cgraph_int_t borrow = 0;
        for (j = 0; j <= elen; j++) {
          cgraph_int_t t = (cgraph_int_t)rem[j] - borrow -
                           (cgraph_int_t)((j < elen) ? e[j] : DATA_ZERO);
          if (0 > t) {
            t += (cgraph_int_t)(DATA_MAX + 1);
            borrow = 1;
          } else {
            borrow = 0;
          }
          rem[j] = (DATA_TYPE)t;
        }
      }
      digit += 1;
    }
    q[i - 1] = digit;
  }
  cgraph_free(rem);
}

/** template module */
#include "template_data.ct"

cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE *cthis) {
  return FUNCTION(NAME, fprintn)(fp, cthis);
}

cgraph_size_t FUNCTION(NAME, fprintn)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t i;
  DATA_TYPE *data;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return len;
  }
  i = cthis->len - 1;
  data = &cthis->data[i];
  if (CGRAPH_FALSE == cthis->postive) {
    fputc('-', fp);
    len++;
  }
  len += cthis->len + 1;
  for (; i >= cthis->point; i--, data--) {
    fputc('0' + *data, fp);
  }
  fputc('.', fp);
  for (; i >= 0; i--, data--) {
    fputc('0' + *data, fp);
  }
  if (0 == cthis->point) {
    fputc('0', fp);
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, fprinte)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t i, j, point, exp;
  DATA_TYPE *data, *data_end;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return len;
  }
  i = cthis->len - 1;
  data = &(cthis->data[i]);
  data_end = CGRAPH_DATA_HADDR(cthis);
  if (CGRAPH_FALSE == cthis->postive) {
    fputc('-', fp);
    len++;
  }
  for (; (DATA_ZERO == *data) && (i > 0); i--, data--) {
  }
  point = i;
  exp = i - cthis->point;
  for (j = 0; (DATA_ZERO == *data_end) && (j < point); j++, data_end++) {
  }
  len += i - j + 1;
  for (; i >= point; i--, data--) {
    fputc('0' + *data, fp);
  }
  fputc('.', fp);
  for (; i >= j; i--, data--) {
    fputc('0' + *data, fp);
  }
  if (0 == point) {
    fputc('0', fp);
  }
  if (0 != exp) {
    len += cgraph_file_fprintf(fp, "e%ld", exp);
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE *cthis) {
  return FUNCTION(NAME, snprintn)(cbuf, size, cthis);
}

cgraph_size_t FUNCTION(NAME, snprintn)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t _size = size - 1, len = 0;
  if (CGRAPH_ISBUF(cbuf, _size) && CGRAPH_HASDATA(cthis)) {
    cgraph_size_t i = cthis->len - 1;
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
    if (CGRAPH_FALSE == cthis->postive) {
      *(cbuf++) = '-';
      _size--;
      len++;
    }
    len += (_size = CGRAPH_MIN(_size, cthis->len));
    for (; i >= cthis->point; i--, data--, cbuf++) {
      *cbuf = '0' + *data;
    }
    *(cbuf++) = '.';
    for (; i >= 0; i--, data--, cbuf++) {
      *cbuf = '0' + *data;
    }
    if (0 == cthis->point) {
      *(cbuf++) = '0';
    }
    *cbuf = '\0';
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprinte)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t _size = size - 1, len = 0;
  if (CGRAPH_ISBUF(cbuf, _size) && CGRAPH_HASDATA(cthis)) {
    cgraph_size_t i = cthis->len - 1, j, point, exp;
    DATA_TYPE *data = &cthis->data[i], *data_end = CGRAPH_DATA_HADDR(cthis);
    if (CGRAPH_FALSE == cthis->postive) {
      *(cbuf++) = '-';
      _size--;
      len++;
    }
    for (; (0 == *data) && (i > 0); i--, data--) {
    }
    point = i;
    exp = i - cthis->point;
    for (j = 0; (0 == *data_end) && (j < point); j++, data_end++) {
    }
    len += (_size = CGRAPH_MIN(_size, i - j + 1));
    for (; i >= point; i--, data--, cbuf++) {
      *cbuf = '0' + *data;
    }
    *(cbuf++) = '.';
    for (; i >= j; i--, data--, cbuf++) {
      *cbuf = '0' + *data;
    }
    if (0 == point) {
      *(cbuf++) = '0';
    }
    if (exp != 0) {
      len += cgraph_file_snprintf(cbuf, _size - len, "e%ld", exp);
      cbuf[len] = '\0';
    } else {
      *cbuf = '\0';
    }
  }

  return len;
}

/*
  BKDR Hash Algorithm
  hash = (hash * 31) + (cthis->data[i] - DATA_MIN)
*/
cgraph_size_t FUNCTION(NAME, hash)(const TYPE *cthis) {
  cgraph_size_t hash = USIZE_C(0);
  cgraph_size_t i;
  if (NULL == cthis) {
    return CGRAPH_ABS(hash);
  }
  i = cthis->len - 1;
  hash = cthis->point;
  if (CGRAPH_FALSE == cthis->postive) {
    hash += USIZE_C(0x9e3779b9);
  }
  for (; i >= 0; i--) {
    hash = (hash * 31) + cthis->data[i];
  }
  /** final avalanche mix for a better spread in hash tables */
  hash = ((hash >> 16) ^ hash) * USIZE_C(0x45d9f3b);
  hash = ((hash >> 16) ^ hash) * USIZE_C(0x45d9f3b);
  hash = (hash >> 16) ^ hash;

  return CGRAPH_ABS(hash);
}

__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE *cthis) {
  return ((NULL != cthis) ? cthis->postive : CGRAPH_FALSE);
}

cgraph_bool_t FUNCTION(NAME, check)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_size_t i;
  if ((NULL == cthis) || (0 > cthis->point) || (cthis->point >= cthis->len)) {
    return flag;
  }
  for (i = 0, flag = CGRAPH_TRUE; i < cthis->len; i++) {
    if (DATA_MAX < cthis->data[i]) {
      flag = CGRAPH_FALSE;
      break;
    }
  }

  return flag;
}

TYPE *FUNCTION(NAME, shl)(TYPE *cthis, const cgraph_size_t len) {
  /** left shift: multiply by 10^len */
  return FUNCTION(NAME, mul10)(cthis, len);
}

TYPE *FUNCTION(NAME, shr)(TYPE *cthis, const cgraph_size_t len) {
  /** right shift: divide by 10^len */
  return FUNCTION(NAME, div10)(cthis, len);
}

TYPE *FUNCTION(NAME, rol)(TYPE *cthis, const cgraph_size_t len) {
  if (NULL != cthis) {
    const cgraph_size_t len_mod = (cthis->point + len) % cthis->len;
    cthis->point = (0 <= len_mod) ? len_mod : (cthis->len + len_mod);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, ror)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, rol)(cthis, -len);
}

TYPE *FUNCTION(NAME, initc)(TYPE *cthis, const cgraph_char_t *data,
                            const cgraph_size_t len) {
  cgraph_size_t _len, position = 0, exp = 0, i;
  cgraph_char_t *xd;
  cgraph_bool_t isexp = CGRAPH_FALSE, isexp_pos;
  if ((NULL == cthis) || (len >= cthis->size)) {
    return FUNCTION(NAME, fmt)(cthis);
  }
  _len = CGRAPH_MIN(cthis->size, len);
  xd = (cgraph_char_t *)&(data[len - 1]);
  cthis->postive = ('-' == *data) ? CGRAPH_FALSE : CGRAPH_TRUE;
  if ('-' == *data) {
    _len -= 1;
  } else if ('+' == *data) {
    _len -= 1;
  }
  /** skip trailing whitespace only: trailing zeros may be integer digits */
  for (; (0 < _len) && cgraph_math_isspace(*xd); xd--, _len--) {
  }
  for (cthis->len = 0, cthis->point = 0; cthis->len < _len; xd--) {
    if (('e' == *xd) || ('E' == *xd)) {
      xd--;
      isexp = CGRAPH_TRUE;
      i = cthis->len + 1;
      break;
    } else if ('.' == *xd) {
      cthis->point = cthis->len;
      _len -= 1;
    } else {
      cthis->data[cthis->len++] = *xd - '0';
      if ((cthis->len > cthis->point) && (cgraph_math_isnumst(*xd))) {
        position = cthis->len;
      }
    }
  }
  cthis->len = (position > cthis->point) ? position : cthis->len;
  if (cthis->len == cthis->point) {
    cthis->data[cthis->len++] = 0;
  }
  if (CGRAPH_TRUE == isexp) {
    for (; cgraph_math_isdechd(*xd) && (i < len); xd--, i++) {
    }
    isexp_pos = ('-' == *xd) ? CGRAPH_TRUE : CGRAPH_FALSE;
    if ('-' == *xd) {
      xd--;
      i++;
    } else if ('+' == *xd) {
      xd--;
      i++;
    }
    for (; cgraph_math_isdecmd(*xd) && (i < len); xd--, i++) {
      exp = 10 * exp + *xd - '0';
    }
    cthis = (CGRAPH_TRUE == isexp_pos) ? FUNCTION(NAME, mul10)(cthis, exp)
                                       : FUNCTION(NAME, div10)(cthis, exp);
  }

  return FUNCTION(NAME, fmt)(cthis);
}

TYPE *FUNCTION(NAME, initf32)(TYPE *cthis, const cgraph_float32_t data) {
  if (NULL != cthis) {
    cgraph_size_t len =
        cgraph_file_snprintf(CGRAPH_CBUF_PTR, CGRAPH_CBUF_SIZE, "%g", data);
    cthis = FUNCTION(NAME, initc)(cthis, CGRAPH_CBUF_PTR, len);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, initf64)(TYPE *cthis, const cgraph_float64_t data) {
  if (NULL != cthis) {
    cgraph_size_t len =
        cgraph_file_snprintf(CGRAPH_CBUF_PTR, CGRAPH_CBUF_SIZE, "%g", data);
    cthis = FUNCTION(NAME, initc)(cthis, CGRAPH_CBUF_PTR, len);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, abs)(TYPE *cthis) {
  if (NULL != cthis) {
    cthis->postive = CGRAPH_TRUE;
  }

  return cthis;
}

TYPE *FUNCTION(NAME, opp)(TYPE *cthis) {
  if (NULL != cthis) {
    cthis->postive = CGRAPH_NTEST(cthis->postive);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, fmt)(TYPE *cthis) {
  cgraph_size_t i, j, point;
  DATA_TYPE *data;
  if (NULL == cthis) {
    return cthis;
  }
  point = cthis->point + 1;
  data = CGRAPH_DATA_TADDR(cthis);
  for (; (DATA_ZERO == *data) && (cthis->len > point); data--, cthis->len--) {
  }
  for (data = CGRAPH_DATA_HADDR(cthis), i = 0;
       (DATA_ZERO == *data) && (i < cthis->point); data++, i++) {
  }
  if (0 < i) {
    cthis->len -= i;
    cthis->point -= i;
    for (j = i, i = 0; i < cthis->len; j++, i++) {
      cthis->data[i] = cthis->data[j];
    }
    if ((1 == cthis->len) && (0 == CGRAPH_DATA(cthis, 0))) {
      cthis->postive = CGRAPH_TRUE;
    }
  }
  cgraph_memset(&(cthis->data[cthis->len]), DATA_ZERO,
                cthis->size - cthis->len);

  return cthis;
}

TYPE *FUNCTION(NAME, add)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t floatx_len, intx_len, floaty_len, inty_len;
  cgraph_size_t float_max, int_min, int_max, i;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE carry = 0;
  DATA_TYPE *floatx, *intx, *floaty, *inty, *zd;
  if ((NULL == x) || (NULL == y)) {
    return FUNCTION(NAME, fmt)(z);
  }
  floatx_len = x->point;
  intx_len = x->len - floatx_len;
  floaty_len = y->point;
  inty_len = y->len - floaty_len;
  float_max = CGRAPH_MAX(floatx_len, floaty_len);
  int_min = CGRAPH_MIN(intx_len, inty_len);
  int_max = CGRAPH_MAX(intx_len, inty_len);
  /** grow only when the current capacity is not enough (never shrink) */
  if (CGRAPH_SIZE(z) < float_max + int_max + 1) {
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z),
                                float_max + int_max + 1, &error);
  }
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return FUNCTION(NAME, fmt)(z);
  }
  floatx = CGRAPH_DATA_HADDR(x);
  intx = &(x->data[x->point]);
  floaty = CGRAPH_DATA_HADDR(y);
  inty = &(y->data[y->point]);
  zd = CGRAPH_DATA_HADDR(z);
  z->len = float_max + int_max;
  z->point = float_max;
  if (x->postive == y->postive) {
    z->postive = x->postive;
    for (i = float_max; i > floaty_len; i--, zd++, floatx++) {
      *zd = *floatx;
    }
    for (; i > floatx_len; i--, zd++, floaty++) {
      *zd = *floaty;
    }
    for (; i > 0; i--, zd++, floatx++, floaty++) {
      *zd = *floatx + *floaty + carry;
      if (*zd > DATA_MAX) {
        carry = 1;
        *zd = (DATA_TYPE)(*zd - (DATA_MAX + 1));
      } else {
        carry = 0;
      }
    }
    for (i = 0; i < int_min; i++, intx++, inty++, zd++) {
      *zd = *intx + *inty + carry;
      if (*zd > DATA_MAX) {
        carry = 1;
        *zd = (DATA_TYPE)(*zd - (DATA_MAX + 1));
      } else {
        carry = 0;
      }
    }
    for (; i < intx_len; i++, intx++, zd++) {
      *zd = *intx + carry;
      if (*zd > DATA_MAX) {
        carry = 1;
        *zd = DATA_MIN;
      } else {
        carry = 0;
      }
    }
    for (; i < inty_len; i++, inty++, zd++) {
      *zd = *inty + carry;
      if (*zd > DATA_MAX) {
        carry = 1;
        *zd = DATA_MIN;
      } else {
        carry = 0;
      }
    }
    if (0 < carry) {
      *zd = carry;
      z->len += 1;
    }
  } else {
    /** signs differ: z = |larger| - |smaller|, sign of the larger */
    cgraph_size_t _intx_len = intx_len, _floatx_len = floatx_len,
                  _inty_len = inty_len, _floaty_len = floaty_len;
    DATA_TYPE *_intx = intx, *_inty = inty;
    DATA_TYPE *xdata = x->data, *ydata = y->data;
    cgraph_int_t borrow = 0;
    z->postive = x->postive;
    if (0 > FUNCTION(NAME, _datcmp)(x, y)) {
      _intx = inty;
      _intx_len = inty_len;
      _floatx_len = floaty_len;
      _inty = intx;
      _inty_len = intx_len;
      _floaty_len = floatx_len;
      xdata = y->data;
      ydata = x->data;
      z->postive = y->postive;
    }
    /**
     * subtract digit by digit from the least significant end; result
     * position j sits at 10^(j - float_max), and the operands are
     * aligned to that place value
     */
    for (i = 0; i < float_max; i++, zd++) {
      cgraph_int_t t = -borrow;
      if (i >= float_max - _floatx_len) {
        t += xdata[i - (float_max - _floatx_len)];
      }
      if (i >= float_max - _floaty_len) {
        t -= ydata[i - (float_max - _floaty_len)];
      }
      if (0 > t) {
        t += (cgraph_int_t)(DATA_MAX + 1);
        borrow = 1;
      } else {
        borrow = 0;
      }
      *zd = (DATA_TYPE)t;
    }
    for (i = 0; i < int_max; i++, zd++) {
      cgraph_int_t t = -borrow;
      if (i < _intx_len) {
        t += _intx[i];
      }
      if (i < _inty_len) {
        t -= _inty[i];
      }
      if (0 > t) {
        t += (cgraph_int_t)(DATA_MAX + 1);
        borrow = 1;
      } else {
        borrow = 0;
      }
      *zd = (DATA_TYPE)t;
    }
  }

  return FUNCTION(NAME, fmt)(z);
}

TYPE *FUNCTION(NAME, sub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE ny;
  if ((NULL != x) && (NULL != y)) {
    /** negate a copy so that the input y stays untouched */
    ny = *y;
    ny.postive = CGRAPH_NTEST(ny.postive);
    z = FUNCTION(NAME, add)(x, &ny, z);
  }

  return z;
}

TYPE *FUNCTION(NAME, mul)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t _len, i, j;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE sum, carry, *xd, *yd, *zd;
  if ((NULL == x) || (NULL == y)) {
    return FUNCTION(NAME, fmt)(z);
  }
  _len = x->len + y->len;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), _len, &error);
  if (CGRAPH_FALSE != error) {
    return FUNCTION(NAME, fmt)(z);
  }
  i = 0;
  xd = CGRAPH_DATA_HADDR(x);
  z->point = x->point + y->point;
  z->postive = CGRAPH_TEST(x->postive == y->postive);
  z->len = _len;
  cgraph_memset(z->data, DATA_ZERO, z->len);
  for (; i < x->len; i++, xd++) {
    for (carry = 0, j = 0, yd = CGRAPH_DATA_HADDR(y), zd = &(z->data[i]);
         j < y->len; j++, yd++, zd++) {
      sum = *zd + (*xd) * (*yd) + carry;
      *zd = sum % (DATA_MAX + 1);
      carry = sum / (DATA_MAX + 1);
    }
    *zd = carry;
  }

  return FUNCTION(NAME, fmt)(z);
}

TYPE *FUNCTION(NAME, mul10)(TYPE *cthis, const cgraph_size_t exp) {
  cgraph_size_t offset, _len, i, j;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == cthis) || (0 >= exp)) {
    return FUNCTION(NAME, fmt)(cthis);
  }
  if (cthis->point >= exp) {
    cthis->point -= exp;
    return FUNCTION(NAME, fmt)(cthis);
  }
  offset = exp - cthis->point;
  _len = cthis->len + offset;
  cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size, _len, &error);
  if (CGRAPH_FALSE != error) {
    return FUNCTION(NAME, fmt)(cthis);
  }
  cthis->point = 0;
  cthis->len = _len;
  for (i = _len - 1, j = i - offset; j >= 0; i--, j--) {
    cthis->data[i] = cthis->data[j];
  }
  cgraph_memset(CGRAPH_DATA_HADDR(cthis), DATA_ZERO, offset);

  return FUNCTION(NAME, fmt)(cthis);
}

/**
 * @brief divide x by y keeping exactly `fpoint` fractional digits,
 *        truncating toward zero
 */
static TYPE *FUNCTION(NAME, _divp0)(const TYPE *x, const TYPE *y, TYPE *z,
                                    const cgraph_size_t fpoint) {
  cgraph_int_t shift;
  cgraph_size_t dlen, elen, qlen, _len;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE *d, *e;
  if ((NULL == x) || (NULL == y) ||
      (CGRAPH_FALSE != FUNCTION(NAME, _iszero)(y))) {
    return FUNCTION(NAME, fmt)(z);
  }
  shift = (cgraph_int_t)y->point - (cgraph_int_t)x->point +
          (cgraph_int_t)fpoint;
  if (0 <= shift) {
    /** dividend scaled up by 10^shift */
    dlen = x->len + (cgraph_size_t)shift;
    elen = y->len;
  } else {
    /** divisor scaled up by 10^(-shift) */
    dlen = x->len;
    elen = y->len + (cgraph_size_t)(-shift);
  }
  d = (DATA_TYPE *)cgraph_calloc(dlen);
  e = (DATA_TYPE *)cgraph_calloc(elen);
  if ((NULL == d) || (NULL == e)) {
    goto fail;
  }
  qlen = dlen;
  _len = CGRAPH_MAX(qlen, fpoint + 1);
  /** grow only when the current capacity is not enough */
  if (CGRAPH_SIZE(z) < _len) {
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), _len, &error);
  }
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    goto fail;
  }
  if (0 <= shift) {
    cgraph_memset(d, DATA_ZERO, (cgraph_size_t)shift);
    cgraph_memcpy(&d[shift], x->data, x->len);
    cgraph_memcpy(e, y->data, y->len);
  } else {
    cgraph_memcpy(d, x->data, x->len);
    cgraph_memset(e, DATA_ZERO, (cgraph_size_t)(-shift));
    cgraph_memcpy(&e[-shift], y->data, y->len);
  }
  z->point = fpoint;
  z->postive = CGRAPH_TEST(x->postive == y->postive);
  FUNCTION(NAME, _datdiv)(d, dlen, e, elen, z->data);
  z->len = _len;
  cgraph_memset(&z->data[qlen], DATA_ZERO, _len - qlen);
fail:
  cgraph_free(d);
  cgraph_free(e);

  return FUNCTION(NAME, fmt)(z);
}

/**
 * @brief divide x by y, truncating toward zero
 *
 * By default the quotient keeps x->point fractional digits (the dividend's
 * current point), truncated toward zero; when a global precision is set
 * (setpoint), exactly that many fractional digits are kept instead.
 */
TYPE *FUNCTION(NAME, div)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y) &&
      !((1 == y->len) && (DATA_ZERO == CGRAPH_DATA(y, 0)))) {
    z = FUNCTION(NAME, _divp0)(x, y, z, FUNCTION(NAME, _fpoint)(x));
  }

  return FUNCTION(NAME, fmt)(z);
}

TYPE *FUNCTION(NAME, div10)(TYPE *cthis, const cgraph_size_t exp) {
  cgraph_size_t _len, _size;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == cthis) || (0 >= exp)) {
    return FUNCTION(NAME, fmt)(cthis);
  }
  _len = cthis->len + exp;
  _size = cthis->size;
  cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, _size, _len, &error);
  if (CGRAPH_FALSE != error) {
    return FUNCTION(NAME, fmt)(cthis);
  }
  cthis->point += exp;
  cthis->len = _len;

  return FUNCTION(NAME, fmt)(cthis);
}

/** @brief integer division of x by y, truncating toward zero */
TYPE *FUNCTION(NAME, idiv)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t floatx_len, floaty_len;
  cgraph_size_t dlen, elen, qlen;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE *d, *e;
  if ((NULL == x) || (NULL == y) ||
      ((1 == y->len) && (DATA_ZERO == CGRAPH_DATA(y, 0)))) {
    return FUNCTION(NAME, fmt)(z);
  }
  floatx_len = x->point;
  floaty_len = y->point;
  if (floaty_len >= floatx_len) {
    dlen = x->len + floaty_len - floatx_len;
    elen = y->len;
  } else {
    dlen = x->len;
    elen = y->len + floatx_len - floaty_len;
  }
  d = (DATA_TYPE *)cgraph_calloc(dlen);
  e = (DATA_TYPE *)cgraph_calloc(elen);
  if ((NULL == d) || (NULL == e)) {
    goto fail;
  }
  qlen = dlen;
  /** grow only when the current capacity is not enough */
  if (CGRAPH_SIZE(z) < qlen) {
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), qlen, &error);
  }
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    goto fail;
  }
  if (dlen > x->len) {
    /** d = x * 10^(dlen - x->len) */
    cgraph_memset(d, DATA_ZERO, dlen - x->len);
  }
  cgraph_memcpy(&d[dlen - x->len], x->data, x->len);
  if (elen > y->len) {
    /** e = y * 10^(elen - y->len) */
    cgraph_memset(e, DATA_ZERO, elen - y->len);
  }
  cgraph_memcpy(&e[elen - y->len], y->data, y->len);
  z->point = 0;
  z->postive = CGRAPH_TEST(x->postive == y->postive);
  FUNCTION(NAME, _datdiv)(d, dlen, e, elen, z->data);
  z->len = qlen;
fail:
  cgraph_free(d);
  cgraph_free(e);

  return FUNCTION(NAME, fmt)(z);
}

TYPE *FUNCTION(NAME, int)(const TYPE *x, TYPE *y) {
  cgraph_size_t int_len;
  cgraph_bool_t error = CGRAPH_FALSE;
  if (NULL == x) {
    return y;
  }
  int_len = x->len - x->point;
  if (CGRAPH_SIZE(y) < int_len) {
    y = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), int_len, &error);
  }
  if ((NULL == y) || (CGRAPH_FALSE != error)) {
    return y;
  }
  cgraph_memcpy(CGRAPH_DATA_HADDR(y), &(x->data[x->point]), int_len);
  y->point = 0;
  y->len = int_len;
  y->postive = x->postive;

  return y;
}

cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != x) && (NULL != y)) {
    flag = CGRAPH_TEST((x->postive == y->postive) &&
                       (0 == FUNCTION(NAME, _datcmp)(x, y)));
  } else if ((NULL == x) && (NULL == y)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, gt)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (NULL == x) {
    return flag;
  }
  if (NULL == y) {
    return CGRAPH_TRUE;
  }
  if (x->postive == y->postive) {
    const cgraph_int_t cmp = FUNCTION(NAME, _datcmp)(x, y);
    flag = (CGRAPH_TRUE == x->postive) ? CGRAPH_TEST(0 < cmp)
                                       : CGRAPH_TEST(0 > cmp);
  } else if (CGRAPH_TRUE == x->postive) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != cthis) && (CGRAPH_CSTR_NAN_SIZE == cthis->len) &&
      cgraph_memcmp(cthis->data, CGRAPH_CSTR_NAN, CGRAPH_CSTR_NAN_SIZE)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != cthis) && (CGRAPH_CSTR_INFR_SIZE == cthis->len) &&
      cgraph_memcmp(cthis->data, CGRAPH_CSTR_INFR, CGRAPH_CSTR_INFR_SIZE)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE *cthis) {
  cgraph_bool_t flag = FUNCTION(NAME, isinf)(cthis);
  if ((CGRAPH_TRUE == flag) && (CGRAPH_TRUE == cthis->postive)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE *cthis) {
  cgraph_bool_t flag = FUNCTION(NAME, isinf)(cthis);
  if ((CGRAPH_TRUE == flag) && (CGRAPH_FALSE == cthis->postive)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

TYPE *FUNCTION(NAME, unit)(TYPE *cthis) {
  if (NULL != cthis) {
    cthis->len = 1;
    cthis->point = 0;
    CGRAPH_DATA(cthis, 0) = DATA_ONE;
  }

  return cthis;
}

TYPE *FUNCTION(NAME, unit_inv)(TYPE *cthis) {
  if (NULL != cthis) {
    cthis->len = 2;
    cthis->point = 1;
    CGRAPH_DATA(cthis, 0) = DATA_ONE;
    cthis->data[1] = DATA_ZERO;
  }

  return cthis;
}

/**
 * @brief helpers for the transcendental series
 *
 * Every series runs at a fixed working precision measured in fractional
 * digits, and each multiplication/division is truncated back to that
 * precision so the digit count stays bounded; the loops end when the next
 * term truncates to zero. Unary transcendental results keep
 * (x->point + intx_len) fractional digits, truncated toward zero.
 */
#define CGRAPH_BIGNUM_SERIES_MAX(wp) ((wp) * 6 + 100)

static cgraph_int_t FUNCTION(NAME, _datcmp)(const TYPE *x, const TYPE *y);
static void FUNCTION(NAME, _datdiv)(DATA_TYPE *d, const cgraph_size_t dlen,
                                    const DATA_TYPE *e,
                                    const cgraph_size_t elen, DATA_TYPE *q);

static cgraph_bool_t FUNCTION(NAME, _iszero)(const TYPE *x) {
  cgraph_size_t i;
  if (NULL == x) {
    return CGRAPH_FALSE;
  }
  for (i = 0; i < x->len; i++) {
    if (DATA_ZERO != CGRAPH_DATA(x, i)) {
      return CGRAPH_FALSE;
    }
  }

  return CGRAPH_TRUE;
}

/** fractional digits kept by floating-point results: the explicit setting
 *  when set, otherwise the operand's current point */
static cgraph_size_t FUNCTION(NAME, _fpoint)(const TYPE *x) {
  return (0 < _point) ? _point : x->point;
}

/** truncate cthis toward zero to `point` fractional digits */
static TYPE *FUNCTION(NAME, _trunc)(TYPE *cthis, const cgraph_size_t point) {
  if ((NULL != cthis) && (cthis->point > point)) {
    const cgraph_size_t drop = cthis->point - point;
    cgraph_size_t i;
    for (i = 0; i < cthis->len - drop; i++) {
      cthis->data[i] = cthis->data[i + drop];
    }
    cthis->len -= drop;
    cthis->point = point;
  }

  return cthis;
}

/** fresh copy of x with exactly `point` fractional digits */
static TYPE *FUNCTION(NAME, _scaled)(const TYPE *x, const cgraph_size_t point) {
  TYPE *t = FUNCTION(NAME, copy)(x, CGRAPH_LEN(x));
  if (NULL == t) {
    return t;
  }
  if (t->point < point) {
    /** extend the precision: shift digits up, zero-fill the low end */
    const cgraph_size_t offset = point - t->point;
    cgraph_bool_t error = CGRAPH_FALSE;
    cgraph_size_t i, j;
    t = FUNCTION(NAME, realloc)(t, DATA_ID, CGRAPH_SIZE(t),
                                t->len + offset, &error);
    if ((NULL == t) || (CGRAPH_FALSE != error)) {
      return t;
    }
    for (i = t->len - 1, j = i + offset; j >= offset; i--, j--) {
      t->data[j] = t->data[i];
    }
    cgraph_memset(t->data, DATA_ZERO, offset);
    t->len += offset;
    t->point = point;
  } else if (t->point > point) {
    t = FUNCTION(NAME, _trunc)(t, point);
  }

  return t;
}

/** fresh value 1 with `point` fractional digits */
static TYPE *FUNCTION(NAME, _one)(const cgraph_size_t point) {
  TYPE *t = FUNCTION(NAME, calloc)(DATA_ID, point + 1);
  if (NULL != t) {
    cgraph_memset(t->data, DATA_ZERO, point);
    CGRAPH_DATA(t, point) = DATA_ONE;
    t->postive = CGRAPH_TRUE;
    t->len = point + 1;
    t->point = point;
  }

  return t;
}

/** fresh value n with `point` fractional digits */
static TYPE *FUNCTION(NAME, _small)(const cgraph_size_t n,
                                    const cgraph_size_t point) {
  if (n < 10) {
    TYPE *t = FUNCTION(NAME, _one)(point);
    if (NULL == t) {
      return t;
    }
    CGRAPH_DATA(t, point) = (DATA_TYPE)n;

    return t;
  }
  {
    cgraph_char_t cbuf[32];
    cgraph_size_t len =
        (cgraph_size_t)cgraph_file_snprintf(cbuf, sizeof(cbuf), "%zu", n);
    TYPE *t = FUNCTION(NAME, calloc)(DATA_ID, point + len + 1);
    TYPE *s;
    if (NULL == t) {
      return NULL;
    }
    t = FUNCTION(NAME, initc)(t, cbuf, len);
    s = FUNCTION(NAME, _scaled)(t, point);
    FUNCTION(NAME, free)(t);

    return s;
  }
}

/** fresh value 10 with `point` fractional digits */
static TYPE *FUNCTION(NAME, _ten)(const cgraph_size_t point) {
  TYPE *t = FUNCTION(NAME, calloc)(DATA_ID, point + 2);
  if (NULL != t) {
    cgraph_memset(t->data, DATA_ZERO, point + 2);
    CGRAPH_DATA(t, point + 1) = DATA_ONE;
    t->postive = CGRAPH_TRUE;
    t->len = point + 2;
    t->point = point;
  }

  return t;
}

/** shift digits up and zero-fill so that the value carries exactly
 *  `point` fractional digits (never normalizes away the scale) */
static TYPE *FUNCTION(NAME, _reextend)(TYPE *t, const cgraph_size_t point) {
  if ((NULL == t) || (t->point >= point)) {
    return t;
  }
  {
    const cgraph_size_t offset = point - t->point;
    cgraph_bool_t error = CGRAPH_FALSE;
    cgraph_size_t i, j;
    t = FUNCTION(NAME, realloc)(t, DATA_ID, CGRAPH_SIZE(t), t->len + offset,
                                &error);
    if ((NULL == t) || (CGRAPH_FALSE != error)) {
      return t;
    }
    for (i = t->len - 1, j = i + offset; j >= offset; i--, j--) {
      t->data[j] = t->data[i];
    }
    cgraph_memset(t->data, DATA_ZERO, offset);
    t->len += offset;
    t->point = point;
  }

  return t;
}

/** bring t to exactly wp fractional digits without normalizing */
static TYPE *FUNCTION(NAME, _atwp)(TYPE *t, const cgraph_size_t wp) {
  if (NULL == t) {
    return t;
  }
  if (t->point < wp) {
    t = FUNCTION(NAME, _reextend)(t, wp);
  } else if (t->point > wp) {
    t = FUNCTION(NAME, _trunc)(t, wp);
  }

  return t;
}

/** fresh x * y truncated to wp fractional digits */
static TYPE *FUNCTION(NAME, _mulp)(const TYPE *x, const TYPE *y,
                                   const cgraph_size_t wp) {
  return FUNCTION(NAME, _atwp)(FUNCTION(NAME, mul)(x, y, NULL), wp);
}

/** fresh x / y truncated to wp fractional digits; the operands are first
 *  re-scaled to wp so that the quotient keeps its full precision */
static TYPE *FUNCTION(NAME, _divp)(const TYPE *x, const TYPE *y,
                                   const cgraph_size_t wp) {
  TYPE *xx = FUNCTION(NAME, _scaled)(x, wp),
       *yy = FUNCTION(NAME, _scaled)(y, wp);
  const cgraph_size_t fpoint =
      wp + wp + (xx->len - xx->point) + (yy->len - yy->point);
  TYPE *t = FUNCTION(NAME, _divp0)(xx, yy, NULL, fpoint);
  FUNCTION(NAME, free)(xx);
  FUNCTION(NAME, free)(yy);

  return FUNCTION(NAME, _atwp)(t, wp);
}

/** finish: truncate t to `point` fractional digits and store it into y */
static TYPE *FUNCTION(NAME, _finish)(TYPE *t, const cgraph_size_t point,
                                     TYPE *y) {
  if (NULL != t) {
    t = FUNCTION(NAME, _trunc)(t, point);
    y = FUNCTION(NAME, init)(y, t, CGRAPH_LEN(t));
    FUNCTION(NAME, free)(t);
  }

  return FUNCTION(NAME, fmt)(y);
}

/** atan(x) = x - x^3/3 + x^5/5 - ... for |x| < 1, at wp digits */
static TYPE *FUNCTION(NAME, _atan_s)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *z = FUNCTION(NAME, _scaled)(x, wp), *x2 = NULL, *term = NULL,
       *sum = NULL, *i_ = NULL, *two = NULL, *tmp = NULL;
  cgraph_size_t count;
  if (NULL == z) {
    return NULL;
  }
  x2 = FUNCTION(NAME, _mulp)(z, z, wp);
  term = FUNCTION(NAME, copy)(z, CGRAPH_LEN(z));
  sum = FUNCTION(NAME, copy)(z, CGRAPH_LEN(z));
  i_ = FUNCTION(NAME, _one)(wp);
  two = FUNCTION(NAME, _small)(2, wp);
  if ((NULL == x2) || (NULL == term) || (NULL == sum) || (NULL == i_) ||
      (NULL == two)) {
    goto fail;
  }
  for (count = 0; count < CGRAPH_BIGNUM_SERIES_MAX(wp); count++) {
    /** term = -term * x^2 * i / (i + 2); then i += 2 */
    tmp = FUNCTION(NAME, _mulp)(term, x2, wp);
    {
      TYPE *t2 = FUNCTION(NAME, _mulp)(tmp, i_, wp);
      FUNCTION(NAME, free)(tmp);
      tmp = t2;
    }
    {
      TYPE *den = FUNCTION(NAME, add)(i_, two, NULL);
      TYPE *t2 = FUNCTION(NAME, _divp)(tmp, den, wp);
      FUNCTION(NAME, free)(den);
      FUNCTION(NAME, free)(tmp);
      tmp = t2;
    }
    tmp = FUNCTION(NAME, opp)(tmp);
    if ((NULL == tmp) || FUNCTION(NAME, _iszero)(tmp)) {
      FUNCTION(NAME, free)(tmp);
      break;
    }
    FUNCTION(NAME, free)(term);
    term = tmp;
    tmp = FUNCTION(NAME, add)(sum, term, NULL);
    FUNCTION(NAME, free)(sum);
    sum = FUNCTION(NAME, _atwp)(tmp, wp);
    tmp = FUNCTION(NAME, add)(i_, two, NULL);
    FUNCTION(NAME, free)(i_);
    i_ = FUNCTION(NAME, _atwp)(tmp, wp);
  }
fail:
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(x2);
  FUNCTION(NAME, free)(term);
  FUNCTION(NAME, free)(i_);
  FUNCTION(NAME, free)(two);

  return sum;
}

/** pi via Machin's formula: pi = 16*atan(1/5) - 4*atan(1/239), wp digits */
static TYPE *FUNCTION(NAME, _pi)(const cgraph_size_t wp) {
  TYPE *one = FUNCTION(NAME, _one)(wp), *a = NULL, *b = NULL, *p = NULL,
       *q = NULL, *r = NULL;
  if (NULL == one) {
    return NULL;
  }
  {
    TYPE *s5 = FUNCTION(NAME, _small)(5, wp);
    a = FUNCTION(NAME, _divp)(one, s5, wp);
    FUNCTION(NAME, free)(s5);
  }
  {
    TYPE *s239 = FUNCTION(NAME, _small)(239, wp);
    b = FUNCTION(NAME, _divp)(one, s239, wp);
    FUNCTION(NAME, free)(s239);
  }
  if ((NULL == a) || (NULL == b)) {
    goto fail;
  }
  {
    TYPE *t2 = FUNCTION(NAME, _atan_s)(a, wp);
    FUNCTION(NAME, free)(a);
    a = t2;
  }
  {
    TYPE *t2 = FUNCTION(NAME, _atan_s)(b, wp);
    FUNCTION(NAME, free)(b);
    b = t2;
  }
  if ((NULL == a) || (NULL == b)) {
    goto fail;
  }
  {
    TYPE *s16 = FUNCTION(NAME, _small)(16, wp);
    p = FUNCTION(NAME, _mulp)(a, s16, wp);
    FUNCTION(NAME, free)(s16);
  }
  {
    TYPE *s4 = FUNCTION(NAME, _small)(4, wp);
    q = FUNCTION(NAME, _mulp)(b, s4, wp);
    FUNCTION(NAME, free)(s4);
  }
  if ((NULL == p) || (NULL == q)) {
    goto fail;
  }
  r = FUNCTION(NAME, _atwp)(FUNCTION(NAME, sub)(p, q, NULL), wp);
fail:
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(a);
  FUNCTION(NAME, free)(b);
  FUNCTION(NAME, free)(p);
  FUNCTION(NAME, free)(q);

  return r;
}

/** atan(x) for any x, truncated to wp digits */
static TYPE *FUNCTION(NAME, _atan)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *z = FUNCTION(NAME, _scaled)(x, wp), *one = NULL, *half = NULL,
       *r = NULL, *u = NULL, *v = NULL, *q = NULL, *pi = NULL;
  if (NULL == z) {
    return NULL;
  }
  one = FUNCTION(NAME, _one)(wp);
  {
    TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
    half = FUNCTION(NAME, _divp)(one, s2, wp);
    FUNCTION(NAME, free)(s2);
  }
  if ((NULL == one) || (NULL == half)) {
    FUNCTION(NAME, free)(z);
    FUNCTION(NAME, free)(one);
    FUNCTION(NAME, free)(half);

    return NULL;
  }
  z = FUNCTION(NAME, abs)(z);
  if (0 < FUNCTION(NAME, _datcmp)(z, one)) {
    /** atan(x) = pi/2 - atan(1/x) for |x| > 1 */
    v = FUNCTION(NAME, _divp)(one, z, wp);
    {
      TYPE *t2 = FUNCTION(NAME, _atan_s)(v, wp);
      FUNCTION(NAME, free)(r);
      r = t2;
    }
    pi = FUNCTION(NAME, _pi)(wp);
    {
      TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
      q = FUNCTION(NAME, _divp)(pi, s2, wp);
      FUNCTION(NAME, free)(s2);
    }
    {
      TYPE *d = FUNCTION(NAME, sub)(q, r, NULL);
      FUNCTION(NAME, free)(r);
      r = FUNCTION(NAME, _atwp)(d, wp);
    }
  } else if (0 < FUNCTION(NAME, _datcmp)(z, half)) {
    /** atan(x) = pi/4 + atan((x-1)/(x+1)) for 0.5 < x <= 1 */
    u = FUNCTION(NAME, sub)(z, one, NULL);
    v = FUNCTION(NAME, add)(z, one, NULL);
    r = FUNCTION(NAME, _divp)(u, v, wp);
    {
      TYPE *t2 = FUNCTION(NAME, _atan_s)(r, wp);
      FUNCTION(NAME, free)(r);
      r = t2;
    }
    pi = FUNCTION(NAME, _pi)(wp);
    {
      TYPE *s4 = FUNCTION(NAME, _small)(4, wp);
      q = FUNCTION(NAME, _divp)(pi, s4, wp);
      FUNCTION(NAME, free)(s4);
    }
    {
      TYPE *t2 = FUNCTION(NAME, add)(q, r, NULL);
      FUNCTION(NAME, free)(r);
      r = FUNCTION(NAME, _atwp)(t2, wp);
    }
  } else {
    r = FUNCTION(NAME, _atan_s)(z, wp);
  }
  if ((NULL != r) && (CGRAPH_FALSE == x->postive)) {
    r = FUNCTION(NAME, opp)(r);
  }
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(half);
  FUNCTION(NAME, free)(u);
  FUNCTION(NAME, free)(v);
  FUNCTION(NAME, free)(q);
  FUNCTION(NAME, free)(pi);

  return r;
}

/** ln(m) for m in [1, 10): ln(m) = 2*(u + u^3/3 + u^5/5 + ...),
 *  u = (m-1)/(m+1), at wp digits */
static TYPE *FUNCTION(NAME, _lnm)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *z = FUNCTION(NAME, _scaled)(x, wp), *one = NULL, *u = NULL,
       *u2 = NULL, *term = NULL, *sum = NULL, *i_ = NULL, *two = NULL,
       *tmp = NULL, *r = NULL;
  cgraph_size_t count;
  if (NULL == z) {
    return NULL;
  }
  one = FUNCTION(NAME, _one)(wp);
  two = FUNCTION(NAME, _small)(2, wp);
  {
    TYPE *num = FUNCTION(NAME, sub)(z, one, NULL);
    TYPE *den = FUNCTION(NAME, add)(z, one, NULL);
    u = FUNCTION(NAME, _divp)(num, den, wp);
    FUNCTION(NAME, free)(num);
    FUNCTION(NAME, free)(den);
  }
  if ((NULL == u) || (NULL == two)) {
    goto fail;
  }
  u2 = FUNCTION(NAME, _mulp)(u, u, wp);
  term = FUNCTION(NAME, copy)(u, CGRAPH_LEN(u));
  sum = FUNCTION(NAME, copy)(u, CGRAPH_LEN(u));
  i_ = FUNCTION(NAME, _one)(wp);
  if ((NULL == u2) || (NULL == term) || (NULL == sum) || (NULL == i_)) {
    goto fail;
  }
  for (count = 0; count < CGRAPH_BIGNUM_SERIES_MAX(wp); count++) {
    /** term = term * u^2 * i / (i + 2); then i += 2 */
    tmp = FUNCTION(NAME, _mulp)(term, u2, wp);
    {
      TYPE *t2 = FUNCTION(NAME, _mulp)(tmp, i_, wp);
      FUNCTION(NAME, free)(tmp);
      tmp = t2;
    }
    {
      TYPE *den = FUNCTION(NAME, add)(i_, two, NULL);
      TYPE *t2 = FUNCTION(NAME, _divp)(tmp, den, wp);
      FUNCTION(NAME, free)(den);
      FUNCTION(NAME, free)(tmp);
      tmp = t2;
    }
    if ((NULL == tmp) || FUNCTION(NAME, _iszero)(tmp)) {
      FUNCTION(NAME, free)(tmp);
      break;
    }
    FUNCTION(NAME, free)(term);
    term = tmp;
    tmp = FUNCTION(NAME, add)(sum, term, NULL);
    FUNCTION(NAME, free)(sum);
    sum = FUNCTION(NAME, _atwp)(tmp, wp);
    tmp = FUNCTION(NAME, add)(i_, two, NULL);
    FUNCTION(NAME, free)(i_);
    i_ = FUNCTION(NAME, _atwp)(tmp, wp);
  }
fail:
  if (NULL != sum) {
    r = FUNCTION(NAME, _mulp)(sum, two, wp);
  }
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(u);
  FUNCTION(NAME, free)(u2);
  FUNCTION(NAME, free)(term);
  FUNCTION(NAME, free)(sum);
  FUNCTION(NAME, free)(i_);
  FUNCTION(NAME, free)(two);

  return r;
}

/** ln(x) for x > 0, truncated to wp digits */
static TYPE *FUNCTION(NAME, _ln)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *t = FUNCTION(NAME, copy)(x, CGRAPH_LEN(x)), *m = NULL, *km = NULL,
       *ln10 = NULL, *r = NULL, *tmp = NULL;
  cgraph_int_t k;
  if (NULL == t) {
    return NULL;
  }
  if (1 <= (cgraph_int_t)(t->len - t->point)) {
    /** x >= 1: k = intx_len - 1, m = x / 10^k */
    k = (cgraph_int_t)(t->len - t->point) - 1;
  } else {
    /** 0 < x < 1: k = -(leading fractional zeros + 1), m = x * 10^(-k) */
    cgraph_size_t z = 0;
    while ((t->point > z + 1) &&
           (DATA_ZERO == CGRAPH_DATA(t, t->point - 1 - z))) {
      z += 1;
    }
    k = -(cgraph_int_t)(z + 1);
  }
  if (0 < k) {
    t = FUNCTION(NAME, div10)(t, (cgraph_size_t)k);
  } else if (0 > k) {
    t = FUNCTION(NAME, mul10)(t, (cgraph_size_t)(-k));
  }
  m = FUNCTION(NAME, _scaled)(t, wp);
  r = FUNCTION(NAME, _lnm)(m, wp);
  if (0 == k) {
    goto fail;
  }
  {
    cgraph_char_t kbuf[32];
    cgraph_size_t klen = (cgraph_size_t)cgraph_file_snprintf(kbuf, sizeof(kbuf),
                                                              "%ld", (long)k);
    TYPE *kv = FUNCTION(NAME, calloc)(DATA_ID, 8);
    if (NULL == kv) {
      goto fail;
    }
    kv = FUNCTION(NAME, initc)(kv, kbuf, klen);
    km = FUNCTION(NAME, _scaled)(kv, wp);
    FUNCTION(NAME, free)(kv);
  }
  {
    TYPE *t10 = FUNCTION(NAME, _ten)(wp);
    ln10 = FUNCTION(NAME, _lnm)(t10, wp);
    FUNCTION(NAME, free)(t10);
  }
  tmp = FUNCTION(NAME, _mulp)(km, ln10, wp);
  if (NULL == tmp) {
    goto fail;
  }
  {
    TYPE *t2 = FUNCTION(NAME, add)(r, tmp, NULL);
    FUNCTION(NAME, free)(r);
    r = FUNCTION(NAME, _atwp)(t2, wp);
  }
fail:
  FUNCTION(NAME, free)(t);
  FUNCTION(NAME, free)(m);
  FUNCTION(NAME, free)(km);
  FUNCTION(NAME, free)(ln10);
  FUNCTION(NAME, free)(tmp);

  return r;
}

/** e^x = sum x^i / i!, at wp digits */
static TYPE *FUNCTION(NAME, _expf)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *f = FUNCTION(NAME, _scaled)(x, wp), *term = NULL, *sum = NULL,
       *i_ = NULL, *one = NULL, *tmp = NULL;
  cgraph_size_t count;
  if (NULL == f) {
    return NULL;
  }
  term = FUNCTION(NAME, _one)(wp);
  sum = FUNCTION(NAME, _one)(wp);
  i_ = FUNCTION(NAME, _one)(wp);
  one = FUNCTION(NAME, _one)(wp);
  if ((NULL == term) || (NULL == sum) || (NULL == i_) || (NULL == one)) {
    goto fail;
  }
  for (count = 0; count < CGRAPH_BIGNUM_SERIES_MAX(wp); count++) {
    /** term = term * f / i; then i += 1 */
    tmp = FUNCTION(NAME, _mulp)(term, f, wp);
    {
      TYPE *t2 = FUNCTION(NAME, _divp)(tmp, i_, wp);
      FUNCTION(NAME, free)(tmp);
      tmp = t2;
    }
    if ((NULL == tmp) || FUNCTION(NAME, _iszero)(tmp)) {
      FUNCTION(NAME, free)(tmp);
      break;
    }
    FUNCTION(NAME, free)(term);
    term = tmp;
    tmp = FUNCTION(NAME, add)(sum, term, NULL);
    FUNCTION(NAME, free)(sum);
    sum = FUNCTION(NAME, _atwp)(tmp, wp);
    tmp = FUNCTION(NAME, add)(i_, one, NULL);
    FUNCTION(NAME, free)(i_);
    i_ = FUNCTION(NAME, _atwp)(tmp, wp);
  }
fail:
  FUNCTION(NAME, free)(f);
  FUNCTION(NAME, free)(term);
  FUNCTION(NAME, free)(i_);
  FUNCTION(NAME, free)(one);

  return sum;
}

/** e^x for any x: e^x = e^k * e^f with k = trunc(x), f in (-1, 1) */
static TYPE *FUNCTION(NAME, _exp)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *k = FUNCTION(NAME, int)(x, NULL), *f = NULL, *fs = NULL, *e = NULL,
       *one = NULL, *kk = NULL, *r = NULL, *base = NULL, *two = NULL,
       *tmp = NULL;
  cgraph_bool_t neg = CGRAPH_FALSE;
  if (NULL == k) {
    return NULL;
  }
  neg = (CGRAPH_FALSE == k->postive);
  f = FUNCTION(NAME, sub)(x, k, NULL);
  one = FUNCTION(NAME, _one)(wp);
  two = FUNCTION(NAME, _small)(2, wp);
  fs = FUNCTION(NAME, _expf)(f, wp);
  e = FUNCTION(NAME, _expf)(one, wp);
  if ((NULL == f) || (NULL == fs) || (NULL == e) || (NULL == two)) {
    goto fail;
  }
  /** e^k via exponentiation by squaring of e */
  kk = FUNCTION(NAME, copy)(k, CGRAPH_LEN(k));
  kk = FUNCTION(NAME, abs)(kk);
  r = FUNCTION(NAME, _one)(wp);
  base = FUNCTION(NAME, copy)(e, CGRAPH_LEN(e));
  while ((NULL != kk) && (NULL != r) && (NULL != base) &&
         (CGRAPH_FALSE == FUNCTION(NAME, _iszero)(kk))) {
    if (DATA_ONE == (CGRAPH_DATA(kk, 0) & DATA_ONE)) {
      tmp = FUNCTION(NAME, _mulp)(r, base, wp);
      FUNCTION(NAME, free)(r);
      r = tmp;
    }
    tmp = FUNCTION(NAME, _mulp)(base, base, wp);
    FUNCTION(NAME, free)(base);
    base = tmp;
    tmp = FUNCTION(NAME, _divp)(kk, two, wp);
    tmp = FUNCTION(NAME, _trunc)(tmp, 0);
    FUNCTION(NAME, free)(kk);
    kk = tmp;
  }
  if ((NULL != r) && (CGRAPH_TRUE == neg)) {
    tmp = FUNCTION(NAME, _divp)(one, r, wp);
    FUNCTION(NAME, free)(r);
    r = tmp;
  }
  if (NULL != r) {
    tmp = FUNCTION(NAME, _mulp)(r, fs, wp);
    FUNCTION(NAME, free)(r);
    r = tmp;
  }
fail:
  FUNCTION(NAME, free)(k);
  FUNCTION(NAME, free)(f);
  FUNCTION(NAME, free)(fs);
  FUNCTION(NAME, free)(e);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(kk);
  FUNCTION(NAME, free)(base);
  FUNCTION(NAME, free)(two);

  return r;
}

/** sin(x) = x - x^3/(2*3) + x^5/(2*3*4*5) - ... for |x| <= pi/4 */
static TYPE *FUNCTION(NAME, _sin_s)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *t = FUNCTION(NAME, _scaled)(x, wp), *t2 = NULL, *term = NULL,
       *sum = NULL, *nn = NULL, *one = NULL, *two = NULL, *tmp = NULL,
       *d = NULL;
  cgraph_size_t count;
  if (NULL == t) {
    return NULL;
  }
  t2 = FUNCTION(NAME, _mulp)(t, t, wp);
  term = FUNCTION(NAME, copy)(t, CGRAPH_LEN(t));
  sum = FUNCTION(NAME, copy)(t, CGRAPH_LEN(t));
  nn = FUNCTION(NAME, _small)(2, wp);
  one = FUNCTION(NAME, _one)(wp);
  two = FUNCTION(NAME, _small)(2, wp);
  if ((NULL == t2) || (NULL == term) || (NULL == sum) || (NULL == nn) ||
      (NULL == one) || (NULL == two)) {
    goto fail;
  }
  for (count = 0; count < CGRAPH_BIGNUM_SERIES_MAX(wp); count++) {
    /** term = -term * t^2 / (n*(n+1)); then n += 2 */
    {
      TYPE *np1 = FUNCTION(NAME, add)(nn, one, NULL);
      d = FUNCTION(NAME, _mulp)(nn, np1, wp);
      FUNCTION(NAME, free)(np1);
    }
    tmp = FUNCTION(NAME, _mulp)(term, t2, wp);
    {
      TYPE *t3 = FUNCTION(NAME, _divp)(tmp, d, wp);
      FUNCTION(NAME, free)(tmp);
      tmp = t3;
    }
    tmp = FUNCTION(NAME, opp)(tmp);
    FUNCTION(NAME, free)(d);
    if ((NULL == tmp) || FUNCTION(NAME, _iszero)(tmp)) {
      FUNCTION(NAME, free)(tmp);
      break;
    }
    FUNCTION(NAME, free)(term);
    term = tmp;
    tmp = FUNCTION(NAME, add)(sum, term, NULL);
    FUNCTION(NAME, free)(sum);
    sum = FUNCTION(NAME, _atwp)(tmp, wp);
    tmp = FUNCTION(NAME, add)(nn, two, NULL);
    FUNCTION(NAME, free)(nn);
    nn = FUNCTION(NAME, _atwp)(tmp, wp);
  }
fail:
  FUNCTION(NAME, free)(t);
  FUNCTION(NAME, free)(t2);
  FUNCTION(NAME, free)(term);
  FUNCTION(NAME, free)(nn);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(two);

  return sum;
}

/** cos(x) = 1 - x^2/(1*2) + x^4/(1*2*3*4) - ... for |x| <= pi/4 */
static TYPE *FUNCTION(NAME, _cos_s)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *t = FUNCTION(NAME, _scaled)(x, wp), *t2 = NULL, *term = NULL,
       *sum = NULL, *nn = NULL, *one = NULL, *two = NULL, *tmp = NULL,
       *d = NULL;
  cgraph_size_t count;
  if (NULL == t) {
    return NULL;
  }
  t2 = FUNCTION(NAME, _mulp)(t, t, wp);
  term = FUNCTION(NAME, _one)(wp);
  sum = FUNCTION(NAME, _one)(wp);
  nn = FUNCTION(NAME, _small)(1, wp);
  one = FUNCTION(NAME, _one)(wp);
  two = FUNCTION(NAME, _small)(2, wp);
  if ((NULL == t2) || (NULL == term) || (NULL == sum) || (NULL == nn) ||
      (NULL == one) || (NULL == two)) {
    goto fail;
  }
  for (count = 0; count < CGRAPH_BIGNUM_SERIES_MAX(wp); count++) {
    /** term = -term * t^2 / (n*(n+1)); then n += 2 */
    {
      TYPE *np1 = FUNCTION(NAME, add)(nn, one, NULL);
      d = FUNCTION(NAME, _mulp)(nn, np1, wp);
      FUNCTION(NAME, free)(np1);
    }
    tmp = FUNCTION(NAME, _mulp)(term, t2, wp);
    {
      TYPE *t3 = FUNCTION(NAME, _divp)(tmp, d, wp);
      FUNCTION(NAME, free)(tmp);
      tmp = t3;
    }
    tmp = FUNCTION(NAME, opp)(tmp);
    FUNCTION(NAME, free)(d);
    if ((NULL == tmp) || FUNCTION(NAME, _iszero)(tmp)) {
      FUNCTION(NAME, free)(tmp);
      break;
    }
    FUNCTION(NAME, free)(term);
    term = tmp;
    tmp = FUNCTION(NAME, add)(sum, term, NULL);
    FUNCTION(NAME, free)(sum);
    sum = FUNCTION(NAME, _atwp)(tmp, wp);
    tmp = FUNCTION(NAME, add)(nn, two, NULL);
    FUNCTION(NAME, free)(nn);
    nn = FUNCTION(NAME, _atwp)(tmp, wp);
  }
fail:
  FUNCTION(NAME, free)(t);
  FUNCTION(NAME, free)(t2);
  FUNCTION(NAME, free)(term);
  FUNCTION(NAME, free)(nn);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(two);

  return sum;
}

/** sin(x) or cos(x) with range reduction to [0, pi/4], at wp digits */
static TYPE *FUNCTION(NAME, _sincos)(const TYPE *x, const cgraph_size_t wp,
                                     const cgraph_bool_t want_sin) {
  TYPE *z = FUNCTION(NAME, _scaled)(x, wp), *pi2 = NULL, *n = NULL,
       *m = NULL, *r = NULL, *q = NULL, *qk = NULL, *t = NULL, *st = NULL,
       *ct = NULL, *tmp = NULL;
  cgraph_int_t ss = 1, cc = 1;
  cgraph_bool_t swap = CGRAPH_FALSE;
  if (NULL == z) {
    return NULL;
  }
  {
    TYPE *piv = FUNCTION(NAME, _pi)(wp);
    TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
    pi2 = FUNCTION(NAME, _mulp)(piv, s2, wp);
    FUNCTION(NAME, free)(piv);
    FUNCTION(NAME, free)(s2);
  }
  if (NULL == pi2) {
    goto fail;
  }
  n = FUNCTION(NAME, idiv)(z, pi2, NULL);
  m = FUNCTION(NAME, _mulp)(n, pi2, wp);
  r = FUNCTION(NAME, _atwp)(FUNCTION(NAME, sub)(z, m, NULL), wp);
  if ((NULL != r) && (CGRAPH_FALSE == r->postive)) {
    tmp = FUNCTION(NAME, add)(r, pi2, NULL);
    FUNCTION(NAME, free)(r);
    r = FUNCTION(NAME, _atwp)(tmp, wp);
  }
  {
    TYPE *s8 = FUNCTION(NAME, _small)(8, wp);
    q = FUNCTION(NAME, _divp)(pi2, s8, wp);
    FUNCTION(NAME, free)(s8);
  }
  if ((NULL == r) || (NULL == q)) {
    goto fail;
  }
  {
    cgraph_int_t k;
    for (k = 1; (k <= 7) && (NULL == t); k++) {
      TYPE *sk = FUNCTION(NAME, _small)((cgraph_size_t)k, wp);
      qk = FUNCTION(NAME, _mulp)(q, sk, wp);
      FUNCTION(NAME, free)(sk);
      if (NULL == qk) {
        break;
      }
      if (0 >= FUNCTION(NAME, _datcmp)(r, qk)) {
        FUNCTION(NAME, free)(qk);
        break;
      }
      FUNCTION(NAME, free)(qk);
      qk = NULL;
    }
    /** r > k*q: build t in [0, q] and the sign/swap mapping */
    switch (k) {
      case 1:
        t = FUNCTION(NAME, copy)(r, CGRAPH_LEN(r));
        break;
      case 2: {
        TYPE *sk = FUNCTION(NAME, _small)(2, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(qk2, r, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        swap = CGRAPH_TRUE;
        break;
      }
      case 3: {
        TYPE *sk = FUNCTION(NAME, _small)(3, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(r, qk2, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        cc = -1;
        swap = CGRAPH_TRUE;
        break;
      }
      case 4: {
        TYPE *sk = FUNCTION(NAME, _small)(4, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(qk2, r, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        cc = -1;
        break;
      }
      case 5: {
        TYPE *sk = FUNCTION(NAME, _small)(5, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(r, qk2, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        ss = -1;
        cc = -1;
        break;
      }
      case 6: {
        TYPE *sk = FUNCTION(NAME, _small)(6, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(qk2, r, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        ss = -1;
        cc = -1;
        swap = CGRAPH_TRUE;
        break;
      }
      case 7: {
        TYPE *sk = FUNCTION(NAME, _small)(7, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, sk, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(r, qk2, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(sk);
        ss = -1;
        swap = CGRAPH_TRUE;
        break;
      }
      default: {
        TYPE *s8 = FUNCTION(NAME, _small)(8, wp);
        TYPE *qk2 = FUNCTION(NAME, _mulp)(q, s8, wp);
        TYPE *d2 = FUNCTION(NAME, sub)(qk2, r, NULL);
        t = FUNCTION(NAME, _atwp)(d2, wp);
        FUNCTION(NAME, free)(qk2);
        FUNCTION(NAME, free)(s8);
        ss = -1;
        break;
      }
    }
  }
fail:
  if (NULL != t) {
    st = FUNCTION(NAME, _sin_s)(t, wp);
    ct = FUNCTION(NAME, _cos_s)(t, wp);
    if (CGRAPH_TRUE == swap) {
      tmp = st;
      st = ct;
      ct = tmp;
    }
    if ((NULL != st) && (0 > ss)) {
      st = FUNCTION(NAME, opp)(st);
    }
    if ((NULL != ct) && (0 > cc)) {
      ct = FUNCTION(NAME, opp)(ct);
    }
  }
  tmp = (CGRAPH_TRUE == want_sin) ? st : ct;
  FUNCTION(NAME, free)((CGRAPH_TRUE == want_sin) ? ct : st);
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(pi2);
  FUNCTION(NAME, free)(n);
  FUNCTION(NAME, free)(m);
  FUNCTION(NAME, free)(r);
  FUNCTION(NAME, free)(q);
  FUNCTION(NAME, free)(t);

  return tmp;
}

/** sqrt via Newton iteration, at wp digits */
static TYPE *FUNCTION(NAME, _sqrt_s)(const TYPE *x, const cgraph_size_t wp) {
  TYPE *z = FUNCTION(NAME, _scaled)(x, wp), *y = NULL, *half = NULL, *q = NULL,
       *tmp = NULL, *ny = NULL;
  cgraph_size_t count;
  if (NULL == z) {
    return NULL;
  }
  if (CGRAPH_TRUE == FUNCTION(NAME, _iszero)(z)) {
    return z;
  }
  y = FUNCTION(NAME, _one)(wp);
  {
    TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
    half = FUNCTION(NAME, _divp)(y, s2, wp);
    FUNCTION(NAME, free)(s2);
  }
  if ((NULL == y) || (NULL == half)) {
    FUNCTION(NAME, free)(z);
    FUNCTION(NAME, free)(y);
    FUNCTION(NAME, free)(half);

    return NULL;
  }
  for (count = 0; count < 1000; count++) {
    q = FUNCTION(NAME, _divp)(z, y, wp);
    if (NULL == q) {
      break;
    }
    tmp = FUNCTION(NAME, _atwp)(FUNCTION(NAME, add)(q, y, NULL), wp);
    FUNCTION(NAME, free)(q);
    ny = FUNCTION(NAME, _mulp)(tmp, half, wp);
    FUNCTION(NAME, free)(tmp);
    if ((NULL == ny) || (CGRAPH_TRUE == FUNCTION(NAME, eq)(ny, y))) {
      FUNCTION(NAME, free)(ny);
      break;
    }
    FUNCTION(NAME, free)(y);
    y = ny;
  }
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(half);

  return y;
}

TYPE *FUNCTION(NAME, pi)(const cgraph_size_t size) {
  TYPE *cthis = FUNCTION(NAME, _pi)(size + CGRAPH_BIGNUM_SERIES_GUARD);
  if (NULL != cthis) {
    cthis = FUNCTION(NAME, _trunc)(cthis, size);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, ceil)(const TYPE *x, TYPE *y) {
  cgraph_size_t int_len, i;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE carry;
  if (NULL == x) {
    return y;
  }
  int_len = x->len - x->point;
  if (CGRAPH_SIZE(y) < int_len + 1) {
    y = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), int_len + 1,
                                &error);
  }
  if ((NULL == y) || (CGRAPH_FALSE != error)) {
    return y;
  }
  carry = (((CGRAPH_TRUE == x->postive) && (0 < x->point)) ? 1 : 0);
  y->postive = x->postive;
  y->point = 0;
  for (y->len = 0, i = x->point; i < x->len; i++, y->len++) {
    y->data[y->len] = x->data[i] + carry;
    if (y->data[y->len] > DATA_MAX) {
      y->data[y->len] = DATA_MIN;
      carry = 1;
    } else {
      carry = 0;
    }
  }
  if (0 < carry) {
    y->data[y->len++] = carry;
  }
  if ((y->len == 1) && (0 == y->data[0])) {
    y->postive = CGRAPH_TRUE;
  }

  return y;
}

TYPE *FUNCTION(NAME, floor)(const TYPE *x, TYPE *y) {
  cgraph_size_t int_len, i;
  cgraph_bool_t error = CGRAPH_FALSE;
  DATA_TYPE carry;
  if (NULL == x) {
    return y;
  }
  int_len = x->len - x->point;
  if (CGRAPH_SIZE(y) < int_len + 1) {
    y = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), int_len + 1,
                                &error);
  }
  if ((NULL == y) || (CGRAPH_FALSE != error)) {
    return y;
  }
  carry = (((CGRAPH_FALSE == x->postive) && (0 < x->point)) ? 1 : 0);
  y->postive = x->postive;
  y->point = 0;
  for (y->len = 0, i = x->point; i < x->len; i++, y->len++) {
    y->data[y->len] = x->data[i] + carry;
    if (y->data[y->len] > DATA_MAX) {
      y->data[y->len] = DATA_MIN;
      carry = 1;
    } else {
      carry = 0;
    }
  }
  if (0 < carry) {
    y->data[y->len++] = carry;
  }
  if ((y->len == 1) && (0 == y->data[0])) {
    y->postive = CGRAPH_TRUE;
  }

  return y;
}

/**
 * @brief x modulo y: r = x - y * trunc(x/y), sign follows the dividend
 */
TYPE *FUNCTION(NAME, mod)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *q = NULL, *t = NULL;
  if ((NULL == x) || (NULL == y) ||
      ((1 == y->len) && (DATA_ZERO == CGRAPH_DATA(y, 0)))) {
    return FUNCTION(NAME, fmt)(z);
  }
  q = FUNCTION(NAME, idiv)(x, y, q);
  if (NULL == q) {
    goto fail;
  }
  t = FUNCTION(NAME, mul)(q, y, t);
  if (NULL == t) {
    goto fail;
  }
  z = FUNCTION(NAME, sub)(x, t, z);
fail:
  FUNCTION(NAME, free)(q);
  FUNCTION(NAME, free)(t);

  return FUNCTION(NAME, fmt)(z);
}

/**
 * @brief unary transcendental functions
 *
 * The result keeps (x->point + intx_len) fractional digits, truncated
 * toward zero; each series runs at that precision plus guard digits.
 */
TYPE *FUNCTION(NAME, sin)(const TYPE *x, TYPE *y) {
  if (NULL != x) {
    y = FUNCTION(NAME, _finish)(
        FUNCTION(NAME, _sincos)(x, FUNCTION(NAME, _fpoint)(x) +
                                      CGRAPH_BIGNUM_SERIES_GUARD,
                                CGRAPH_TRUE),
        FUNCTION(NAME, _fpoint)(x), y);
  }

  return y;
}

TYPE *FUNCTION(NAME, cos)(const TYPE *x, TYPE *y) {
  if (NULL != x) {
    y = FUNCTION(NAME, _finish)(
        FUNCTION(NAME, _sincos)(x, FUNCTION(NAME, _fpoint)(x) +
                                      CGRAPH_BIGNUM_SERIES_GUARD,
                                CGRAPH_FALSE),
        FUNCTION(NAME, _fpoint)(x), y);
  }

  return y;
}

TYPE *FUNCTION(NAME, tan)(const TYPE *x, TYPE *y) {
  cgraph_size_t wp;
  TYPE *st, *ct, *t;
  if (NULL == x) {
    return y;
  }
  wp = FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD;
  st = FUNCTION(NAME, _sincos)(x, wp, CGRAPH_TRUE);
  ct = NULL;
  t = NULL;
  if (NULL == st) {
    goto fail;
  }
  ct = FUNCTION(NAME, _sincos)(x, wp, CGRAPH_FALSE);
  if ((NULL != ct) && (CGRAPH_FALSE == FUNCTION(NAME, _iszero)(ct))) {
    t = FUNCTION(NAME, _divp)(st, ct, wp);
  }
fail:
  FUNCTION(NAME, free)(st);
  FUNCTION(NAME, free)(ct);
  y = FUNCTION(NAME, _finish)(t, FUNCTION(NAME, _fpoint)(x), y);

  return y;
}

TYPE *FUNCTION(NAME, asin)(const TYPE *x, TYPE *y) {
  cgraph_size_t wp;
  TYPE *z, *one, *x2, *d, *s, *q, *t;
  if ((NULL == x) || (CGRAPH_TRUE != x->postive)) {
    return y;
  }
  wp = FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD;
  z = FUNCTION(NAME, _scaled)(x, wp);
  one = NULL;
  x2 = NULL;
  d = NULL;
  s = NULL;
  q = NULL;
  t = NULL;
  one = FUNCTION(NAME, _one)(wp);
  if ((NULL == z) || (NULL == one) ||
      (0 < FUNCTION(NAME, _datcmp)(z, one))) {
    goto fail;
  }
  if (0 == FUNCTION(NAME, _datcmp)(z, one)) {
    /** asin(1) = pi/2 exactly */
    TYPE *piv = FUNCTION(NAME, _pi)(wp);
    TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
    t = FUNCTION(NAME, _divp)(piv, s2, wp);
    FUNCTION(NAME, free)(piv);
    FUNCTION(NAME, free)(s2);
  } else {
    x2 = FUNCTION(NAME, _mulp)(z, z, wp);
    d = FUNCTION(NAME, _trunc)(FUNCTION(NAME, sub)(one, x2, NULL), wp);
    s = FUNCTION(NAME, _sqrt_s)(d, wp);
    q = FUNCTION(NAME, _divp)(z, s, wp);
    t = FUNCTION(NAME, _atan)(q, wp);
  }
fail:
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(x2);
  FUNCTION(NAME, free)(d);
  FUNCTION(NAME, free)(s);
  FUNCTION(NAME, free)(q);
  y = FUNCTION(NAME, _finish)(t, FUNCTION(NAME, _fpoint)(x), y);

  return y;
}

TYPE *FUNCTION(NAME, acos)(const TYPE *x, TYPE *y) {
  cgraph_size_t wp;
  TYPE *z, *one, *x2, *d, *s, *q, *a, *t;
  if ((NULL == x) || (CGRAPH_TRUE != x->postive)) {
    return y;
  }
  wp = FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD;
  z = FUNCTION(NAME, _scaled)(x, wp);
  one = NULL;
  x2 = NULL;
  d = NULL;
  s = NULL;
  q = NULL;
  a = NULL;
  t = NULL;
  one = FUNCTION(NAME, _one)(wp);
  if ((NULL == z) || (NULL == one) ||
      (0 < FUNCTION(NAME, _datcmp)(z, one))) {
    goto fail;
  }
  if (0 == FUNCTION(NAME, _datcmp)(z, one)) {
    /** acos(1) = 0 exactly */
    t = FUNCTION(NAME, calloc)(DATA_ID, wp + 1);
    if (NULL == t) {
      goto fail;
    }
    cgraph_memset(t->data, DATA_ZERO, wp + 1);
    t->postive = CGRAPH_TRUE;
    t->len = wp + 1;
    t->point = wp;
  } else {
    x2 = FUNCTION(NAME, _mulp)(z, z, wp);
    d = FUNCTION(NAME, _trunc)(FUNCTION(NAME, sub)(one, x2, NULL), wp);
    s = FUNCTION(NAME, _sqrt_s)(d, wp);
    q = FUNCTION(NAME, _divp)(z, s, wp);
    a = FUNCTION(NAME, _atan)(q, wp);
    {
      TYPE *piv = FUNCTION(NAME, _pi)(wp);
      TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
      TYPE *q2 = FUNCTION(NAME, _divp)(piv, s2, wp);
      FUNCTION(NAME, free)(piv);
      FUNCTION(NAME, free)(s2);
      FUNCTION(NAME, free)(q);
      q = q2;
    }
    t = FUNCTION(NAME, _trunc)(FUNCTION(NAME, sub)(q, a, NULL), wp);
  }
fail:
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(x2);
  FUNCTION(NAME, free)(d);
  FUNCTION(NAME, free)(s);
  FUNCTION(NAME, free)(q);
  FUNCTION(NAME, free)(a);
  y = FUNCTION(NAME, _finish)(t, FUNCTION(NAME, _fpoint)(x), y);

  return y;
}

TYPE *FUNCTION(NAME, atan)(const TYPE *x, TYPE *y) {
  if (NULL != x) {
    y = FUNCTION(NAME, _finish)(
        FUNCTION(NAME, _atan)(
            x, FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD),
        FUNCTION(NAME, _fpoint)(x), y);
  }

  return y;
}

TYPE *FUNCTION(NAME, log)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (CGRAPH_TRUE == x->postive) &&
      (CGRAPH_FALSE == FUNCTION(NAME, _iszero)(x))) {
    y = FUNCTION(NAME, _finish)(
        FUNCTION(NAME, _ln)(
            x, FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD),
        FUNCTION(NAME, _fpoint)(x), y);
  }

  return y;
}

TYPE *FUNCTION(NAME, log2)(const TYPE *x, TYPE *y) {
  cgraph_size_t wp;
  TYPE *lx, *l2, *t;
  if ((NULL == x) || (CGRAPH_TRUE != x->postive) ||
      (CGRAPH_FALSE != FUNCTION(NAME, _iszero)(x))) {
    return y;
  }
  wp = FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD;
  lx = FUNCTION(NAME, _ln)(x, wp);
  l2 = NULL;
  t = NULL;
  {
    TYPE *s2 = FUNCTION(NAME, _small)(2, wp);
    l2 = FUNCTION(NAME, _ln)(s2, wp);
    FUNCTION(NAME, free)(s2);
  }
  if ((NULL == lx) || (NULL == l2)) {
    goto fail;
  }
  t = FUNCTION(NAME, _divp)(lx, l2, wp);
fail:
  FUNCTION(NAME, free)(lx);
  FUNCTION(NAME, free)(l2);
  y = FUNCTION(NAME, _finish)(t, FUNCTION(NAME, _fpoint)(x), y);

  return y;
}

TYPE *FUNCTION(NAME, log10)(const TYPE *x, TYPE *y) {
  cgraph_size_t wp;
  TYPE *lx, *l10, *t;
  if ((NULL == x) || (CGRAPH_TRUE != x->postive) ||
      (CGRAPH_FALSE != FUNCTION(NAME, _iszero)(x))) {
    return y;
  }
  wp = FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD;
  lx = FUNCTION(NAME, _ln)(x, wp);
  l10 = NULL;
  t = NULL;
  {
    TYPE *t10 = FUNCTION(NAME, _ten)(wp);
    l10 = FUNCTION(NAME, _lnm)(t10, wp);
    FUNCTION(NAME, free)(t10);
  }
  if ((NULL == lx) || (NULL == l10)) {
    goto fail;
  }
  t = FUNCTION(NAME, _divp)(lx, l10, wp);
fail:
  FUNCTION(NAME, free)(lx);
  FUNCTION(NAME, free)(l10);
  y = FUNCTION(NAME, _finish)(t, FUNCTION(NAME, _fpoint)(x), y);

  return y;
}

TYPE *FUNCTION(NAME, exp)(const TYPE *x, TYPE *y) {
  if (NULL != x) {
    y = FUNCTION(NAME, _finish)(
        FUNCTION(NAME, _exp)(
            x, FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD),
        FUNCTION(NAME, _fpoint)(x), y);
  }

  return y;
}

TYPE *FUNCTION(NAME, sqrt)(const TYPE *x, TYPE *y) {
  if ((NULL == x) || (CGRAPH_TRUE != x->postive)) {
    return y;
  }
  if (CGRAPH_TRUE == FUNCTION(NAME, _iszero)(x)) {
    TYPE *t = FUNCTION(NAME, calloc)(DATA_ID, 1);
    if (NULL == t) {
      return FUNCTION(NAME, _finish)(t, 0, y);
    }
    CGRAPH_DATA(t, 0) = DATA_ZERO;
    t->postive = CGRAPH_TRUE;
    t->len = 1;
    t->point = 0;
    return FUNCTION(NAME, _finish)(t, 0, y);
  }
  return FUNCTION(NAME, _finish)(
      FUNCTION(NAME, _sqrt_s)(
          x, FUNCTION(NAME, _fpoint)(x) + CGRAPH_BIGNUM_SERIES_GUARD),
      FUNCTION(NAME, _fpoint)(x), y);
}

TYPE *FUNCTION(NAME, pow)(const TYPE *x, const TYPE *y, TYPE *z) { return z; }

TYPE *FUNCTION(NAME, sinh)(const TYPE *x, TYPE *y) { return y; }

TYPE *FUNCTION(NAME, cosh)(const TYPE *x, TYPE *y) { return y; }

TYPE *FUNCTION(NAME, tanh)(const TYPE *x, TYPE *y) { return y; }
