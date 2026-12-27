#include <string.h>

#include "cgraph_base.h"

/** object cgraph_string_t header */
#include "cgraph_string.h"

/** template module */
#include "template_data.ct"

cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_LOOP(i, 0, cthis->len)
    fputc(cthis->data[i], fp);
    CGRAPH_LOOP_END
  }

  return len;
}

cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE *cthis) {
  cgraph_size_t len = 0;
  if ((NULL != cbuf) && (0 < size) && CGRAPH_HASDATA(cthis)) {
    len = CGRAPH_MIN(size, cthis->len);
    cgraph_memcpy(cbuf, cthis->data, len);
    cbuf[len] = '\0';
  }

  return len;
}

/**
  times 33 hash algorithm proposed by Daniel J. Bernstein
  hash = hash * 33 + cthis->data[i]
*/
cgraph_size_t FUNCTION(NAME, hash)(const TYPE *cthis) {
  cgraph_size_t hash = USIZE_C(0);
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_LOOP(i, 0, cthis->len)
    hash += (hash << 5) + cthis->data[i];
    CGRAPH_LOOP_END
  }

  return hash;
}

cgraph_bool_t FUNCTION(NAME, check)(const TYPE *cthis) {
  return CGRAPH_TEST(CGRAPH_HASDATA(cthis) && (cthis->len <= cthis->size));
}

__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE *cthis) {
  return CGRAPH_TEST(NULL != cthis);
}

/**                          string hash functions                            */
cgraph_size_t FUNCTION(NAME, jshash)(const TYPE *cthis) {
  return CGRAPH_HASDATA(cthis)
             ? cgraph_hash_js((cgraph_uint8_t *)cthis->data, cthis->len)
             : SIZE_C(1315423911);
}

cgraph_size_t FUNCTION(NAME, sdbmhash)(const TYPE *cthis) {
  return CGRAPH_HASDATA(cthis)
             ? cgraph_hash_sdbm((cgraph_uint8_t *)cthis->data, cthis->len)
             : SIZE_C(0);
}

cgraph_size_t FUNCTION(NAME, rshash)(const TYPE *cthis) {
  return CGRAPH_HASDATA(cthis)
             ? cgraph_hash_rs((cgraph_uint8_t *)cthis->data, cthis->len)
             : SIZE_C(0);
}

cgraph_size_t FUNCTION(NAME, elfhash)(const TYPE *cthis) {
  return CGRAPH_HASDATA(cthis)
             ? cgraph_hash_elf((cgraph_uint8_t *)cthis->data, cthis->len)
             : SIZE_C(0);
}

cgraph_size_t FUNCTION(NAME, bkdrhash)(const TYPE *cthis) {
  return CGRAPH_HASDATA(cthis)
             ? cgraph_hash_bkdr((cgraph_uint8_t *)cthis->data, cthis->len)
             : SIZE_C(0);
}

/** package of <ctype.h> */
cgraph_bool_t FUNCTION(NAME, isalnum)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isalnum(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isalpha)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isalpha(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isblank)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isblank(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isdigit)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isdec(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, islower)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_islower(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isprint)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isprint(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isspace)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isspace(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isupper)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isupper(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, ispsplit)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_ispsep(cthis->data[i])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isendl)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, cthis->len)
  if (!cgraph_math_isendl(cthis->data[i], cthis->data[i + 1])) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, ispalindrome)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  DATA_TYPE *pdstart, *pdend;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return flag;
  }
  pdstart = cthis->data;
  pdend = cthis->data + (cthis->len - 1);
  for (flag = CGRAPH_TRUE; pdstart < pdend; pdstart++, pdend--) {
    if (*pdstart != *pdend) {
      flag = CGRAPH_FALSE;
      break;
    }
  }

  return flag;
}

TYPE *FUNCTION(NAME, lower)(TYPE *cthis) {
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_LOOP(i, 0, cthis->len)
    cthis->data[i] = cgraph_math_tolower(cthis->data[i]);
    CGRAPH_LOOP_END
  }

  return cthis;
}

TYPE *FUNCTION(NAME, upper)(TYPE *cthis) {
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_LOOP(i, 0, cthis->len)
    cthis->data[i] = cgraph_math_toupper(cthis->data[i]);
    CGRAPH_LOOP_END
  }

  return cthis;
}

TYPE *FUNCTION(NAME, title)(TYPE *cthis) {
#define STRING_START (0x01)
#define STRING_MIDDLE (0x02)
#define STRING_END (0x00)
  cgraph_int_t state;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  state = STRING_END;
  CGRAPH_LOOP(i, 0, cthis->len)
  switch (state) {
  case STRING_END: {
    if (cgraph_math_isnamst(cthis->data[i])) {
      cthis->data[i] = cgraph_math_toupper((cthis->data[i]));
      state = STRING_START;
    }
    break;
  }
  case STRING_START: {
    if (cgraph_math_isnammd(cthis->data[i])) {
      cthis->data[i] = cgraph_math_tolower((cthis->data[i]));
      state = STRING_MIDDLE;
    }
    break;
  }
  case STRING_MIDDLE: {
    if (cgraph_math_isnamed(cthis->data[i])) {
      cthis->data[i] = cgraph_math_tolower((cthis->data[i]));
    } else {
      state = STRING_END;
    }
    break;
  }
  default: {
    break;
  }
  }
  CGRAPH_LOOP_END

  return cthis;
#undef STRING_START
#undef STRING_MIDDLE
#undef STRING_END
}

TYPE *FUNCTION(NAME, capitalized)(TYPE *cthis) {
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_DATA(cthis, 0) = cgraph_math_toupper(CGRAPH_DATA(cthis, 0));
    CGRAPH_LOOP(i, 1, cthis->len)
    cthis->data[i] = cgraph_math_tolower(cthis->data[i]);
    CGRAPH_LOOP_END
  }

  return cthis;
}

TYPE *FUNCTION(NAME, flower)(TYPE *cthis) {
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_DATA(cthis, 0) = cgraph_math_tolower(CGRAPH_DATA(cthis, 0));
  }

  return cthis;
}

TYPE *FUNCTION(NAME, fupper)(TYPE *cthis) {
  if (CGRAPH_HASDATA(cthis)) {
    CGRAPH_DATA(cthis, 0) = cgraph_math_toupper(CGRAPH_DATA(cthis, 0));
  }

  return cthis;
}

TYPE *FUNCTION(NAME, initc)(TYPE *cthis, const cgraph_char_t *data,
                            const cgraph_size_t len) {
  cgraph_size_t _len;
  if ((NULL == cthis) || (NULL == data)) {
    return cthis;
  }
  _len = CGRAPH_MIN(len, cthis->size);
  cgraph_strncpy(cthis->data, data, _len);
  cthis->len = _len;
  if (_len < cthis->size) {
    cthis->data[_len] = '\0';
  }

  return cthis;
}

TYPE *FUNCTION(NAME, initf)(TYPE *cthis, const cgraph_char_t *format, ...) {
  if (NULL != cthis) {
    va_list args;
    va_start(args, format);
    cthis->len = cgraph_file_vsnprintf(cthis->data, cthis->size, format, args);
    va_end(args);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, shl)(TYPE *cthis, const cgraph_size_t len) {
  if (NULL == cthis) {
    return cthis;
  }
  if (0 < len) {
    const cgraph_size_t _len = CGRAPH_MIN(cthis->len, len);
    cthis->data += _len;
    cthis->len -= _len;
  } else {
    cthis->len = (len > (-cthis->len)) ? (cthis->len + len) : 0;
    cthis->data[cthis->len] = '\0';
  }

  return cthis;
}

TYPE *FUNCTION(NAME, shr)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, shl)(cthis, -len);
}

TYPE *FUNCTION(NAME, rol)(TYPE *cthis, const cgraph_size_t len) {
  if (NULL == cthis) {
    return cthis;
  }
  if (0 <= len) {
    const cgraph_size_t len_mod = len % cthis->len;
    cgraph_strnrev(cthis->data, len_mod);
    cgraph_strnrev(cthis->data + len_mod, cthis->len - len_mod);
    cgraph_strnrev(cthis->data, cthis->len);
  } else {
    const cgraph_size_t len_mod = len % cthis->len,
                        rlen = cthis->len + len_mod;
    cgraph_strnrev(cthis->data, rlen);
    cgraph_strnrev(cthis->data + rlen, -len_mod);
    cgraph_strnrev(cthis->data, cthis->len);
  }

  return cthis;
}

TYPE *FUNCTION(NAME, ror)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, rol)(cthis, -len);
}

TYPE *FUNCTION(NAME, add)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t _size, len;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  _size = CGRAPH_SIZE(z);
  len = (x->len + y->len);
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, _size, len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  cgraph_memcpy(z->data, x->data, x->len);
  cgraph_memcpy(&(z->data[x->len]), y->data, y->len);
  z->data[len] = '\0';
  z->len = len;

  return z;
}

TYPE *FUNCTION(NAME, sub)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_bool_t error;
  cgraph_size_t _len, i;
  DATA_TYPE *xd, *yd;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return z;
  }
  error = CGRAPH_FALSE;
  _len = x->len;
  xd = CGRAPH_DATA_TADDR(x);
  yd = CGRAPH_DATA_TADDR(y);
  if (x->len >= y->len) {
    i = y->len;
    for (error = CGRAPH_TRUE; i > 0; i--, xd--, yd--) {
      if (*xd != *yd) {
        error = CGRAPH_FALSE;
        break;
      }
    }
  }
  if ((x->len >= y->len) && (CGRAPH_TRUE == error)) {
    _len -= y->len;
    error = CGRAPH_FALSE;
  }
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), _len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  cgraph_strncpy(z->data, x->data, _len);
  z->len = _len;
  z->data[_len] = '\0';

  return z;
}

TYPE *FUNCTION(NAME, subc)(const TYPE *x, const DATA_TYPE ch, TYPE *z) {
  cgraph_bool_t error;
  cgraph_size_t _len;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return z;
  }
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), x->len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  _len = z->len = (x->len - 1);
  cgraph_strncpy(z->data, x->data, _len);
  if (ch != x->data[_len]) {
    z->data[_len] = x->data[_len];
    z->len += 1;
  }
  z->data[z->len - 1] = '\0';

  return z;
}

TYPE *FUNCTION(NAME, subnam)(const TYPE *x, TYPE *z) {
#define STRING_START (0x01)
#define STRING_MIDDLE (0x02)
#define STRING_END (0x00)
  cgraph_int_t state;
  cgraph_size_t j;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return z;
  }
  state = STRING_END;
  j = 0;
  CGRAPH_LOOP(i, 0, x->len)
  if (j >= z->size) {
    break;
  }
  switch (state) {
  case STRING_END: {
    if (cgraph_math_isnamst(x->data[i])) {
      state = STRING_START;
    } else {
      z->data[j++] = x->data[i];
    }
    break;
  }
  case STRING_START: {
    if (cgraph_math_isnammd(x->data[i])) {
      state = STRING_MIDDLE;
    }
    break;
  }
  case STRING_MIDDLE: {
    if (!cgraph_math_isnamed(x->data[i])) {
      z->data[j++] = x->data[i];
      state = STRING_END;
    }
    break;
  }
  default: {
    z->data[j++] = x->data[i];
    break;
  }
  }
  CGRAPH_LOOP_END
  z->len = j;

  return z;
#undef STRING_START
#undef STRING_MIDDLE
#undef STRING_END
}

TYPE *FUNCTION(NAME, mul)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t len, i, j;
  cgraph_bool_t error;
  DATA_UTYPE *zd;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  len = x->len + y->len;
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  zd = (DATA_UTYPE *)CGRAPH_DATA_HADDR(z);
  z->len = len;
  cgraph_memset(zd, 0, len + 1);
  if (cgraph_math_isnum(x->data[0]) && cgraph_math_isnum(y->data[0])) {
    DATA_TYPE *xd = CGRAPH_DATA_TADDR(x), *yd, *zd;
    DATA_UTYPE carry, sum;
    for (i = x->len; i > 0; i--, xd--) {
      for (carry = 0, j = 0, yd = CGRAPH_DATA_TADDR(y),
          zd = &(z->data[--len]);
           j < y->len; j++, yd--, zd--) {
        sum = *zd + (*xd - '0') * (*yd - '0') + carry;
        *zd = sum % 10;
        carry = sum / 10;
      }
      *zd = carry;
    }
    for (i = 0; i < z->len; i++) {
      z->data[i] += '0';
    }
  } else {
    for (i = 0; i < x->len; i++) {
      for (j = 0; j < y->len; j++) {
        z->data[i + j] += x->data[i] * y->data[j];
      }
    }
  }

  return z;
}

TYPE *FUNCTION(NAME, muli)(const TYPE *x, const cgraph_size_t y, TYPE *z) {
  cgraph_bool_t error;
  cgraph_size_t _len, i;
  DATA_TYPE *zd;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) || (0 >= y)) {
    return z;
  }
  error = CGRAPH_FALSE;
  _len = y * x->len;
  z = FUNCTION(NAME, realloc)(z, CGRAPH_CHAR_T, CGRAPH_SIZE(z), _len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  zd = CGRAPH_DATA_HADDR(z);
  i = 0;
  for (; i < y; i++, zd += x->len) {
    zd = cgraph_memcpy(zd, x->data, x->len);
  }
  *zd = '\0';
  z->len = _len;

  return z;
}

TYPE *FUNCTION(NAME, div)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_bool_t error;
  cgraph_size_t *next;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  error = CGRAPH_FALSE;
  next = (cgraph_size_t *)cgraph_calloc(y->len * sizeof(cgraph_size_t));
  next = cgraph_math_kmpnext(y->data, next, y->len);
  z->len = cgraph_math_kmpcnt(x->data, x->len, y->data, next, y->len);
  cgraph_free(next);
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), CGRAPH_CBUF_SIZE0,
                              &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  z->len = cgraph_file_snprintf(z->data, z->size, "%ld", z->len);

  return z;
}

TYPE *FUNCTION(NAME, divc)(const TYPE *x, const DATA_TYPE ch, TYPE *z) {
  cgraph_bool_t error;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return z;
  }
  error = CGRAPH_FALSE;
  z->len = 0;
  CGRAPH_LOOP(i, 0, x->len)
  if (ch == x->data[i]) {
    z->len += 1;
  }
  CGRAPH_LOOP_END
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), CGRAPH_CBUF_SIZE0,
                              &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  z->len = cgraph_file_snprintf(z->data, z->size, CGRAPH_SIZE_OUT_FMT, z->len);

  return z;
}

TYPE *FUNCTION(NAME, mod)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_bool_t error;
  cgraph_size_t *next;
  if ((NULL == x) || (NULL == y)) {
    return z;
  }
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), x->len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  next = (cgraph_size_t *)cgraph_calloc(y->len * sizeof(cgraph_size_t));
  next = cgraph_math_kmpnext(y->data, next, y->len);
  z->len = cgraph_math_kmpsub(x->data, z->data, x->len, y->data, next, y->len);
  cgraph_free(next);

  return z;
}

TYPE *FUNCTION(NAME, modc)(const TYPE *x, const DATA_TYPE ch, TYPE *z) {
  cgraph_bool_t error;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return z;
  }
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), x->len, &error);
  if (CGRAPH_FALSE != error) {
    return z;
  }
  CGRAPH_LOOP(i, 0, x->len)
  if (ch != x->data[i]) {
    z->data[z->len++] = x->data[i];
  }
  CGRAPH_LOOP_END

  return z;
}

TYPE *FUNCTION(NAME, replace)(TYPE *cthis, const TYPE *ch1, const TYPE *ch2) {
  cgraph_size_t cnt, i, new_len, i2, j2;
  TYPE *tmp;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(ch1)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(ch2)) || (0 >= ch1->len) ||
      (ch1->len > cthis->len)) {
    return cthis;
  }
  cnt = 0;
  /** count non-overlapping occurrences of ch1 */
  for (i = 0; i + ch1->len <= cthis->len;) {
    if (0 == memcmp(&(cthis->data[i]), ch1->data, ch1->len)) {
      cnt += 1;
      i += ch1->len;
    } else {
      i += 1;
    }
  }
  if (0 >= cnt) {
    return cthis;
  }
  new_len = cthis->len + cnt * (ch2->len - ch1->len);
  tmp = FUNCTION(NAME, calloc)(DATA_ID, new_len);
  if (NULL == tmp) {
    return cthis;
  }
  i2 = 0;
  j2 = 0;
  while (i2 < cthis->len) {
    if ((i2 + ch1->len <= cthis->len) &&
        (0 == memcmp(&(cthis->data[i2]), ch1->data, ch1->len))) {
      memcpy(&(tmp->data[j2]), ch2->data, ch2->len);
      i2 += ch1->len;
      j2 += ch2->len;
    } else {
      tmp->data[j2] = cthis->data[i2];
      i2 += 1;
      j2 += 1;
    }
  }
  tmp->len = new_len;
  cthis = FUNCTION(NAME, init)(cthis, tmp, new_len);
  FUNCTION(NAME, free)(tmp);

  return cthis;
}

TYPE *FUNCTION(NAME, replacec)(TYPE *cthis, const DATA_TYPE ch1,
                               const DATA_TYPE ch2) {
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (ch1 == cthis->data[i]) {
    cthis->data[i] = ch2;
  }
  CGRAPH_LOOP_END

  return cthis;
}

TYPE *FUNCTION(NAME, fmt)(TYPE *cthis) {
  if (NULL == cthis) {
    return cthis;
  }
  if (0 > cthis->len) {
    cthis->len = 0;
  }
  cthis->data[cthis->len] = '\0';

  return cthis;
}

cgraph_bool_t FUNCTION(NAME, match)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  DATA_TYPE *xd, *yd;
  if ((NULL == x) && (NULL == y)) {
    return CGRAPH_TRUE;
  }
  if ((NULL == x) || (NULL == y) || (x->len != y->len)) {
    return flag;
  }
  xd = CGRAPH_DATA_TADDR(x);
  yd = CGRAPH_DATA_TADDR(y);
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, x->len)
  if (cgraph_math_casematch(*xd, *yd)) {
    flag = CGRAPH_FALSE;
    break;
  }
  xd--, yd--;
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  DATA_TYPE *xd, *yd;
  if ((NULL == x) && (NULL == y)) {
    return CGRAPH_TRUE;
  }
  if ((NULL == x) || (NULL == y) || (x->len != y->len)) {
    return flag;
  }
  xd = CGRAPH_DATA_TADDR(x);
  yd = CGRAPH_DATA_TADDR(y);
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, x->len)
  if (*xd != *yd) {
    flag = CGRAPH_FALSE;
    break;
  }
  xd--, yd--;
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, gt)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_size_t i;
  DATA_TYPE *xd, *yd;
  if (NULL == x) {
    return flag;
  }
  if (NULL == y) {
    return CGRAPH_TRUE;
  }
  if (x->len != y->len) {
    return (x->len > y->len) ? CGRAPH_TRUE : CGRAPH_FALSE;
  }
  i = 0;
  xd = CGRAPH_DATA_TADDR(x);
  yd = CGRAPH_DATA_TADDR(y);
  for (; (*xd == *yd) && (i < x->len); i++, xd--, yd--) {
  }
  if (*xd > *yd) {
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
  if ((NULL != cthis) && (CGRAPH_CSTR_INF_SIZE == cthis->len) &&
      cgraph_memcmp(cthis->data, CGRAPH_CSTR_INF, CGRAPH_CSTR_INF_SIZE)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != cthis) && (CGRAPH_CSTR_PINF_SIZE == cthis->len) &&
      cgraph_memcmp(cthis->data, CGRAPH_CSTR_PINF, CGRAPH_CSTR_PINF_SIZE)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != cthis) && (CGRAPH_CSTR_NINF_SIZE == cthis->len) &&
      cgraph_memcmp(cthis->data, CGRAPH_CSTR_NINF, CGRAPH_CSTR_NINF_SIZE)) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

TYPE *FUNCTION(NAME, chomp)(TYPE *cthis) {
  if ((NULL != cthis) && (__PLAT_ENDL_SIZE < cthis->len)) {
    cthis->len -= cgraph_math_isendly(cthis->data[cthis->len - 2],
                                      CGRAPH_DATA(cthis, cthis->len - 1));
    cthis->data[cthis->len] = '\0';
  }

  return cthis;
}

TYPE *FUNCTION(NAME, strip)(TYPE *cthis, const cgraph_char_t *data) {
  cgraph_char_t *pdstart, *pdend;
  cgraph_size_t datlen;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  if (CGRAPH_FALSE == CGRAPH_ISSTR(data)) {
    return FUNCTION(NAME, stripc)(cthis, '\0');
  }
  pdstart = CGRAPH_DATA_HADDR(cthis);
  pdend = CGRAPH_DATA_TADDR(cthis);
  datlen = cgraph_strlen(data);
  for (; pdstart < pdend; pdstart += datlen, cthis->len -= datlen) {
    if (CGRAPH_FALSE == cgraph_strcmp(pdstart, data)) {
      break;
    }
  }
  cthis->data = pdstart;
  for (; pdstart < pdend; cthis->len -= datlen) {
    pdend -= datlen;
    if (CGRAPH_FALSE == cgraph_strcmp(pdend, data)) {
      break;
    }
  }
  *pdend = '\0';

  return cthis;
}

TYPE *FUNCTION(NAME, lstrip)(TYPE *cthis, const cgraph_char_t *data) {
  cgraph_char_t *pdstart, *pdend;
  cgraph_size_t datlen;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  if (CGRAPH_FALSE == CGRAPH_ISSTR(data)) {
    return FUNCTION(NAME, lstripc)(cthis, '\0');
  }
  pdstart = CGRAPH_DATA_HADDR(cthis);
  pdend = CGRAPH_DATA_TADDR(cthis);
  datlen = cgraph_strlen(data);
  for (; pdstart < pdend; pdstart += datlen, cthis->len -= datlen) {
    if (CGRAPH_FALSE == cgraph_strcmp(pdstart, data)) {
      break;
    }
  }
  cthis->data = pdstart;

  return cthis;
}

TYPE *FUNCTION(NAME, rstrip)(TYPE *cthis, const cgraph_char_t *data) {
  cgraph_char_t *pdstart, *pdend;
  cgraph_size_t datlen;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  if (CGRAPH_FALSE == CGRAPH_ISSTR(data)) {
    return FUNCTION(NAME, rstripc)(cthis, '\0');
  }
  pdstart = CGRAPH_DATA_HADDR(cthis);
  pdend = CGRAPH_DATA_TADDR(cthis);
  datlen = cgraph_strlen(data);
  for (; pdstart < pdend; cthis->len -= datlen) {
    pdend -= datlen;
    if (CGRAPH_FALSE == cgraph_strcmp(pdend, data)) {
      break;
    }
  }
  *pdend = '\0';

  return cthis;
}

TYPE *FUNCTION(NAME, stripc)(TYPE *cthis, const DATA_TYPE ch) {
  DATA_TYPE *pdstart, *pdend;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  pdstart = CGRAPH_DATA_HADDR(cthis);
  pdend = CGRAPH_DATA_TADDR(cthis);
  if ('\0' == ch) {
    for (; cgraph_math_isspace(*pdstart); pdstart++, cthis->len--) {
    }
    for (; cgraph_math_isspace(*pdend); pdend--, cthis->len--) {
    }
  } else {
    for (; ch == *pdstart; pdstart++, cthis->len--) {
    }
    for (; ch == *pdend; pdend--, cthis->len--) {
    }
  }
  cthis->data = pdstart;
  *pdend = '\0';

  return cthis;
}

TYPE *FUNCTION(NAME, lstripc)(TYPE *cthis, const DATA_TYPE ch) {
  DATA_TYPE *pdstart;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  pdstart = CGRAPH_DATA_HADDR(cthis);
  if ('\0' == ch) {
    for (; cgraph_math_isspace(*pdstart); pdstart++, cthis->len--) {
    }
  } else {
    for (; ch == *pdstart; pdstart++, cthis->len--) {
    }
  }
  cthis->data = pdstart;

  return cthis;
}

TYPE *FUNCTION(NAME, rstripc)(TYPE *cthis, const DATA_TYPE ch) {
  DATA_TYPE *pdend;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  pdend = CGRAPH_DATA_TADDR(cthis);
  if ('\0' == ch) {
    for (; cgraph_math_isspace(*pdend); pdend--, cthis->len--) {
    }
  } else {
    for (; ch == *pdend; pdend--, cthis->len--) {
    }
  }
  *pdend = '\0';

  return cthis;
}

TYPE *FUNCTION(NAME, abs)(TYPE *cthis) { return cthis; }

TYPE *FUNCTION(NAME, ceil)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, floor)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, pow)(const TYPE *x, const TYPE *y, TYPE *z) {
  return FUNCTION(NAME, init)(z, x, 0);
}

TYPE *FUNCTION(NAME, sin)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, cos)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, tan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, asin)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, acos)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, atan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, sinh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, cosh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, tanh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, log)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, log2)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, log10)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, exp)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

TYPE *FUNCTION(NAME, sqrt)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, init)(y, x, 0);
}

cgraph_bool_t FUNCTION(NAME, startswith)(const TYPE *cthis,
                                         const DATA_TYPE *cstr,
                                         const cgraph_size_t len) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  DATA_TYPE *data;
  if ((NULL == cthis) || (NULL == cstr) || (len > cthis->len)) {
    return flag;
  }
  data = CGRAPH_DATA_HADDR(cthis);
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, len)
  if (cstr[i] != data[i]) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, endswith)(const TYPE *cthis, const DATA_TYPE *cstr,
                                       const cgraph_size_t len) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  DATA_TYPE *data;
  if ((NULL == cthis) || (NULL == cstr) || (len > cthis->len)) {
    return flag;
  }
  data = &(cthis->data[cthis->len - len]);
  flag = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, len)
  if (cstr[i] != data[i]) {
    flag = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return flag;
}

cgraph_bool_t FUNCTION(NAME, endswithln)(const TYPE *cthis) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if ((NULL != cthis) && (__PLAT_ENDL_SIZE <= cthis->len)) {
    DATA_TYPE *data = &(cthis->data[cthis->len - __PLAT_ENDL_SIZE]);
    flag = cgraph_math_isendl(*(data), *(data + 1));
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, startswithc)(const TYPE *cthis,
                                          const DATA_TYPE ch) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_HASDATA(cthis)) {
    flag = CGRAPH_TEST(ch == CGRAPH_DATA(cthis, 0));
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, endswithc)(const TYPE *cthis, const DATA_TYPE ch) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_HASDATA(cthis)) {
    flag = CGRAPH_TEST(ch == CGRAPH_DATA(cthis, cthis->len - 1));
  }

  return flag;
}

cgraph_bool_t FUNCTION(NAME, isgb2312)(const TYPE *cthis) {
  cgraph_bool_t res = CGRAPH_TRUE;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return res;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    continue;
  }
  if ((0xA1U > cthis->data[i]) || (0xF7U < cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  i += 1;
  if ((0xA1U > cthis->data[i]) || (0xFEU < cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return res;
}

cgraph_size_t FUNCTION(NAME, len_gb2312)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return len;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    len += 1;
    continue;
  }
  if ((0xA1U > cthis->data[i]) || (0xF7U < cthis->data[i])) {
    break;
  }
  i += 1;
  if ((0xA1U > cthis->data[i]) || (0xFEU < cthis->data[i])) {
    break;
  }
  len += 1;
  CGRAPH_LOOP_END

  return len;
}

cgraph_bool_t FUNCTION(NAME, isgbk)(const TYPE *cthis) {
  cgraph_bool_t res = CGRAPH_TRUE;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return res;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    continue;
  }
  if ((0x81U > cthis->data[i]) || (0xFEU < cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  i += 1;
  if ((0x40U > cthis->data[i]) || (0xFEU < cthis->data[i]) ||
      (0x7FU == cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return res;
}

cgraph_size_t FUNCTION(NAME, len_gbk)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return len;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    len += 1;
    continue;
  }
  i += 1;
  if ((0x40U > cthis->data[i]) || (0xFEU < cthis->data[i]) ||
      (0x7FU == cthis->data[i])) {
    break;
  }
  len += 1;
  CGRAPH_LOOP_END

  return len;
}

cgraph_bool_t FUNCTION(NAME, isbig5)(const TYPE *cthis) {
  cgraph_bool_t res = CGRAPH_TRUE;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return res;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    continue;
  }
  if ((0x81U > cthis->data[i]) || (0xFEU < cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  i += 1;
  if ((0x40U > cthis->data[i]) ||
      ((0x7EU < cthis->data[i]) && (0xA1U > cthis->data[i])) ||
      (0xFEU < cthis->data[i])) {
    res = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return res;
}

cgraph_size_t FUNCTION(NAME, len_big5)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return len;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  if (0x7FU >= cthis->data[i]) {
    len += 1;
    continue;
  }
  i += 1;
  if (((0x40U > cthis->data[i]) || (0x7EU < cthis->data[i])) &&
      ((0xA1U > cthis->data[i]) || (0xFEU < cthis->data[i]))) {
    break;
  }
  len += 1;
  CGRAPH_LOOP_END

  return len;
}

/**
 * UTF-8 encoding:
 * | bits | start | end | bytes | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
 * | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
 * |  7 | U+0000    | U+007F     | 1 | 0x0XXXXXXX |            | | | | | |
 * | 11 | U+0080    | U+07FF     | 2 | 0x110XXXXX | 0x10XXXXXX | | | | | |
 * | 16 | U+0800    | U+FFFF     | 3 | 0x1110XXXX | 0x10XXXXXX |.|.| | | |
 * | 21 | U+10000   | U+1FFFFF   | 4 | 0x11110XXX | 0x10XXXXXX |.|.|.| | |
 * | 26 | U+200000  | U+3FFFFFF  | 5 | 0x111110XX | 0x10XXXXXX |.|.|.|.| |
 * | 31 | U+4000000 | U+7FFFFFFF | 6 | 0x1111110X | 0x10XXXXXX |.|.|.|.|.|
 */
cgraph_bool_t FUNCTION(NAME, isutf8)(const TYPE *cthis) {
  cgraph_bool_t res = CGRAPH_TRUE;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return res;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  cgraph_size_t msb_one_num =
      FUNCTION(DATA_INAME, startswith1)(cthis->data[i]);
  if (1 < msb_one_num && 7 > msb_one_num) {
    i += (msb_one_num - 1);
  } else if (0 != msb_one_num) {
    res = CGRAPH_FALSE;
    break;
  }
  CGRAPH_LOOP_END

  return res;
}

cgraph_size_t FUNCTION(NAME, len_utf8)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  if ((NULL == cthis) || (0 >= cthis->len)) {
    return len;
  }
  CGRAPH_LOOP(i, 0, cthis->len)
  cgraph_size_t msb_one_num =
      FUNCTION(DATA_INAME, startswith1)(cthis->data[i]);
  if (1 < msb_one_num && 7 > msb_one_num) {
    i += (msb_one_num - 1);
    len += 1;
  } else if (0 != msb_one_num) {
    break;
  }
  CGRAPH_LOOP_END

  return len;
}
