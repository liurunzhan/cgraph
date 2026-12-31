#include "cgraph_base.h"
#include "cgraph_int8.h"

/** object cgraph_bigint_t header */
#include "cgraph_bigint.h"


#define CGRAPH_CBUF_SIZE CGRAPH_BIGINT_CBUF_SIZE
#define CGRAPH_CBUF_PTR cgraph_cbuf_ptr
#include "template_cbuf.ct"

/** effective magnitude length (most-significant zero bytes are ignored) */
static cgraph_size_t FUNCTION(NAME, _maglen)(const TYPE *x) {
  cgraph_size_t len = ((NULL != x) && (0 < x->len)) ? x->len : 0;
  while ((1 < len) && (DATA_ZERO == x->data[len - 1])) {
    len -= 1;
  }

  return len;
}

/**
 * @brief Internal helper for magzero for cgraph_bigint_t
 */
static cgraph_bool_t FUNCTION(NAME, _magzero)(const TYPE *x) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  cgraph_size_t i;
  if ((NULL == x) || (0 >= x->len)) {
    return flag;
  }
  for (i = 0; i < x->len; i++) {
    if (DATA_ZERO != x->data[i]) {
      flag = CGRAPH_FALSE;
      break;
    }
  }

  return flag;
}

/** compare the magnitudes of x and y: -1 for x<y, 0 for equal, 1 for x>y */
static cgraph_int_t FUNCTION(NAME, _magcmp)(const TYPE *x, const TYPE *y) {
  cgraph_size_t lx = FUNCTION(NAME, _maglen)(x),
                ly = FUNCTION(NAME, _maglen)(y), i;
  if (lx != ly) {
    return (lx < ly) ? -1 : 1;
  }
  for (i = lx; 0 < i; i--) {
    if (x->data[i - 1] != y->data[i - 1]) {
      return (x->data[i - 1] < y->data[i - 1]) ? -1 : 1;
    }
  }

  return 0;
}

/**
 * @brief Internal helper for setzero for cgraph_bigint_t
 */
static TYPE *FUNCTION(NAME, _setzero)(TYPE *z) {
  z->data[0] = DATA_ZERO;
  z->len = 1;
  z->postive = CGRAPH_TRUE;

  return z;
}

/** add the magnitudes of x and y into z (z capacity >= max len + 1) */
static TYPE *FUNCTION(NAME, _magadd)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t i, lx = (NULL != x) ? x->len : 0,
                ly = (NULL != y) ? y->len : 0, len = CGRAPH_MAX(lx, ly);
  cgraph_int_t sum, carry = 0;
  for (i = 0; i < len; i++) {
    sum = carry;
    if (i < lx) {
      sum += x->data[i];
    }
    if (i < ly) {
      sum += y->data[i];
    }
    z->data[i] = (DATA_TYPE)(sum & DATA_MASK);
    carry = sum >> DATA_BITS;
  }
  z->len = len;
  if (0 != carry) {
    z->data[len] = (DATA_TYPE)carry;
    z->len += 1;
  }
  z->postive = CGRAPH_TRUE;
  FUNCTION(NAME, fmt)(z);

  return z;
}

/** subtract the magnitude of y from x (|x| >= |y|) into z */
static TYPE *FUNCTION(NAME, _magsub)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t i, lx = x->len, ly = y->len;
  cgraph_int_t borrow = 0, diff;
  for (i = 0; i < lx; i++) {
    diff = (cgraph_int_t)((i < lx) ? x->data[i] : DATA_ZERO) - borrow -
           (cgraph_int_t)((i < ly) ? y->data[i] : DATA_ZERO);
    if (0 > diff) {
      diff += (cgraph_int_t)(DATA_MAX + 1);
      borrow = 1;
    } else {
      borrow = 0;
    }
    z->data[i] = (DATA_TYPE)diff;
  }
  z->len = lx;
  z->postive = CGRAPH_TRUE;
  FUNCTION(NAME, fmt)(z);

  return z;
}

/** multiply the magnitudes of x and y into z (z capacity >= len(x)+len(y)) */
static TYPE *FUNCTION(NAME, _magmul)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t i, j, k, lx = x->len, ly = y->len, len = lx + ly;
  cgraph_int_t sum, carry;
  cgraph_memset(z->data, DATA_ZERO, len);
  for (i = 0; i < lx; i++) {
    carry = 0;
    for (j = 0; j < ly; j++) {
      sum = z->data[i + j] + x->data[i] * y->data[j] + carry;
      z->data[i + j] = (DATA_TYPE)(sum & DATA_MASK);
      carry = sum >> DATA_BITS;
    }
    for (k = i + ly; (0 < carry) && (k < len); k++) {
      sum = z->data[k] + carry;
      z->data[k] = (DATA_TYPE)(sum & DATA_MASK);
      carry = sum >> DATA_BITS;
    }
  }
  z->len = len;
  z->postive = CGRAPH_TRUE;
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief divide the magnitude of x by y into q and/or r
 *        (q capacity >= len(x), r capacity >= len(y))
 *
 * Knuth Algorithm D: normalize the divisor so that its most significant
 * digit has the top bit set, estimate each quotient digit with two limbs,
 * correct the estimate, then multiply-and-subtract (add back if the
 * estimate was one too large). Complexity O(len(x) * len(y)) with a small
 * constant, replacing the former repeated-subtraction routine that took
 * O(len(x) * len(y) * 2^DATA_BITS) steps in the worst case.
 */
static cgraph_bool_t FUNCTION(NAME, _magdiv)(const TYPE *x, const TYPE *y,
                                             TYPE *q, TYPE *r) {
  const cgraph_size_t base = (cgraph_size_t)DATA_MAX + 1;
  cgraph_size_t lx = FUNCTION(NAME, _maglen)(x),
                ly = FUNCTION(NAME, _maglen)(y), i, j, k;
  cgraph_size_t shift;
  DATA_TYPE *u = NULL, *v = NULL;

  if (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(y)) {
    return CGRAPH_FALSE;
  }
  /* normalization shift: make the top bit of the divisor set */
  shift = DATA_BITS -
          (cgraph_size_t)cgraph_math_abitlen(CGRAPH_DATA(y, ly - 1));
  u = (DATA_TYPE *)cgraph_calloc(lx + 2);
  v = (DATA_TYPE *)cgraph_calloc(ly + 1);
  if ((NULL == u) || (NULL == v)) {
    cgraph_free(u);
    cgraph_free(v);

    return CGRAPH_FALSE;
  }
  /* u = x << shift with one extra leading digit, v = y << shift */
  {
    cgraph_uint_t carry = 0;
    for (i = 0; i < lx; i++) {
      u[i] = (DATA_TYPE)(((cgraph_uint_t)CGRAPH_DATA(x, i) << shift) | carry);
      carry = (cgraph_uint_t)CGRAPH_DATA(x, i) >> (DATA_BITS - shift);
    }
    u[lx] = (DATA_TYPE)carry;
    carry = 0;
    for (i = 0; i < ly; i++) {
      v[i] = (DATA_TYPE)(((cgraph_uint_t)CGRAPH_DATA(y, i) << shift) | carry);
      carry = (cgraph_uint_t)CGRAPH_DATA(y, i) >> (DATA_BITS - shift);
    }
    v[ly] = (DATA_TYPE)carry;
  }
  if (NULL != q) {
    if (lx >= ly) {
      q->len = lx - ly + 1;
    } else {
      CGRAPH_DATA(q, 0) = DATA_ZERO;
      q->len = 1;
    }
    q->postive = CGRAPH_TRUE;
  }
  for (j = (lx >= ly) ? (lx - ly + 1) : 0; 0 < j; j--) {
    const cgraph_size_t jj = j - 1;
    cgraph_uint_t qhat, rhat, numer;
    cgraph_int_t carry, borrow, t;
    /** estimate the quotient digit qhat */
    numer = ((cgraph_uint_t)u[jj + ly] << DATA_BITS) + u[jj + ly - 1];
    qhat = numer / v[ly - 1];
    rhat = numer % v[ly - 1];
    while ((qhat >= base) ||
           ((1 < ly) &&
            (qhat * (cgraph_uint_t)v[ly - 2] >
             ((rhat << DATA_BITS) + u[jj + ly - 2])))) {
      qhat -= 1;
      rhat += v[ly - 1];
      if (rhat >= base) {
        break;
      }
    }
    /** multiply and subtract: u[jj .. jj+ly] -= qhat * v */
    carry = 0;
    borrow = 0;
    for (k = 0; k < ly; k++) {
      cgraph_int_t p = (cgraph_int_t)(qhat * (cgraph_uint_t)v[k]) + carry;
      carry = p >> DATA_BITS;
      p &= (cgraph_int_t)DATA_MASK;
      t = (cgraph_int_t)u[jj + k] - p - borrow;
      if (0 > t) {
        t += (cgraph_int_t)base;
        borrow = 1;
      } else {
        borrow = 0;
      }
      u[jj + k] = (DATA_TYPE)t;
    }
    t = (cgraph_int_t)u[jj + ly] - carry - borrow;
    u[jj + ly] = (DATA_TYPE)(t & (cgraph_int_t)DATA_MASK);
    if (0 > t) {
      /** qhat was one too large: add one divisor back */
      qhat -= 1;
      carry = 0;
      for (k = 0; k < ly; k++) {
        cgraph_int_t s = (cgraph_int_t)u[jj + k] + (cgraph_int_t)v[k] + carry;
        u[jj + k] = (DATA_TYPE)(s & (cgraph_int_t)DATA_MASK);
        carry = s >> DATA_BITS;
      }
      u[jj + ly] =
          (DATA_TYPE)(((cgraph_int_t)u[jj + ly] + carry) & (cgraph_int_t)DATA_MASK);
    }
    if (NULL != q) {
      CGRAPH_DATA(q, jj) = (DATA_TYPE)qhat;
    }
  }
  if (NULL != q) {
    FUNCTION(NAME, fmt)(q);
  }
  if (NULL != r) {
    /** denormalize: r = u >> shift */
    r->len = (0 < ly) ? ly : 1;
    for (k = 0; k < r->len; k++) {
      r->data[k] =
          (DATA_TYPE)(((cgraph_uint_t)u[k] >> shift) |
                      ((0 < shift)
                           ? ((cgraph_uint_t)u[k + 1] << (DATA_BITS - shift))
                           : 0U));
    }
    r->postive = CGRAPH_TRUE;
    FUNCTION(NAME, fmt)(r);
  }
  cgraph_free(u);
  cgraph_free(v);

  return CGRAPH_TRUE;
}

/** template module */
#include "template_data.ct"

/**
 * @brief Print the value to a file stream for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t size;
  if (!CGRAPH_HASDATA(cthis)) {
    return len;
  }
  size = (cthis->len << 2) + cthis->len +
         ((CGRAPH_FALSE == cthis->postive) ? 2 : 1);
  FUNCTION(NAME, bufmem)(size);
  len = FUNCTION(NAME, snprint)(CGRAPH_CBUF_PTR, size, cthis);
  cgraph_file_fputs(CGRAPH_CBUF_PTR, len, fp);
  FUNCTION(NAME, bufdel)();

  return len;
}

/**
 * @brief Print the value in binary form for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, fprintb)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  DATA_TYPE *data;
  if (!CGRAPH_HASDATA(cthis)) {
    return len;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  fputs("0b", fp);
  CGRAPH_LOOP(i, 0, cthis->len)
  CGRAPH_RLOOP(j, DATA_BITS - 1, -1)
  fputc(cgraph_math_dec2hex(0x1U & (*data >> j)), fp);
  CGRAPH_LOOP_END
  data--;
  CGRAPH_LOOP_END
  len = 2 + (cthis->len << DATA_L2BITS);

  return len;
}

/**
 * @brief Print the value in hexadecimal form for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, fprinth)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  DATA_TYPE *data;
  if (!CGRAPH_HASDATA(cthis)) {
    return len;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  fputs("0x", fp);
  CGRAPH_LOOP(i, 1, cthis->len)
  fputc(cgraph_math_dec2hex(0xFU & (*data >> 4)), fp);
  fputc(cgraph_math_dec2hex(0xFU & *data), fp);
  data--;
  CGRAPH_LOOP_END
  len = 2 + (cthis->len << 1);

  return len;
}

/**
 * @brief Format the value into a character buffer for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  TYPE *copy;
  if ((CGRAPH_FALSE == CGRAPH_ISBUF(cbuf, _size)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(cthis))) {
    return len;
  }
  copy = FUNCTION(NAME, copy)(cthis, cthis->len);
  if (CGRAPH_HASDATA(copy)) {
    cgraph_size_t i, start = cthis->len - 1;
    cgraph_int_t num, res;
    if (CGRAPH_FALSE == cthis->postive) {
      _size -= 1;
    }
    while ((0 <= start) && (len < _size)) {
      for (res = 0, i = start; i >= 0; i--) {
        num = copy->data[i] + (res << DATA_BITS);
        res = num % 10;
        copy->data[i] = num / 10;
      }
      cbuf[len++] = res + '0';
      while (0 == copy->data[start]) {
        start--;
      }
    }
    if (0 >= cthis->len) {
      cbuf[len++] = '0';
    }
    if (CGRAPH_FALSE == cthis->postive) {
      cbuf[len++] = '-';
    }
    cbuf[len] = '\0';
    cgraph_strnrev(cbuf, len);
  }
  FUNCTION(NAME, free)(copy);

  return len;
}

/**
 * @brief Format the value in binary form into a buffer for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, snprintb)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  DATA_TYPE *data;
  if ((CGRAPH_FALSE == CGRAPH_ISBUF(cbuf, _size)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(cthis))) {
    return len;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  cbuf[len++] = '0';
  cbuf[len++] = 'b';
  CGRAPH_LOOP(i, 0, cthis->len)
  CGRAPH_RLOOP(j, DATA_BITS - 1, -1)
  cbuf[len++] = cgraph_math_dec2hex(0x1U & (*data >> j));
  if (len >= _size) {
    break;
  }
  CGRAPH_LOOP_END
  if (len >= _size) {
    break;
  }
  data--;
  CGRAPH_LOOP_END
  cbuf[len] = '\0';

  return len;
}

/**
 * @brief Format the value in hexadecimal form into a buffer for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, snprinth)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  DATA_TYPE *data;
  if ((CGRAPH_FALSE == CGRAPH_ISBUF(cbuf, _size)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(cthis))) {
    return len;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  cbuf[len++] = '0';
  cbuf[len++] = 'x';
  CGRAPH_LOOP(i, 1, cthis->len)
  cbuf[len++] = cgraph_math_dec2hex(0xFU & (*data >> 4));
  if (len >= _size) {
    break;
  }
  cbuf[len++] = cgraph_math_dec2hex(0xFU & *data);
  if (len >= _size) {
    break;
  }
  data--;
  CGRAPH_LOOP_END
  cbuf[len] = '\0';

  return len;
}

/**
 * @brief Initialize from a character buffer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, initc)(TYPE *cthis, cgraph_char_t *cbuf,
                            const cgraph_char_t *data,
                            const cgraph_size_t len) {
  cgraph_size_t i, j, start;
  cgraph_int_t num, res;
  if ((NULL == cthis) || (NULL == cbuf) || (NULL == data) || (0 >= len)) {
    return cthis;
  }
  i = 0;
  j = 0;
  start = 0;
  cthis->postive = ('-' == data[i]) ? CGRAPH_FALSE : CGRAPH_TRUE;
  if ('-' == data[i]) {
    i = 1;
  } else if ('+' == data[i]) {
    i = 1;
  }
  for (; i < len; i++, j++) {
    cbuf[j] = data[i] - '0';
  }
  cthis->len = 0;
  while ((start < len) && (cthis->len < cthis->size)) {
    for (res = 0, i = start; i < j; i++) {
      num = cbuf[i] + res * 10;
      res = num & DATA_MAX;
      cbuf[i] = num >> DATA_BITS;
    }
    cthis->data[cthis->len++] = res;
    while (0 == cbuf[start]) {
      start++;
    }
  }

  return cthis;
}

/**
 * @brief Parse a decimal string into a big integer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, atoi)(const cgraph_char_t *data) {
  /* each byte stores up to log10(256) ~ 2.41 decimal digits, so len / 2 + 2
     limbs always suffice */
  cgraph_size_t len = cgraph_strlen(data), size = len / 2 + 2;
  TYPE *cthis = FUNCTION(NAME, calloc)(DATA_ID, size);
  FUNCTION(NAME, bufmem)(len);
  cthis = FUNCTION(NAME, initc)(cthis, CGRAPH_CBUF_PTR, data, len);
  FUNCTION(NAME, bufdel)();

  return FUNCTION(NAME, fmt)(cthis);
}

/**
  @brief BKDR Hash Algorithm
  @brief hash = (hash * 31) + cthis->data[i]
*/
cgraph_size_t FUNCTION(NAME, hash)(const TYPE *cthis) {
  cgraph_size_t hash = USIZE_C(0);
  cgraph_size_t i;
  if (NULL == cthis) {
    return CGRAPH_ABS(hash);
  }
  i = cthis->len - 1;
  hash = cthis->postive;
  for (; i >= 0; i--) {
    hash = hash * 31 + cthis->data[i];
  }
  /** final avalanche mix for a better spread in hash tables */
  hash = ((hash >> 16) ^ hash) * USIZE_C(0x45d9f3b);
  hash = ((hash >> 16) ^ hash) * USIZE_C(0x45d9f3b);
  hash = (hash >> 16) ^ hash;

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE *cthis) {
  return CGRAPH_TEST(CGRAPH_HASDATA(cthis) && (cthis->len <= cthis->size));
}

/**
 * @brief Return the sign bit information for cgraph_bigint_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE *cthis) {
  return ((NULL != cthis) ? cthis->postive : CGRAPH_FALSE);
}

/**
 * @brief Compute the absolute value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, abs)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  cthis->postive = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Return the additive inverse or opposite value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, opp)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  cthis->postive = CGRAPH_NTEST(cthis->postive);

  return cthis;
}

/**
 * @brief Check whether the value is positive for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE *cthis) {
  return ((NULL != cthis) ? cthis->postive : CGRAPH_FALSE);
}

/**
 * @brief Check whether the value is negative for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE *cthis) {
  return ((NULL != cthis) ? CGRAPH_NTEST(cthis->postive) : CGRAPH_FALSE);
}

/**
 * @brief Add two values for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, add)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t size;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == x) || (NULL == y)) {
    return z;
  }
  size = CGRAPH_MAX(x->len, y->len) + 1;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), size, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  if (x->postive == y->postive) {
    FUNCTION(NAME, _magadd)(x, y, z);
    z->postive = x->postive;
  } else {
    cgraph_int_t cmp = FUNCTION(NAME, _magcmp)(x, y);
    if (0 == cmp) {
      FUNCTION(NAME, _setzero)(z);
    } else if (0 < cmp) {
      FUNCTION(NAME, _magsub)(x, y, z);
      z->postive = x->postive;
    } else {
      FUNCTION(NAME, _magsub)(y, x, z);
      z->postive = y->postive;
    }
  }
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief Add one to the big integer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, add1)(TYPE *cthis) {
  cgraph_size_t i;
  cgraph_int_t carry = 1, sum;
  if (NULL == cthis) {
    return cthis;
  }
  if (CGRAPH_TRUE == cthis->postive) {
    for (i = 0; (i < cthis->len) && (1 == carry); i++) {
      sum = cthis->data[i] + carry;
      cthis->data[i] = (DATA_TYPE)(sum & DATA_MASK);
      carry = sum >> DATA_BITS;
    }
    if (0 == carry) {
      return cthis;
    }
    {
      cgraph_size_t old_len = cthis->len;
      cgraph_bool_t error = CGRAPH_FALSE;
      cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size,
                                      old_len + 1, &error);
      if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
        return cthis;
      }
      cthis->data[old_len] = (DATA_TYPE)carry;
      cthis->len = old_len + 1;
    }
    return cthis;
  }
  if (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(cthis)) {
    FUNCTION(NAME, _setzero)(cthis);
    return cthis;
  }
  i = 0;
  while ((i < cthis->len) && (1 == carry)) {
    if (DATA_ZERO != cthis->data[i]) {
      cthis->data[i] -= 1;
      carry = 0;
    } else {
      cthis->data[i] = DATA_MAX;
      i++;
    }
  }
  FUNCTION(NAME, fmt)(cthis);

  return cthis;
}

/**
 * @brief Subtract one value from another for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, sub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE ny;
  TYPE *res = z;
  if (!((NULL != x) && (NULL != y))) {
    return res;
  }
  ny = *y;
  ny.postive =
      (CGRAPH_TRUE == y->postive) ? CGRAPH_FALSE : CGRAPH_TRUE;
  res = FUNCTION(NAME, add)(x, &ny, z);

  return res;
}

/**
 * @brief Subtract one from the big integer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, sub1)(TYPE *cthis) {
  cgraph_size_t i;
  cgraph_int_t borrow = 1;
  if (NULL == cthis) {
    return cthis;
  }
  if (CGRAPH_TRUE == cthis->postive) {
    if (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(cthis)) {
      cthis->data[0] = DATA_ONE;
      cthis->len = 1;
      cthis->postive = CGRAPH_FALSE;
      return cthis;
    }
    for (i = 0; (i < cthis->len) && (1 == borrow); i++) {
      if (DATA_ZERO != cthis->data[i]) {
        cthis->data[i] -= 1;
        borrow = 0;
      } else {
        cthis->data[i] = DATA_MAX;
      }
    }
    FUNCTION(NAME, fmt)(cthis);
    return cthis;
  }
  {
    cgraph_int_t carry = 1, sum;
    for (i = 0; (i < cthis->len) && (1 == carry); i++) {
      sum = cthis->data[i] + carry;
      cthis->data[i] = (DATA_TYPE)(sum & DATA_MASK);
      carry = sum >> DATA_BITS;
    }
    if (0 < carry) {
      cgraph_size_t old_len = cthis->len;
      cgraph_bool_t error = CGRAPH_FALSE;
      cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size,
                                      old_len + 1, &error);
      if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
        return cthis;
      }
      cthis->data[old_len] = (DATA_TYPE)carry;
      cthis->len = old_len + 1;
    }
  }

  return cthis;
}

/**
 * @brief Multiply two values for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, mul)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t len;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == x) || (NULL == y)) {
    return z;
  }
  len = FUNCTION(NAME, _maglen)(x) + FUNCTION(NAME, _maglen)(y);
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  FUNCTION(NAME, _magmul)(x, y, z);
  z->postive = CGRAPH_TEST(x->postive == y->postive);
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief Multiply the value by two for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, mul2)(TYPE *cthis) {
  return FUNCTION(NAME, shl)(cthis, 1);
}

/**
 * @brief Divide one value by another for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, div)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t len;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == x) || (NULL == y) ||
      (CGRAPH_FALSE != FUNCTION(NAME, _magzero)(y))) {
    return z;
  }
  len = FUNCTION(NAME, _maglen)(x);
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  if (CGRAPH_FALSE == FUNCTION(NAME, _magdiv)(x, y, z, NULL)) {
    return z;
  }
  z->postive = CGRAPH_TEST(x->postive == y->postive);
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief Divide the value by two for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, div2)(TYPE *cthis) {
  return FUNCTION(NAME, shr)(cthis, 1);
}

/**
 * @brief Compute the remainder of a division for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, mod)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t len;
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == x) || (NULL == y) ||
      (CGRAPH_FALSE != FUNCTION(NAME, _magzero)(y))) {
    return z;
  }
  len = FUNCTION(NAME, _maglen)(y);
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  if (CGRAPH_FALSE == FUNCTION(NAME, _magdiv)(x, y, NULL, z)) {
    return z;
  }
  z->postive = x->postive;
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief Compare two values for equality for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  if (NULL == x) {
    return (NULL == y) ? CGRAPH_TRUE : CGRAPH_FALSE;
  }
  if (NULL == y) {
    return CGRAPH_FALSE;
  }
  if ((CGRAPH_TRUE == FUNCTION(NAME, _magzero)(x)) &&
      (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(y))) {
    return CGRAPH_TRUE;
  }
  if (x->postive == y->postive) {
    return CGRAPH_TEST(0 == FUNCTION(NAME, _magcmp)(x, y));
  }

  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the first value is greater than the second for
 *        cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, gt)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_bool_t xneg, yneg;
  cgraph_int_t cmp;
  if (NULL == x) {
    return flag;
  }
  if (NULL == y) {
    return CGRAPH_TRUE;
  }
  xneg = (CGRAPH_FALSE == x->postive) &&
         (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(x));
  yneg = (CGRAPH_FALSE == y->postive) &&
         (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(y));
  if (xneg != yneg) {
    flag = (CGRAPH_TRUE == yneg) ? CGRAPH_TRUE : CGRAPH_FALSE;
  } else {
    cmp = FUNCTION(NAME, _magcmp)(x, y);
    flag = (CGRAPH_TRUE == xneg) ? CGRAPH_TEST(0 > cmp)
                                 : CGRAPH_TEST(0 < cmp);
  }

  return flag;
}

/**
 * @brief Normalize the representation of the value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, fmt)(TYPE *cthis) {
  DATA_TYPE *data;
  if (NULL == cthis) {
    return cthis;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  for (; (DATA_ZERO == *data) && (1 < cthis->len); data--, cthis->len--) {
  }
  if (!(DATA_ZERO == *data)) {
    return cthis;
  }
  cthis->postive = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief
 */
TYPE *FUNCTION(NAME, unit)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  CGRAPH_DATA(cthis, 0) = DATA_ONE;
  cthis->len = 1;

  return cthis;
}

/**
 * @brief Return the reciprocal unit value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, unit_inv)(TYPE *cthis) {
  return FUNCTION(NAME, unit)(cthis);
}

/**
 * @brief Shift the value left by the given count for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, shl)(TYPE *cthis, const cgraph_size_t len) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_size_t bytes, byte, byte_right, j, i;
  if ((NULL == cthis) || (0 >= len)) {
    return cthis;
  }
  bytes = FUNCTION(DATA_NAME, bitfloor)(len);
  byte = FUNCTION(DATA_NAME, bitmod)(len);
  byte_right = DATA_BITS - byte;
  cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size,
                                  cthis->len + bytes + 1, &flag);
  if (CGRAPH_FALSE != flag) {
    return cthis;
  }
  j = cthis->len - 1;
  i = cthis->len + bytes;
  cthis->data[i] = cthis->data[j] >> byte_right;
  if (DATA_ZERO != cthis->data[i]) {
    cthis->len += 1;
  }
  for (i--; j > 0; i--, j--) {
    cthis->data[i] =
        (cthis->data[j] << byte) | (cthis->data[j - 1] >> byte_right);
  }
  cthis->data[i] = cthis->data[j] << byte;
  cgraph_memset(CGRAPH_DATA_HADDR(cthis), DATA_ZERO, i);
  cthis->len += bytes;

  return cthis;
}

/**
 * @brief Shift the value right by the given count for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, shr)(TYPE *cthis, const cgraph_size_t len) {
  cgraph_size_t bytes, byte, byte_left;
  cgraph_size_t i, j, _len;
  DATA_TYPE msk;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) || (0 >= len)) {
    return cthis;
  }
  bytes = FUNCTION(DATA_NAME, bitfloor)(len);
  byte = FUNCTION(DATA_NAME, bitmod)(len);
  byte_left = DATA_BITS - byte;
  i = 0;
  j = bytes;
  _len = cthis->len - 1;
  msk = ~(-1U << byte);
  for (; j < _len; i++, j++) {
    cthis->data[i] =
        (cthis->data[j] >> byte) | ((cthis->data[j + 1] & msk) << byte_left);
  }
  cthis->data[i] = cthis->data[j] >> byte;
  if (DATA_ZERO == cthis->data[i]) {
    cthis->len -= 1;
  }
  cthis->len -= bytes;
  if (!(0 >= cthis->len)) {
    return cthis;
  }
  cthis->len = 1;
  CGRAPH_DATA(cthis, 0) = 0;
  cthis->postive = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Reverse the order of all bits for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, swapbit1)(TYPE *cthis) {
  cgraph_size_t i, j;
  DATA_TYPE byte;
  if (NULL == cthis) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i++, j--) {
    byte = cthis->data[i];
    cthis->data[i] = cgraph_int8_swapbit1(cthis->data[j]);
    cthis->data[j] = cgraph_int8_swapbit1(byte);
  }
  if (i != j) {
    return cthis;
  }
  cthis->data[i] = cgraph_int8_swapbit1(cthis->data[i]);

  return cthis;
}

/**
 * @brief Reverse the order of bytes for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, swapbit8)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (NULL == cthis) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i++, j--) {
    DATA_SWAP(cthis->data[i], cthis->data[j]);
  }

  return cthis;
}

/**
 * @brief Reverse the order of 16-bit units for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, swapbit16)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (NULL == cthis) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i += 2, j -= 2) {
    DATA_SWAP(cthis->data[i], cthis->data[j - 1]);
    DATA_SWAP(cthis->data[i + 1], cthis->data[j]);
  }

  return cthis;
}

/**
 * @brief Reverse the order of 32-bit units for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, swapbit32)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (NULL == cthis) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i += 4, j -= 4) {
    DATA_SWAP(cthis->data[i], cthis->data[j - 3]);
    DATA_SWAP(cthis->data[i + 1], cthis->data[j - 2]);
    DATA_SWAP(cthis->data[i + 2], cthis->data[j - 1]);
    DATA_SWAP(cthis->data[i + 3], cthis->data[j]);
  }

  return cthis;
}

/**
 * @brief Return the significant bit length for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, abitlen)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (NULL == cthis) {
    return len;
  }
  len = (2 < cthis->len)
            ? (((cthis->len - 1) * DATA_BITS) +
               cgraph_math_abitlen(CGRAPH_DATA(cthis, cthis->len - 1)))
            : ((1 == cthis->len) ? cgraph_math_abitlen(CGRAPH_DATA(cthis, 0))
                                 : 0);

  return len;
}

/**
 * @brief Count set bits for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, cntones)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  if (NULL == cthis) {
    return cnt;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  cnt += FUNCTION(DATA_NAME, cntones)(cthis->data[i]);
  CGRAPH_LOOP_END

  return cnt;
}

/**
 * @brief Count clear bits for cgraph_bigint_t
 */
cgraph_size_t FUNCTION(NAME, cntzeros)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  cgraph_size_t i, len;
  if (NULL == cthis) {
    return cnt;
  }
  len = cthis->len - 1;
  cnt = len * DATA_BITS;
  for (i = 0; i < len; i++) {
    cnt -= FUNCTION(DATA_NAME, cntones)(cthis->data[i]);
  }
  cnt += FUNCTION(DATA_NAME, cntzeros)(cthis->data[i]);

  return cnt;
}

/** convert the value to long double; exact for |x| < 2^64 */
static cgraph_float128_t FUNCTION(NAME, _tof128)(const TYPE *x) {
  cgraph_float128_t r = 0.0L;
  cgraph_size_t i = x->len;
  while (0 < i) {
    r = r * (cgraph_float128_t)((cgraph_size_t)DATA_MAX + 1) +
        (cgraph_float128_t)CGRAPH_DATA(x, i - 1);
    i--;
  }

  return (CGRAPH_TRUE == x->postive) ? r : -r;
}

/** store trunc(v) into y */
static TYPE *FUNCTION(NAME, _setf128)(TYPE *y, const cgraph_float128_t v) {
  cgraph_char_t cbuf[64];
  cgraph_size_t len = (cgraph_size_t)cgraph_file_snprintf(
      cbuf, sizeof(cbuf), "%.0Lf", truncl((long double)v));

  return FUNCTION(NAME, initc)(y, CGRAPH_CBUF_PTR, cbuf, len);
}

/** x! = 1 * 2 * ... * x for x >= 0 */
/** smallest byte count that holds `bits` bits */
cgraph_size_t FUNCTION(NAME, ubitceil)(const cgraph_size_t bits) {
  return (bits + DATA_BITS - 1) / DATA_BITS;
}

/**
 * @brief Compute the factorial for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, fact)(const TYPE *x, TYPE *y) {
  TYPE *i, *one, *acc, *t2;
  if ((NULL == x) || (NULL == y) || (CGRAPH_TRUE != x->postive)) {
    /** negative argument is outside the domain */
    return NULL;
  }
  i = FUNCTION(NAME, calloc)(DATA_ID, x->len + 1);
  one = FUNCTION(NAME, calloc)(DATA_ID, 2);
  acc = NULL;
  t2 = NULL;
  if ((NULL == i) || (NULL == one)) {
    goto fail;
  }
  FUNCTION(NAME, one)(one);
  acc = FUNCTION(NAME, copy)(one, CGRAPH_LEN(one));
  CGRAPH_DATA(i, 0) = DATA_ONE + 1;
  i->postive = CGRAPH_TRUE;
  i->len = 1;
  for (; (NULL != acc) && (CGRAPH_FALSE == FUNCTION(NAME, gt)(i, x));) {
    t2 = FUNCTION(NAME, mul)(acc, i, NULL);
    FUNCTION(NAME, free)(acc);
    acc = t2;
    t2 = FUNCTION(NAME, add)(i, one, NULL);
    FUNCTION(NAME, free)(i);
    i = t2;
  }
fail:
  if (NULL != acc) {
    y = FUNCTION(NAME, init)(y, acc, CGRAPH_LEN(acc));
  }
  FUNCTION(NAME, free)(i);
  FUNCTION(NAME, free)(one);
  FUNCTION(NAME, free)(acc);

  return y;
}

/** ceil(x): integers are already integral */
TYPE *FUNCTION(NAME, ceil)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, CGRAPH_MIN(CGRAPH_LEN(x), CGRAPH_SIZE(y)));
}

/** floor(x): integers are already integral */
TYPE *FUNCTION(NAME, floor)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, CGRAPH_MIN(CGRAPH_LEN(x), CGRAPH_SIZE(y)));
}

/** x^y for y >= 0, by binary exponentiation */
TYPE *FUNCTION(NAME, pow)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *e, *base, *acc, *t2;
  if ((NULL == x) || (NULL == y) || (NULL == z) ||
      (CGRAPH_TRUE != y->postive)) {
    /** negative exponent is outside the domain */
    return NULL;
  }
  e = FUNCTION(NAME, copy)(y, CGRAPH_LEN(y));
  base = FUNCTION(NAME, copy)(x, CGRAPH_LEN(x));
  acc = NULL;
  t2 = NULL;
  if ((NULL == e) || (NULL == base)) {
    goto fail;
  }
  acc = FUNCTION(NAME, calloc)(DATA_ID, 2);
  if (NULL == acc) {
    goto fail;
  }
  FUNCTION(NAME, one)(acc);
  while (CGRAPH_FALSE == FUNCTION(NAME, iszero)(e)) {
    if (DATA_ONE == (CGRAPH_DATA(e, 0) & DATA_ONE)) {
      t2 = FUNCTION(NAME, mul)(acc, base, NULL);
      FUNCTION(NAME, free)(acc);
      acc = t2;
    }
    e = FUNCTION(NAME, div2)(e);
    t2 = FUNCTION(NAME, mul)(base, base, NULL);
    FUNCTION(NAME, free)(base);
    base = t2;
  }
fail:
  if (NULL != acc) {
    z = FUNCTION(NAME, init)(z, acc, CGRAPH_LEN(acc));
  }
  FUNCTION(NAME, free)(e);
  FUNCTION(NAME, free)(base);
  FUNCTION(NAME, free)(acc);

  return z;
}

/** transcendental helpers: the integer result is trunc(f(x)), with x taken
 *  as an integer radian/argument; domain errors return NULL and keep y */
static TYPE *FUNCTION(NAME, _fn1)(TYPE *y, const TYPE *x,
                                  long double (*f)(long double)) {
  if ((NULL != x) && (NULL != y)) {
    return FUNCTION(NAME, _setf128)(y, (cgraph_float128_t)f(
                                           FUNCTION(NAME, _tof128)(x)));
  }

  return NULL;
}

/**
 * @brief Compute the sine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, sin)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, sinl);
}

/**
 * @brief Compute the cosine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, cos)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, cosl);
}

/**
 * @brief Compute the tangent for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, tan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, tanl);
}

/**
 * @brief Compute the arcsine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, asin)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y) && (1 >= x->len) &&
      (DATA_ONE >= CGRAPH_DATA(x, 0))) {
    /** domain |x| <= 1 */
    return FUNCTION(NAME, _fn1)(y, x, asinl);
  }

  return NULL;
}

/**
 * @brief Compute the arccosine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, acos)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y) && (1 >= x->len) &&
      (DATA_ONE >= CGRAPH_DATA(x, 0))) {
    /** domain |x| <= 1 */
    return FUNCTION(NAME, _fn1)(y, x, acosl);
  }

  return NULL;
}

/**
 * @brief Compute the arctangent for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, atan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, atanl);
}

/**
 * @brief Compute the hyperbolic sine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, sinh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, sinhl);
}

/**
 * @brief Compute the hyperbolic cosine for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, cosh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, coshl);
}

/**
 * @brief Compute the hyperbolic tangent for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, tanh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _fn1)(y, x, tanhl);
}

/** floor(ln(x)) for x > 0 */
TYPE *FUNCTION(NAME, log)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y) && (CGRAPH_TRUE == x->postive) &&
      (CGRAPH_FALSE == FUNCTION(NAME, iszero)(x))) {
    return FUNCTION(NAME, _setf128)(
        y, (cgraph_float128_t)logl(FUNCTION(NAME, _tof128)(x)));
  }

  return NULL;
}

/** floor(log2(x)) for x > 0: bit length - 1 */
TYPE *FUNCTION(NAME, log2)(const TYPE *x, TYPE *y) {
  cgraph_size_t top, bits;
  cgraph_char_t cbuf[32];
  cgraph_size_t len;
  if ((NULL == x) || (NULL == y) || (CGRAPH_TRUE != x->postive) ||
      (CGRAPH_FALSE != FUNCTION(NAME, iszero)(x))) {
    return NULL;
  }
  top = CGRAPH_DATA(x, x->len - 1);
  bits = (x->len - 1) * DATA_BITS;
  while (1 < top) {
    top >>= 1;
    bits += 1;
  }
  len = (cgraph_size_t)cgraph_file_snprintf(cbuf, sizeof(cbuf), "%zu", bits);

  return FUNCTION(NAME, initc)(y, CGRAPH_CBUF_PTR, cbuf, len);
}

/** floor(log10(x)) for x > 0: decimal digit count - 1 */
TYPE *FUNCTION(NAME, log10)(const TYPE *x, TYPE *y) {
  cgraph_char_t cbuf[64];
  cgraph_size_t len;
  cgraph_char_t cbuf2[32];
  cgraph_size_t len2;
  if ((NULL == x) || (NULL == y) || (CGRAPH_TRUE != x->postive) ||
      (CGRAPH_FALSE != FUNCTION(NAME, iszero)(x))) {
    return NULL;
  }
  len = FUNCTION(NAME, snprint)(cbuf, sizeof(cbuf), x);
  if (0 >= len) {
    return NULL;
  }
  len2 = (cgraph_size_t)cgraph_file_snprintf(cbuf2, sizeof(cbuf2), "%zu",
                                             len - 1);

  return FUNCTION(NAME, initc)(y, CGRAPH_CBUF_PTR, cbuf2, len2);
}

/** floor(e^x); overflows (|x| too large) return NULL */
TYPE *FUNCTION(NAME, exp)(const TYPE *x, TYPE *y) {
  cgraph_float128_t v;
  if ((NULL == x) || (NULL == y)) {
    return NULL;
  }
  v = FUNCTION(NAME, _tof128)(x);
  if (CGRAPH_ABS(v) < 11000.0L) {
    return FUNCTION(NAME, _setf128)(y, (cgraph_float128_t)expl(v));
  }

  return NULL;
}

/** isqrt(x) for x >= 0, via Newton iteration */
TYPE *FUNCTION(NAME, sqrt)(const TYPE *x, TYPE *y) {
  TYPE *r, *q, *t, *two;
  if ((NULL == x) || (NULL == y) || (CGRAPH_TRUE != x->postive)) {
    return NULL;
  }
  if (CGRAPH_TRUE == FUNCTION(NAME, iszero)(x)) {
    return FUNCTION(NAME, zero)(y);
  }
  r = FUNCTION(NAME, copy)(x, CGRAPH_LEN(x));
  q = NULL;
  t = NULL;
  two = FUNCTION(NAME, calloc)(DATA_ID, 2);
  if ((NULL == r) || (NULL == two)) {
    goto fail;
  }
  CGRAPH_DATA(two, 0) = DATA_ONE + 1;
  two->postive = CGRAPH_TRUE;
  two->len = 1;
  /** r = (r + x/r) / 2 until it stops decreasing */
  for (;;) {
    q = FUNCTION(NAME, div)(x, r, NULL);
    if (NULL == q) {
      break;
    }
    t = FUNCTION(NAME, add)(r, q, NULL);
    FUNCTION(NAME, free)(q);
    if (NULL == t) {
      break;
    }
    {
      TYPE *t2 = FUNCTION(NAME, div)(t, two, NULL);
      FUNCTION(NAME, free)(t);
      t = t2;
    }
    if ((NULL != t) && (CGRAPH_FALSE == FUNCTION(NAME, lt)(t, r))) {
      FUNCTION(NAME, free)(t);
      break;
    }
    FUNCTION(NAME, free)(r);
    r = t;
  }
fail:
  FUNCTION(NAME, free)(two);
  if (NULL != r) {
    y = FUNCTION(NAME, init)(y, r, CGRAPH_LEN(r));
  }
  FUNCTION(NAME, free)(r);
  return y;
}

/**
 * @brief Parse an IPv4 address string into a big integer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, ipv4)(TYPE *cthis, const cgraph_char_t *ipv4) {
  TYPE *res = NULL;
  cgraph_char_t *_ipv4;
  cgraph_uint_t split_cnt, byte;
  if ((CGRAPH_FALSE == CGRAPH_ISSTR(ipv4)) ||
      (CGRAPH_FALSE == CGRAPH_DATA_BITCHK(cthis, 32))) {
    return res;
  }
  _ipv4 = (cgraph_char_t *)ipv4;
  split_cnt = 4;
  byte = 0;
  cthis->len = 32 / DATA_BITS;
  cthis->postive = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, 4)
  CGRAPH_DATA(cthis, i) = DATA_ZERO;
  CGRAPH_LOOP_END
  for (; '\0' != *_ipv4; _ipv4++) {
    if ('.' == *_ipv4) {
      cthis->data[split_cnt--] = (byte & DATA_MASK);
      byte = 0;
      continue;
    }
    byte = byte * 10 + (*_ipv4 - '0');
  }
  cthis->data[split_cnt--] = (byte & DATA_MASK);
  if (!(0 != split_cnt)) {
    return res;
  }
  cthis->len = 1;
  CGRAPH_DATA(cthis, 0) = DATA_ZERO;

  return res;
}

/**
 * @brief Parse an IPv6 address string into a big integer for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, ipv6)(TYPE *cthis, const cgraph_char_t *ipv6) {
  TYPE *res = NULL;
  cgraph_char_t *_ipv6;
  cgraph_uint_t split_cnt, byte, len;
  if ((CGRAPH_FALSE == CGRAPH_ISSTR(ipv6)) ||
      (CGRAPH_FALSE == CGRAPH_DATA_BITCHK(cthis, 128))) {
    return res;
  }
  _ipv6 = (cgraph_char_t *)ipv6;
  split_cnt = 0;
  byte = 0;
  len = 128 / DATA_BITS;
  cthis->len = len;
  cthis->postive = CGRAPH_TRUE;
  for (; '\0' != *_ipv6; _ipv6++) {
    if (':' != *_ipv6) {
      byte = byte * 16 + cgraph_math_hex2dec(*_ipv6);
      continue;
    }
    if (':' == *(_ipv6 + 1)) {
      _ipv6 += 1;
      break;
    }
#if DATA_BITS == 8
    cthis->data[--len] = ((byte >> DATA_BITS) & DATA_MASK);
#endif
    cthis->data[--len] = (byte & DATA_MASK);
    byte = 0;
    split_cnt += 1;
  }
  if ('\0' != *_ipv6) {
    cgraph_char_t *_ipv6_end = cgraph_strend(_ipv6);
    cgraph_uint_t _byte = 1;
    len = 0;
    for (; _ipv6 != _ipv6_end; _ipv6_end--) {
      if (':' != *_ipv6_end) {
        byte = byte + cgraph_math_hex2dec(*_ipv6) * _byte;
        _byte *= 16;
        continue;
      }
      if (':' == *(_ipv6_end - 1)) {
        break;
      }
      cthis->data[len++] = (byte & DATA_MASK);
#if DATA_BITS == 8
      cthis->data[len++] = ((byte >> DATA_BITS) & DATA_MASK);
#endif
      byte = 0;
      _byte = 1;
      split_cnt += 1;
    }
    if (_ipv6_end != _ipv6) {
      split_cnt = 0;
    }
  }
  if (!((split_cnt < 2) && (split_cnt > 7))) {
    return res;
  }
  cthis->len = 1;
  CGRAPH_DATA(cthis, 0) = 0;

  return res;
}

/** supplementary pointer-API functions declared by cgraph_template_data.ht */
TYPE *FUNCTION(NAME, abssub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *d = FUNCTION(NAME, sub)(x, y, NULL);
  if (NULL == d) {
    return z;
  }
  FUNCTION(NAME, abs)(d);
  z = FUNCTION(NAME, init)(z, d, CGRAPH_MIN(CGRAPH_LEN(d), CGRAPH_SIZE(z)));
  FUNCTION(NAME, free)(d);

  return z;
}

/**
 * @brief Compute the cube root for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, cube)(const TYPE *x, TYPE *y) {
  cgraph_float128_t v;
  if ((NULL == x) || (NULL == y)) {
    return NULL;
  }
  v = FUNCTION(NAME, _tof128)(x);

  return FUNCTION(NAME, _setf128)(y, (cgraph_float128_t)cbrtl((long double)v));
}

/**
 * @brief Truncate to the integer part for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, int)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x,
                              CGRAPH_MIN(CGRAPH_LEN(x), CGRAPH_SIZE(y)));
}

/**
 * @brief Divide two values using integer division for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, idiv)(const TYPE *x, const TYPE *y, TYPE *z) {
  return FUNCTION(NAME, div)(x, y, z);
}

/**
 * @brief Initialize a value from a float32 value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, initf32)(TYPE *cthis, const cgraph_float32_t data) {
  return FUNCTION(NAME, _setf128)(cthis, (cgraph_float128_t)data);
}

/**
 * @brief Initialize a value from a float64 value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, initf64)(TYPE *cthis, const cgraph_float64_t data) {
  return FUNCTION(NAME, _setf128)(cthis, (cgraph_float128_t)data);
}

/**
 * @brief Convert the value to float32 for cgraph_bigint_t
 */
cgraph_float32_t FUNCTION(NAME, tof32_s)(const TYPE *cthis) {
  return (cgraph_float32_t)FUNCTION(NAME, _tof128)(cthis);
}

/**
 * @brief Convert the value to float64 for cgraph_bigint_t
 */
cgraph_float64_t FUNCTION(NAME, tof64_s)(const TYPE *cthis) {
  return (cgraph_float64_t)FUNCTION(NAME, _tof128)(cthis);
}

/**
 * @brief Encode the value as a string for cgraph_bigint_t
 */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE *cthis) {
  static cgraph_char_t cbuf[4096];
  FUNCTION(NAME, snprint)(cbuf, sizeof(cbuf), cthis);

  return cbuf;
}

/**
 * @brief Decode a value from a string for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                             cgraph_bool_t *error) {
  cgraph_bool_t _error = CGRAPH_TRUE;
  cgraph_size_t size = (len / 2) + 2;
  TYPE *res;
  if (0 >= size) {
    size = 2;
  }
  res = FUNCTION(NAME, calloc)(DATA_ID, size);
  if (NULL == res) {
    if (NULL != error) {
      *error = CGRAPH_TRUE;
    }
    return NULL;
  }
  if ((NULL != cstr) && (0 < len)) {
    FUNCTION(NAME, bufmem)(len);
    FUNCTION(NAME, initc)(res, CGRAPH_CBUF_PTR, cstr, len);
    FUNCTION(NAME, bufdel)();
    FUNCTION(NAME, fmt)(res);
    _error = CGRAPH_FALSE;
  }
  if (NULL == error) {
    return res;
  }
  *error = _error;

  return res;
}

/**
 * @brief Reverse the value or its component order for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, rev)(const TYPE *cthis) {
  TYPE *res = FUNCTION(NAME, copy)(cthis, CGRAPH_LEN(cthis));
  cgraph_size_t i, j;
  if (NULL == res) {
    return res;
  }
  for (i = 0, j = res->len - 1; i < j; i++, j--) {
    DATA_TYPE tmp = res->data[i];
    res->data[i] = res->data[j];
    res->data[j] = tmp;
  }

  return FUNCTION(NAME, fmt)(res);
}

/**
 * @brief Transpose or swap components of the value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, trans)(const TYPE *cthis) {
  return FUNCTION(NAME, copy)(cthis, CGRAPH_LEN(cthis));
}

/**
 * @brief Rotate the value left by the given count for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, rol)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, shl)(cthis, len);
}

/**
 * @brief Rotate the value right by the given count for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, ror)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, shr)(cthis, len);
}

/**
 * @brief Return the multiplicative inverse for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, inv)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  if ((1 == cthis->len) && (DATA_ONE == cthis->data[0])) {
    return cthis;
  }
  cthis->data[0] = DATA_ZERO;
  cthis->len = 1;
  cthis->postive = CGRAPH_TRUE;

  return cthis;
}

/**
 * @brief Check whether the value is even for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE *cthis) {
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(0 == (cthis->data[0] & DATA_ONE));
}

/**
 * @brief Check whether the value is odd for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE *cthis) {
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(0 != (cthis->data[0] & DATA_ONE));
}

/**
 * @brief Check whether the value is a power of two for cgraph_bigint_t
 */
cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE *cthis) {
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) ||
      (CGRAPH_TRUE != cthis->postive)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(1 == FUNCTION(NAME, cntones)(cthis));
}

/**
 * @brief Check whether the value is NaN for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is infinite for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is positive infinity for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is negative infinity for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE *cthis) {
  return FUNCTION(NAME, isnan)(cthis);
}

/**
 * @brief Check whether the value is infinite for cgraph_bigint_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE *cthis) {
  return FUNCTION(NAME, isinf)(cthis);
}

/**
 * @brief Square a value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, pow2)(TYPE *cthis) {
  TYPE *t;
  if (NULL == cthis) {
    return cthis;
  }
  t = FUNCTION(NAME, mul)(cthis, cthis, NULL);
  if (NULL == t) {
    return cthis;
  }
  cthis = FUNCTION(NAME, init)(
      cthis, t, CGRAPH_MIN(CGRAPH_LEN(t), CGRAPH_SIZE(cthis)));
  FUNCTION(NAME, free)(t);

  return cthis;
}

/**
 * @brief Cube a value for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, pow3)(TYPE *cthis) {
  TYPE *t, *t2;
  if (NULL == cthis) {
    return cthis;
  }
  t = FUNCTION(NAME, mul)(cthis, cthis, NULL);
  if (NULL == t) {
    return cthis;
  }
  t2 = FUNCTION(NAME, mul)(t, cthis, NULL);
  FUNCTION(NAME, free)(t);
  if (NULL == t2) {
    return cthis;
  }
  cthis = FUNCTION(NAME, init)(
      cthis, t2, CGRAPH_MIN(CGRAPH_LEN(t2), CGRAPH_SIZE(cthis)));
  FUNCTION(NAME, free)(t2);

  return cthis;
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, std)(TYPE *cthis) {
  if ((NULL == cthis) || (CGRAPH_TRUE == FUNCTION(NAME, iszero)(cthis))) {
    return cthis;
  }

  return FUNCTION(NAME, unit)(cthis);
}

/**
 * @brief Compute the inverse square root for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, sqrt_inv)(const TYPE *x, TYPE *y) {
  TYPE *one, *root;
  if ((NULL == x) || (NULL == y)) {
    return NULL;
  }
  root = FUNCTION(NAME, calloc)(DATA_ID, CGRAPH_LEN(x) + 2);
  one = FUNCTION(NAME, calloc)(DATA_ID, 2);
  if ((NULL == root) || (NULL == one)) {
    FUNCTION(NAME, free)(root);
    FUNCTION(NAME, free)(one);
    return NULL;
  }
  FUNCTION(NAME, one)(one);
  root = FUNCTION(NAME, sqrt)(x, root);
  if (NULL != root) {
    y = FUNCTION(NAME, div)(one, root, y);
  }
  FUNCTION(NAME, free)(root);
  FUNCTION(NAME, free)(one);

  return y;
}

/**
 * @brief Compute the arithmetic mean of two values for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, mean)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *sum = FUNCTION(NAME, add)(x, y, NULL);
  TYPE *two = FUNCTION(NAME, calloc)(DATA_ID, 2);
  if (NULL != two) {
    CGRAPH_DATA(two, 0) = DATA_ONE + 1;
    two->len = 1;
    two->postive = CGRAPH_TRUE;
  }
  if ((NULL != sum) && (NULL != two)) {
    z = FUNCTION(NAME, div)(sum, two, z);
  }
  FUNCTION(NAME, free)(sum);
  FUNCTION(NAME, free)(two);

  return z;
}

/**
 * @brief Compute the harmonic mean of two values for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, hmean)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *prod = FUNCTION(NAME, mul)(x, y, NULL);
  TYPE *sum = FUNCTION(NAME, add)(x, y, NULL);
  if ((NULL != prod) && (NULL != sum)) {
    z = FUNCTION(NAME, div)(prod, sum, z);
  }
  FUNCTION(NAME, free)(prod);
  FUNCTION(NAME, free)(sum);

  return z;
}

/**
 * @brief Compute the variance-like difference of two values for cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, varsub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *m = FUNCTION(NAME, mean)(x, y, NULL);
  TYPE *dx = NULL, *dy = NULL, *dx2 = NULL, *dy2 = NULL, *sum = NULL;
  TYPE *two = NULL;
  if (NULL == m) {
    return z;
  }
  dx = FUNCTION(NAME, sub)(x, m, NULL);
  dy = FUNCTION(NAME, sub)(y, m, NULL);
  dx2 = FUNCTION(NAME, mul)(dx, dx, NULL);
  dy2 = FUNCTION(NAME, mul)(dy, dy, NULL);
  sum = FUNCTION(NAME, add)(dx2, dy2, NULL);
  two = FUNCTION(NAME, calloc)(DATA_ID, 2);
  if (NULL != two) {
    CGRAPH_DATA(two, 0) = DATA_ONE + 1;
    two->len = 1;
    two->postive = CGRAPH_TRUE;
  }
  if ((NULL != sum) && (NULL != two)) {
    z = FUNCTION(NAME, div)(sum, two, z);
  }
  FUNCTION(NAME, free)(m);
  FUNCTION(NAME, free)(dx);
  FUNCTION(NAME, free)(dy);
  FUNCTION(NAME, free)(dx2);
  FUNCTION(NAME, free)(dy2);
  FUNCTION(NAME, free)(sum);
  FUNCTION(NAME, free)(two);

  return z;
}

/**
 * @brief Compute the standard-deviation-like difference of two values for
 *        cgraph_bigint_t
 */
TYPE *FUNCTION(NAME, stdsub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *v = FUNCTION(NAME, varsub)(x, y, NULL);
  if (NULL == v) {
    return z;
  }
  z = FUNCTION(NAME, sqrt)(v, z);
  FUNCTION(NAME, free)(v);

  return z;
}
