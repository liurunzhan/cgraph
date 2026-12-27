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

static cgraph_bool_t FUNCTION(NAME, _magzero)(const TYPE *x) {
  cgraph_bool_t flag = CGRAPH_TRUE;
  cgraph_size_t i;
  if ((NULL != x) && (0 < x->len)) {
    for (i = 0; i < x->len; i++) {
      if (DATA_ZERO != x->data[i]) {
        flag = CGRAPH_FALSE;
        break;
      }
    }
  }

  return flag;
}

/** compare the magnitudes of x and y: -1 for x<y, 0 for equal, 1 for x>y */
static cgraph_int_t FUNCTION(NAME, _magcmp)(const TYPE *x, const TYPE *y) {
  cgraph_int_t res = 0;
  cgraph_size_t lx = FUNCTION(NAME, _maglen)(x),
                ly = FUNCTION(NAME, _maglen)(y), i;
  if (lx != ly) {
    res = (lx < ly) ? -1 : 1;
  } else {
    for (i = lx; 0 < i; i--) {
      if (x->data[i - 1] != y->data[i - 1]) {
        res = (x->data[i - 1] < y->data[i - 1]) ? -1 : 1;
        break;
      }
    }
  }

  return res;
}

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

/** divide the magnitude of x by y into q and/or r (q capacity >= len(x)) */
static cgraph_bool_t FUNCTION(NAME, _magdiv)(const TYPE *x, const TYPE *y,
                                             TYPE *q, TYPE *r) {
  cgraph_size_t lx = FUNCTION(NAME, _maglen)(x),
                ly = FUNCTION(NAME, _maglen)(y), i, k;
  DATA_TYPE *rem = (DATA_TYPE *)cgraph_calloc(ly + 1);
  if (NULL == rem) {
    return CGRAPH_FALSE;
  }
  if (NULL != q) {
    cgraph_memset(q->data, DATA_ZERO, lx);
    q->len = lx;
    q->postive = CGRAPH_TRUE;
  }
  for (i = lx; 0 < i; i--) {
    DATA_TYPE digit = 0;
    for (k = ly; 0 < k; k--) {
      rem[k] = rem[k - 1];
    }
    rem[0] = x->data[i - 1];
    while (CGRAPH_TRUE) {
      cgraph_int_t cmp = 0;
      for (k = ly; 0 <= k; k--) {
        DATA_TYPE yk = (k < ly) ? y->data[k] : DATA_ZERO;
        if (rem[k] != yk) {
          cmp = (rem[k] < yk) ? -1 : 1;
          break;
        }
      }
      if (0 > cmp) {
        break;
      }
      /** rem -= y */
      for (k = 0; k <= ly; k++) {
        cgraph_int_t diff = (cgraph_int_t)rem[k] -
                            (cgraph_int_t)((k < ly) ? y->data[k] : DATA_ZERO);
        if (0 > diff) {
          cgraph_size_t t = k + 1;
          rem[k] = (DATA_TYPE)(diff + (cgraph_int_t)(DATA_MAX + 1));
          while ((t <= ly) && (DATA_ZERO == rem[t])) {
            rem[t] = DATA_MAX;
            t++;
          }
          if (t <= ly) {
            rem[t] -= 1;
          }
        } else {
          rem[k] = (DATA_TYPE)diff;
        }
      }
      digit += 1;
    }
    if (NULL != q) {
      q->data[i - 1] = digit;
    }
  }
  if (NULL != q) {
    FUNCTION(NAME, fmt)(q);
  }
  if (NULL != r) {
    r->len = (0 < ly) ? ly : 1;
    for (k = 0; k < r->len; k++) {
      r->data[k] = rem[k];
    }
    r->postive = CGRAPH_TRUE;
    FUNCTION(NAME, fmt)(r);
  }
  cgraph_free(rem);

  return CGRAPH_TRUE;
}

/** template module */
#include "template_data.ct"

cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (CGRAPH_HASDATA(cthis)) {
    cgraph_size_t size = (cthis->len << 2) + cthis->len +
                         ((CGRAPH_FALSE == cthis->postive) ? 2 : 1);
    FUNCTION(NAME, bufmem)(size);
    len = FUNCTION(NAME, snprint)(CGRAPH_CBUF_PTR, size, cthis);
    cgraph_file_fputs(CGRAPH_CBUF_PTR, len, fp);
    FUNCTION(NAME, bufdel)();
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, fprintb)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (CGRAPH_HASDATA(cthis)) {
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
    fputs("0b", fp);
    CGRAPH_LOOP(i, 0, cthis->len)
    CGRAPH_RLOOP(j, DATA_BITS - 1, -1)
    fputc(cgraph_math_dec2hex(0x1U & (*data >> j)), fp);
    CGRAPH_LOOP_END
    data--;
    CGRAPH_LOOP_END
    len = 2 + (cthis->len << DATA_L2BITS);
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, fprinth)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (CGRAPH_HASDATA(cthis)) {
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
    fputs("0x", fp);
    CGRAPH_LOOP(i, 1, cthis->len)
    fputc(cgraph_math_dec2hex(0xFU & (*data >> 4)), fp);
    fputc(cgraph_math_dec2hex(0xFU & *data), fp);
    data--;
    CGRAPH_LOOP_END
    len = 2 + (cthis->len << 1);
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  if (CGRAPH_ISBUF(cbuf, _size) && CGRAPH_HASDATA(cthis)) {
    TYPE *copy = FUNCTION(NAME, copy)(cthis, cthis->len);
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
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprintb)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  if (CGRAPH_ISBUF(cbuf, _size) && CGRAPH_HASDATA(cthis)) {
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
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
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprinth)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0, _size = size - 1;
  if (CGRAPH_ISBUF(cbuf, _size) && CGRAPH_HASDATA(cthis)) {
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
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
  }

  return len;
}

TYPE *FUNCTION(NAME, initc)(TYPE *cthis, cgraph_char_t *cbuf,
                            const cgraph_char_t *data,
                            const cgraph_size_t len) {
  if ((NULL != cthis) && (NULL != cbuf) && (NULL != data) && (0 < len)) {
    cgraph_size_t i = 0, j = 0, start = 0;
    cgraph_int_t num, res;
    if ('-' == data[i]) {
      cthis->postive = CGRAPH_FALSE;
      i = 1;
    } else {
      cthis->postive = CGRAPH_TRUE;
      if ('+' == data[i]) {
        i = 1;
      }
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
  }

  return cthis;
}

TYPE *FUNCTION(NAME, atoi)(const cgraph_char_t *data) {
  cgraph_size_t len = cgraph_strlen(data), size = len / 3 + 2;
  TYPE *cthis = FUNCTION(NAME, calloc)(DATA_ID, size);
  FUNCTION(NAME, bufmem)(len);
  cthis = FUNCTION(NAME, initc)(cthis, CGRAPH_CBUF_PTR, data, len);
  FUNCTION(NAME, bufdel)();

  return cthis;
}

/**
  @brief BKDR Hash Algorithm
  @brief hash = (hash * 31) + cthis->data[i]
*/
cgraph_size_t FUNCTION(NAME, hash)(const TYPE *cthis) {
  cgraph_size_t hash = USIZE_C(0);
  if (NULL != cthis) {
    cgraph_size_t i = cthis->len - 1;
    hash = cthis->postive;
    for (; i >= 0; i--) {
      hash = hash * 31 + cthis->data[i];
    }
  }

  return CGRAPH_ABS(hash);
}

cgraph_bool_t FUNCTION(NAME, check)(const TYPE *cthis) {
  return CGRAPH_TEST(CGRAPH_HASDATA(cthis) && (cthis->len <= cthis->size));
}

__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE *cthis) {
  return ((NULL != cthis) ? cthis->postive : CGRAPH_FALSE);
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

cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE *cthis) {
  return ((NULL != cthis) ? cthis->postive : CGRAPH_FALSE);
}

cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE *cthis) {
  return ((NULL != cthis) ? CGRAPH_NTEST(cthis->postive) : CGRAPH_FALSE);
}

TYPE *FUNCTION(NAME, add)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y)) {
    cgraph_size_t size = CGRAPH_MAX(x->len, y->len) + 1;
    cgraph_bool_t error = CGRAPH_FALSE;
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), size, &error);
    if ((NULL != z) && (CGRAPH_FALSE == error)) {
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
    }
  }

  return z;
}

TYPE *FUNCTION(NAME, add1)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i;
    cgraph_int_t carry = 1, sum;
    if (CGRAPH_TRUE == cthis->postive) {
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
        if ((NULL != cthis) && (CGRAPH_FALSE == error)) {
          cthis->data[old_len] = (DATA_TYPE)carry;
          cthis->len = old_len + 1;
        }
      }
    } else {
      if (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(cthis)) {
        FUNCTION(NAME, _setzero)(cthis);
      } else {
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
      }
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, sub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE ny;
  TYPE *res = z;
  if ((NULL != x) && (NULL != y)) {
    ny = *y;
    ny.postive =
        (CGRAPH_TRUE == y->postive) ? CGRAPH_FALSE : CGRAPH_TRUE;
    res = FUNCTION(NAME, add)(x, &ny, z);
  }

  return res;
}

TYPE *FUNCTION(NAME, sub1)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i;
    cgraph_int_t borrow = 1;
    if (CGRAPH_TRUE == cthis->postive) {
      if (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(cthis)) {
        cthis->data[0] = DATA_ONE;
        cthis->len = 1;
        cthis->postive = CGRAPH_FALSE;
      } else {
        for (i = 0; (i < cthis->len) && (1 == borrow); i++) {
          if (DATA_ZERO != cthis->data[i]) {
            cthis->data[i] -= 1;
            borrow = 0;
          } else {
            cthis->data[i] = DATA_MAX;
          }
        }
        FUNCTION(NAME, fmt)(cthis);
      }
    } else {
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
        if ((NULL != cthis) && (CGRAPH_FALSE == error)) {
          cthis->data[old_len] = (DATA_TYPE)carry;
          cthis->len = old_len + 1;
        }
      }
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, mul)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y)) {
    cgraph_size_t len = FUNCTION(NAME, _maglen)(x) + FUNCTION(NAME, _maglen)(y);
    cgraph_bool_t error = CGRAPH_FALSE;
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
    if ((NULL != z) && (CGRAPH_FALSE == error)) {
      FUNCTION(NAME, _magmul)(x, y, z);
      z->postive = CGRAPH_TEST(x->postive == y->postive);
      FUNCTION(NAME, fmt)(z);
    }
  }

  return z;
}

TYPE *FUNCTION(NAME, mul2)(TYPE *cthis) {
  return FUNCTION(NAME, shl)(cthis, 1);
}

TYPE *FUNCTION(NAME, div)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y) && (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(y))) {
    cgraph_size_t len = FUNCTION(NAME, _maglen)(x);
    cgraph_bool_t error = CGRAPH_FALSE;
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
    if ((NULL != z) && (CGRAPH_FALSE == error)) {
      if (CGRAPH_TRUE == FUNCTION(NAME, _magdiv)(x, y, z, NULL)) {
        z->postive = CGRAPH_TEST(x->postive == y->postive);
        FUNCTION(NAME, fmt)(z);
      }
    }
  }

  return z;
}

TYPE *FUNCTION(NAME, div2)(TYPE *cthis) {
  return FUNCTION(NAME, shr)(cthis, 1);
}

TYPE *FUNCTION(NAME, mod)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y) && (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(y))) {
    cgraph_size_t len = FUNCTION(NAME, _maglen)(y);
    cgraph_bool_t error = CGRAPH_FALSE;
    z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
    if ((NULL != z) && (CGRAPH_FALSE == error)) {
      if (CGRAPH_TRUE == FUNCTION(NAME, _magdiv)(x, y, NULL, z)) {
        z->postive = x->postive;
        FUNCTION(NAME, fmt)(z);
      }
    }
  }

  return z;
}

cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != x) && (NULL != y)) {
    if ((CGRAPH_TRUE == FUNCTION(NAME, _magzero)(x)) &&
        (CGRAPH_TRUE == FUNCTION(NAME, _magzero)(y))) {
      flag = CGRAPH_TRUE;
    } else if (x->postive == y->postive) {
      flag = CGRAPH_TEST(0 == FUNCTION(NAME, _magcmp)(x, y));
    }
  } else if ((NULL == x) && (NULL == y)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, gt)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != x) && (NULL != y)) {
    cgraph_bool_t xneg = (CGRAPH_FALSE == x->postive) &&
                         (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(x));
    cgraph_bool_t yneg = (CGRAPH_FALSE == y->postive) &&
                         (CGRAPH_FALSE == FUNCTION(NAME, _magzero)(y));
    cgraph_int_t cmp;
    if (xneg != yneg) {
      flag = (CGRAPH_TRUE == yneg) ? CGRAPH_TRUE : CGRAPH_FALSE;
    } else {
      cmp = FUNCTION(NAME, _magcmp)(x, y);
      flag = (CGRAPH_TRUE == xneg) ? CGRAPH_TEST(0 > cmp)
                                   : CGRAPH_TEST(0 < cmp);
    }
  } else if (NULL != x) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

TYPE *FUNCTION(NAME, fmt)(TYPE *cthis) {
  if (NULL != cthis) {
    DATA_TYPE *data = CGRAPH_DATA_TADDR(cthis);
    for (; (DATA_ZERO == *data) && (1 < cthis->len); data--, cthis->len--) {
    }
    if (DATA_ZERO == *data) {
      cthis->postive = CGRAPH_TRUE;
    }
  }

  return cthis;
}

/**
 * @brief
 */
TYPE *FUNCTION(NAME, unit)(TYPE *cthis) {
  if (NULL != cthis) {
    CGRAPH_DATA(cthis, 0) = DATA_ONE;
    cthis->len = 1;
  }

  return cthis;
}

TYPE *FUNCTION(NAME, unit_inv)(TYPE *cthis) {
  return FUNCTION(NAME, unit)(cthis);
}

TYPE *FUNCTION(NAME, shl)(TYPE *cthis, const cgraph_size_t len) {
  if ((NULL != cthis) && (0 < len)) {
    cgraph_bool_t flag = CGRAPH_FALSE;
    cgraph_size_t bytes = FUNCTION(DATA_NAME, bitfloor)(len),
                  byte = FUNCTION(DATA_NAME, bitmod)(len),
                  byte_right = DATA_BITS - byte;
    cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size,
                                    cthis->len + bytes + 1, &flag);
    if (CGRAPH_FALSE == flag) {
      cgraph_size_t j = cthis->len - 1, i = cthis->len + bytes;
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
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, shr)(TYPE *cthis, const cgraph_size_t len) {
  if (CGRAPH_HASDATA(cthis) && (0 < len)) {
    cgraph_size_t bytes = FUNCTION(DATA_NAME, bitfloor)(len),
                  byte = FUNCTION(DATA_NAME, bitmod)(len),
                  byte_left = DATA_BITS - byte;
    cgraph_size_t i = 0, j = bytes, _len = cthis->len - 1;
    DATA_TYPE msk = ~(-1U << byte);
    for (; j < _len; i++, j++) {
      cthis->data[i] =
          (cthis->data[j] >> byte) | ((cthis->data[j + 1] & msk) << byte_left);
    }
    cthis->data[i] = cthis->data[j] >> byte;
    if (DATA_ZERO == cthis->data[i]) {
      cthis->len -= 1;
    }
    cthis->len -= bytes;
    if (0 >= cthis->len) {
      cthis->len = 1;
      CGRAPH_DATA(cthis, 0) = 0;
      cthis->postive = CGRAPH_TRUE;
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, swapbit1)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i, j;
    DATA_TYPE byte;
    for (i = 0, j = cthis->len - 1; i < j; i++, j--) {
      byte = cthis->data[i];
      cthis->data[i] = cgraph_int8_swapbit1(cthis->data[j]);
      cthis->data[j] = cgraph_int8_swapbit1(byte);
    }
    if (i == j) {
      cthis->data[i] = cgraph_int8_swapbit1(cthis->data[i]);
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, swapbit8)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i, j;
    for (i = 0, j = cthis->len - 1; i < j; i++, j--) {
      DATA_SWAP(cthis->data[i], cthis->data[j]);
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, swapbit16)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i, j;
    for (i = 0, j = cthis->len - 1; i < j; i += 2, j -= 2) {
      DATA_SWAP(cthis->data[i], cthis->data[j - 1]);
      DATA_SWAP(cthis->data[i + 1], cthis->data[j]);
    }
  }

  return cthis;
}

TYPE *FUNCTION(NAME, swapbit32)(TYPE *cthis) {
  if (NULL != cthis) {
    cgraph_size_t i, j;
    for (i = 0, j = cthis->len - 1; i < j; i += 4, j -= 4) {
      DATA_SWAP(cthis->data[i], cthis->data[j - 3]);
      DATA_SWAP(cthis->data[i + 1], cthis->data[j - 2]);
      DATA_SWAP(cthis->data[i + 2], cthis->data[j - 1]);
      DATA_SWAP(cthis->data[i + 3], cthis->data[j]);
    }
  }

  return cthis;
}

cgraph_size_t FUNCTION(NAME, abitlen)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (NULL != cthis) {
    len = (2 < cthis->len)
              ? (((cthis->len - 1) * DATA_BITS) +
                 cgraph_math_abitlen(CGRAPH_DATA(cthis, cthis->len - 1)))
              : ((1 == cthis->len) ? cgraph_math_abitlen(CGRAPH_DATA(cthis, 0))
                                   : 0);
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, cntones)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  if (NULL != cthis) {
    CGRAPH_LOOP(i, 0, cthis->len)
    cnt += FUNCTION(DATA_NAME, cntones)(cthis->data[i]);
    CGRAPH_LOOP_END
  }

  return cnt;
}

cgraph_size_t FUNCTION(NAME, cntzeros)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  if (NULL != cthis) {
    cgraph_size_t i, len = cthis->len - 1;
    cnt = len * DATA_BITS;
    for (i = 0; i < len; i++) {
      cnt -= FUNCTION(DATA_NAME, cntones)(cthis->data[i]);
    }
    cnt += FUNCTION(DATA_NAME, cntzeros)(cthis->data[i]);
  }

  return cnt;
}

TYPE *FUNCTION(NAME, fact)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, ceil)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, CGRAPH_MIN(CGRAPH_LEN(x), CGRAPH_SIZE(y)));
}

TYPE *FUNCTION(NAME, floor)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, CGRAPH_MIN(CGRAPH_LEN(x), CGRAPH_SIZE(y)));
}

TYPE *FUNCTION(NAME, pow)(const TYPE *x, const TYPE *y, TYPE *z) {
  if ((NULL != x) && (NULL != y) && (NULL != z)) {
  }

  return z;
}

TYPE *FUNCTION(NAME, sin)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, cos)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, tan)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, asin)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, acos)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, atan)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, sinh)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, cosh)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, tanh)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, log)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, log2)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, log10)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, exp)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, sqrt)(const TYPE *x, TYPE *y) {
  if ((NULL != x) && (NULL != y)) {
  }

  return y;
}

TYPE *FUNCTION(NAME, ipv4)(TYPE *cthis, const cgraph_char_t *ipv4) {
  TYPE *res = NULL;
  if (CGRAPH_ISSTR(ipv4) && CGRAPH_DATA_BITCHK(cthis, 32)) {
    cgraph_char_t *_ipv4 = (cgraph_char_t *)ipv4;
    cgraph_uint_t split_cnt = 4, byte = 0;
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
    if (0 != split_cnt) {
      cthis->len = 1;
      CGRAPH_DATA(cthis, 0) = DATA_ZERO;
    }
  }

  return res;
}

TYPE *FUNCTION(NAME, ipv6)(TYPE *cthis, const cgraph_char_t *ipv6) {
  TYPE *res = NULL;
  if (CGRAPH_ISSTR(ipv6) && CGRAPH_DATA_BITCHK(cthis, 128)) {
    cgraph_char_t *_ipv6 = (cgraph_char_t *)ipv6;
    cgraph_uint_t split_cnt = 0, byte = 0, len = 128 / DATA_BITS;
    cthis->len = len;
    cthis->postive = CGRAPH_TRUE;
    for (; '\0' != *_ipv6; _ipv6++) {
      if (':' == *_ipv6) {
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
        continue;
      }
      byte = byte * 16 + cgraph_math_hex2dec(*_ipv6);
    }
    if ('\0' != *_ipv6) {
      cgraph_char_t *_ipv6_end = cgraph_strend(_ipv6);
      cgraph_uint_t _byte = 1;
      len = 0;
      for (; _ipv6 != _ipv6_end; _ipv6_end--) {
        if (':' == *_ipv6_end) {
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
          continue;
        }
        byte = byte + cgraph_math_hex2dec(*_ipv6) * _byte;
        _byte *= 16;
      }
      if (_ipv6_end != _ipv6) {
        split_cnt = 0;
      }
    }
    if ((split_cnt < 2) && (split_cnt > 7)) {
      cthis->len = 1;
      CGRAPH_DATA(cthis, 0) = 0;
    }
  }

  return res;
}
