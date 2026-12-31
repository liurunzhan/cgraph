#include "cgraph_base.h"
#include "cgraph_int8.h"

/** object cgraph_bitset_t header */
#include "cgraph_bitset.h"

/**
 * private apis
 * the bitset stores the least significant byte in data[0], and the least
 * significant bit of every byte is bit 0 (the same order as the bitwise
 * operators of C), so a bit position can be mapped to a byte offset by
 * BITSET_BYTE_POSTION and to an offset in that byte by BITSET_BIT_POSTION.
 */
static const DATA_TYPE __bitset_bit_mask1__[DATA_BITS] = {
    0x01U, 0x02U, 0x04U, 0x08U, 0x10U, 0x20U, 0x40U, 0x80U};
static const DATA_TYPE __bitset_bit_mask0__[DATA_BITS] = {
    0xFEU, 0xFDU, 0xFBU, 0xF7U, 0xEFU, 0xDFU, 0xBFU, 0x7FU};
/** masks of the low bits, indexed by the number of valid bits (0..8) */
static const DATA_TYPE __bitset_bit_rmask1__[DATA_BITS + 1] = {
    0x00U, 0x01U, 0x03U, 0x07U, 0x0FU, 0x1FU, 0x3FU, 0x7FU, 0xFFU};
/** masks of the high bits, indexed by the number of valid bits (0..8) */
static const DATA_TYPE __bitset_bit_lmask1__[DATA_BITS + 1] = {
    0xFFU, 0xFEU, 0xFCU, 0xF8U, 0xF0U, 0xE0U, 0xC0U, 0x80U, 0x00U};

#define BITSET_BIT_MASK1(pos) (__bitset_bit_mask1__[(pos)&0x07U])
#define BITSET_BIT_MASK0(pos) (__bitset_bit_mask0__[(pos)&0x07U])
#define BITSET_BIT_RMASK1(num) (__bitset_bit_rmask1__[(num)])
#define BITSET_BIT_LMASK1(num) (__bitset_bit_lmask1__[(num)])

#define BITSET_GET_RMASK1(x) BITSET_BIT_RMASK1(BITSET_BITNUM(x))
#define BITSET_GET_RHALFMASK1(x) BITSET_BIT_RMASK1(BITSET_HALF(x))
#define BITSET_GET_LMASK1(x) BITSET_BIT_LMASK1(BITSET_BITNUM(x))
#define BITSET_GET_LHALFMASK1(x) BITSET_BIT_LMASK1(BITSET_HALF(x))

#define BITSET_BITPOS_UPDATE(x, pos)                                           \
  do {                                                                         \
    BITSET_BITPOS(x) = (pos)&0x07U;                                            \
    BITSET_BITNUM(x) = BITSET_POS2NUM(BITSET_BITPOS(x));                       \
    BITSET_HALF(x) = (BITSET_BITNUM(x) - 4);                                   \
    BITSET_GTHALF(x) = (4 < BITSET_BITNUM(x)) ? CGRAPH_TRUE : CGRAPH_FALSE;    \
    (x)->data[(x)->len - 1] &= BITSET_GET_RMASK1(x);                           \
  } while (0)
#define BITSET_BITNUM_UPDATE(x, num)                                           \
  do {                                                                         \
    BITSET_BITPOS(x) = (num)&0x07U;                                            \
    BITSET_BITNUM(x) = (num);                                                  \
    BITSET_HALF(x) = (BITSET_BITNUM(x) - 4);                                   \
    BITSET_GTHALF(x) = (4 < BITSET_BITNUM(x)) ? CGRAPH_TRUE : CGRAPH_FALSE;    \
    (x)->data[(x)->len - 1] &= BITSET_GET_RMASK1(x);                           \
  } while (0)

/** template module */
#include "template_data.ct"

/** number of bytes needed to store the given number of bits */
static cgraph_size_t FUNCTION(NAME, _bits2bytes)(const cgraph_size_t bits) {
  return (bits + DATA_BITS - 1) >> DATA_L2BITS;
}

/** read one bit at a valid position (bit 0 is the least significant bit) */
static DATA_TYPE FUNCTION(NAME, _getbit)(const TYPE *cthis,
                                        const cgraph_size_t pos) {
  return (DATA_TYPE)((cthis->data[pos >> DATA_L2BITS] >>
                      (pos & (DATA_BITS - 1))) &
                     0x01U);
}

/** write one bit at a valid position (bit 0 is the least significant bit) */
static void FUNCTION(NAME, _putbit)(TYPE *cthis, const cgraph_size_t pos,
                                    const DATA_TYPE bit) {
  DATA_TYPE *data = &(cthis->data[pos >> DATA_L2BITS]);
  if (CGRAPH_TRUE == bit) {
    *data |= BITSET_BIT_MASK1(pos);
  } else {
    *data &= BITSET_BIT_MASK0(pos);
  }
}

/** update the width metadata without reallocating the data memory */
static TYPE *FUNCTION(NAME, _setbits)(TYPE *cthis, const cgraph_size_t bits) {
  cgraph_size_t len;
  if ((NULL == cthis) || (0 >= bits)) {
    return cthis;
  }
  len = FUNCTION(NAME, _bits2bytes)(bits);
  if (len > cthis->size) {
    return cthis;
  }
  cthis->len = len;
  BITSET_BITNUM_UPDATE(cthis, bits - ((len - 1) << DATA_L2BITS));

  return cthis;
}

/** copy x into y, allocating y when it is NULL */
static TYPE *FUNCTION(NAME, _assign)(const TYPE *x, TYPE *y) {
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) || (x == y)) {
    return y;
  }
  error = CGRAPH_FALSE;
  y = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), x->len, &error);
  if ((NULL == y) || (CGRAPH_FALSE != error)) {
    return y;
  }
  cgraph_memcpy(y->data, x->data, x->len);
  y->len = x->len;
  y->firstbyte = x->firstbyte;

  return y;
}

/** resize z to the given width and clear all its bits */
static TYPE *FUNCTION(NAME, _resize)(TYPE *z, const cgraph_size_t bits,
                                     cgraph_bool_t *error) {
  cgraph_size_t len = FUNCTION(NAME, _bits2bytes)(bits);
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, error);
  if (!((NULL != z) && (CGRAPH_FALSE == *error))) {
    return z;
  }
  cgraph_memset(z->data, DATA_ZERO, len);
  z->len = len;
  BITSET_BITNUM_UPDATE(z, bits - ((len - 1) << DATA_L2BITS));

  return z;
}

/**
 * @brief Print the value to a file stream for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, fprint)(FILE *fp, const TYPE *cthis) {
  return FUNCTION(NAME, fprinth)(fp, cthis);
}

/**
 * @brief Print the value in binary form for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, fprintb)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t i, j;
  DATA_TYPE *data;
  if (!CGRAPH_HASDATA(cthis)) {
    return len;
  }
  data = CGRAPH_DATA_TADDR(cthis);
  len = 2 + BITSET_BITS_NUM(cthis);
#ifdef DEBUG
  cgraph_file_fprintfln(stdout, "pos %d num %d gthalf %d bits num %ld",
                        BITSET_BITPOS(cthis), BITSET_BITNUM(cthis),
                        BITSET_GTHALF(cthis), BITSET_BITS_NUM(cthis));
#endif
  fputs("0b", fp);
  for (j = BITSET_BITNUM(cthis); 0 < j; j--) {
    fputc(cgraph_math_dec2bin(*data & BITSET_BIT_MASK1(j - 1)), fp);
  }
  for (i = 1, data--; i < cthis->len; i++, data--) {
    for (j = DATA_BITS; 0 < j; j--) {
      fputc(cgraph_math_dec2bin(*data & BITSET_BIT_MASK1(j - 1)), fp);
    }
  }

  return len;
}

/**
 * @brief Print the value in hexadecimal form for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, fprinth)(FILE *fp, const TYPE *cthis) {
  cgraph_size_t len = 0, i;
  DATA_TYPE *data;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return len;
  }
  i = 0;
  data = CGRAPH_DATA_TADDR(cthis);
  len = 2 + (cthis->len - 1) * 2 + (BITSET_GTHALF(cthis) ? 2 : 1);
  fputs("0x", fp);
  if (BITSET_GTHALF(cthis)) {
    fputc(cgraph_math_dec2hex((*data >> 4) & BITSET_GET_RHALFMASK1(cthis)),
          fp);
    fputc(cgraph_math_dec2hex((*data) & 0xFU), fp);
  } else {
    fputc(cgraph_math_dec2hex((*data) & BITSET_GET_RMASK1(cthis)), fp);
  }
  for (i = 1, data--; i < cthis->len; i++, data--) {
    fputc(cgraph_math_dec2hex((*data >> 4) & 0xFU), fp);
    fputc(cgraph_math_dec2hex((*data) & 0xFU), fp);
  }

  return len;
}

/**
 * @brief Format the value into a character buffer for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, snprint)(cgraph_char_t *cbuf,
                                      const cgraph_size_t size,
                                      const TYPE *cthis) {
  return FUNCTION(NAME, snprinth)(cbuf, size, cthis);
}

/**
 * @brief Format the value in binary form into a buffer for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, snprintb)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t i, j, _size;
  DATA_TYPE *data;
  if (!((NULL != cbuf) && (2 < size) && CGRAPH_HASDATA(cthis))) {
    return len;
  }
  _size = size - 1;
  data = CGRAPH_DATA_TADDR(cthis);
  cbuf[len++] = '0';
  cbuf[len++] = 'b';
  for (j = BITSET_BITNUM(cthis); (len < _size) && (0 < j); j--) {
    cbuf[len++] = cgraph_math_dec2bin(*data & BITSET_BIT_MASK1(j - 1));
  }
  for (i = 1, data--; (i < cthis->len) && (len < _size); data--, i++) {
    for (j = DATA_BITS; (len < _size) && (0 < j); j--) {
      cbuf[len++] = cgraph_math_dec2bin(*data & BITSET_BIT_MASK1(j - 1));
    }
  }
  cbuf[len] = '\0';

  return len;
}

/**
 * @brief Format the value in hexadecimal form into a buffer for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, snprinth)(cgraph_char_t *cbuf,
                                       const cgraph_size_t size,
                                       const TYPE *cthis) {
  cgraph_size_t len = 0, i, _size;
  DATA_TYPE *data;
  if ((NULL == cbuf) || (2 >= size) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(cthis))) {
    return len;
  }
  i = 0;
  _size = size - 1;
  data = CGRAPH_DATA_TADDR(cthis);
  cbuf[len++] = '0';
  cbuf[len++] = 'x';
  if (BITSET_GTHALF(cthis) && (len < _size)) {
    cbuf[len++] =
        cgraph_math_dec2hex((*data >> 4) & BITSET_GET_RHALFMASK1(cthis));
  }
  if (BITSET_GTHALF(cthis) && (len < _size)) {
    cbuf[len++] = cgraph_math_dec2hex((*data) & 0xFU);
  }
  if ((CGRAPH_FALSE == BITSET_GTHALF(cthis)) && (len < _size)) {
    cbuf[len++] = cgraph_math_dec2hex((*data) & BITSET_GET_RMASK1(cthis));
  }
  for (i = 1, data--; (i < cthis->len) && (len < _size); data--, i++) {
    if (len >= _size) {
      break;
    }
    cbuf[len++] = cgraph_math_dec2hex((*data >> 4) & 0xFU);
    if (len >= _size) {
      break;
    }
    cbuf[len++] = cgraph_math_dec2hex(*data & 0xFU);
  }
  cbuf[len] = '\0';

  return len;
}

/**
 * @brief Compute a hash of the value for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, hash)(const TYPE *cthis) {
  cgraph_size_t hash = USIZE_C(0);
  cgraph_size_t i;
  if (!CGRAPH_HASDATA(cthis)) {
    return CGRAPH_ABS(hash);
  }
  i = cthis->len - 1;
  hash = (hash << 4) ^ (hash >> 28) ^
         (cthis->data[i] & BITSET_GET_RMASK1(cthis));
  for (i--; i >= 0; i--) {
    hash = (hash << 4) ^ (hash >> 28) ^ cthis->data[i];
  }

  return CGRAPH_ABS(hash);
}

/**
 * @brief Validate the internal state of the value for cgraph_bitset_t
 */
cgraph_bool_t FUNCTION(NAME, check)(const TYPE *cthis) {
  return CGRAPH_TEST(
      CGRAPH_HASDATA(cthis) && (cthis->len <= cthis->size) &&
      (0 < BITSET_BITNUM(cthis)) && (DATA_BITS >= BITSET_BITNUM(cthis)) &&
      (BITSET_BITPOS(cthis) == (BITSET_BITNUM(cthis) & 0x07U)) &&
      ((cgraph_size_t)BITSET_HALF(cthis) ==
       ((BITSET_BITNUM(cthis) - 4) & 0x0FU)) &&
      (BITSET_GTHALF(cthis) ==
       ((4 < BITSET_BITNUM(cthis)) ? CGRAPH_TRUE : CGRAPH_FALSE)) &&
      (DATA_ZERO ==
       (cthis->data[cthis->len - 1] & BITSET_GET_LMASK1(cthis))));
}

/**
 * @brief Return the sign bit information for cgraph_bitset_t
 */
__INLINE__ cgraph_int_t FUNCTION(NAME, signbit)(const TYPE *cthis) {
  /** a bitset is an unsigned type, so an existing object is always positive */
  return CGRAPH_TEST(NULL != cthis);
}

/**
 * @brief Update the bit position metadata for cgraph_bitset_t
 */
extern TYPE *FUNCTION(NAME, updatepos)(TYPE *cthis, const cgraph_size_t pos) {
  if (NULL == cthis) {
    return cthis;
  }
  if (1 > cthis->len) {
    cthis->len = 1;
    cthis->data[0] = DATA_ZERO;
  }
  BITSET_BITPOS_UPDATE(cthis, pos);

  return cthis;
}

/**
 * @brief Update the bit count metadata for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, updatenum)(TYPE *cthis, const cgraph_size_t num) {
  cgraph_size_t _num;
  if (NULL == cthis) {
    return cthis;
  }
  _num = ((0 < num) && (DATA_BITS >= num)) ? num : DATA_BITS;
  if (1 > cthis->len) {
    cthis->len = 1;
    cthis->data[0] = DATA_ZERO;
  }
  BITSET_BITNUM_UPDATE(cthis, _num);

  return cthis;
}

/**
 * @brief Allocate a bitset with a given bit capacity for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, bitcalloc)(const cgraph_size_t len_bits,
                                const cgraph_size_t size_bits) {
  /** at least one bit is always stored, size_bits is the capacity in bits */
  cgraph_size_t bits = (0 < len_bits) ? len_bits : 1;
  cgraph_size_t size = (bits < size_bits) ? size_bits : bits;
  TYPE *cthis =
      FUNCTION(NAME, calloc)(DATA_ID, FUNCTION(NAME, _bits2bytes)(size));
  if (NULL == cthis) {
    return cthis;
  }
  FUNCTION(NAME, _setbits)(cthis, bits);

  return cthis;
}

/**
 * @brief Read one bit for cgraph_bitset_t
 */
DATA_TYPE FUNCTION(NAME, bit)(const TYPE *cthis, const cgraph_size_t postion) {
  DATA_TYPE bit = 0;
  cgraph_size_t bits, _postion;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return bit;
  }
  bits = BITSET_BITS_NUM(cthis);
  _postion = BITSET_POS2POS(postion, bits);
  if (!((0 <= _postion) && (_postion < bits))) {
    return bit;
  }
  bit = FUNCTION(NAME, _getbit)(cthis, _postion);

  return bit;
}

/**
 * @brief Set one bit for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, set)(TYPE *cthis, const cgraph_size_t postion) {
  cgraph_size_t bits, _postion;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  _postion = BITSET_POS2POS(postion, bits);
  if (!((0 <= _postion) && (_postion < bits))) {
    return cthis;
  }
  FUNCTION(NAME, _putbit)(cthis, _postion, DATA_ONE);

  return cthis;
}

/**
 * @brief Clear one bit for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, clr)(TYPE *cthis, const cgraph_size_t postion) {
  cgraph_size_t bits, _postion;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  _postion = BITSET_POS2POS(postion, bits);
  if (!((0 <= _postion) && (_postion < bits))) {
    return cthis;
  }
  FUNCTION(NAME, _putbit)(cthis, _postion, DATA_ZERO);

  return cthis;
}

/**
 * @brief extract the bits in the inclusive range [min, max]
 * @return a new bitset whose bit 0 is the bit min of cthis, or NULL when the
 *         range does not intersect the bitset or the memory allocation fails
 */
TYPE *FUNCTION(NAME, bits)(const TYPE *cthis, const cgraph_size_t min,
                           const cgraph_size_t max) {
  TYPE *res = NULL;
  cgraph_size_t bits, _min, _max, i, len;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return res;
  }
  bits = BITSET_BITS_NUM(cthis);
  _min = BITSET_POS2POS(min, bits);
  _max = BITSET_POS2POS(max, bits);
  if (_min > _max) {
    cgraph_size_t tmp = _min;
    _min = _max;
    _max = tmp;
  }
  _min = (0 > _min) ? 0 : _min;
  _max = (bits <= _max) ? (bits - 1) : _max;
  if (_min > _max) {
    return res;
  }
  len = _max - _min + 1;
  res = FUNCTION(NAME, bitcalloc)(len, len);
  if (NULL == res) {
    return res;
  }
  for (i = 0; i < len; i++) {
    if (CGRAPH_FALSE == FUNCTION(NAME, bit)(cthis, _min + i)) {
      continue;
    }
    FUNCTION(NAME, _putbit)(res, i, DATA_ONE);
  }

  return res;
}

/** supplementary pointer-API functions declared by cgraph_template_data.ht */
cgraph_char_t *FUNCTION(NAME, encode)(const TYPE *cthis) {
  static cgraph_char_t cbuf[4096];
  FUNCTION(NAME, snprinth)(cbuf, sizeof(cbuf), cthis);

  return cbuf;
}

/**
 * @brief Decode a value from a string for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, decode)(const cgraph_char_t *cstr, const cgraph_size_t len,
                             cgraph_bool_t *error) {
  cgraph_bool_t _error = CGRAPH_TRUE;
  cgraph_size_t start = 0, width = 4, digits = 0, i;
  TYPE *res;
  if ((NULL == cstr) || (0 >= len)) {
    res = FUNCTION(NAME, bitcalloc)(1, 1);
    if (NULL != error) {
      *error = _error;
    }
    return res;
  }
  if ((2 <= len) && ('0' == cstr[0]) && (('x' == cstr[1]) || ('X' == cstr[1]))) {
    start = 2;
    width = 4;
  } else if ((2 <= len) && ('0' == cstr[0]) &&
             (('b' == cstr[1]) || ('B' == cstr[1]))) {
    start = 2;
    width = 1;
  }
  for (i = start; i < len; i++) {
    if (cgraph_math_isspace(cstr[i])) {
      continue;
    }
    if ((1 == width) && (('0' != cstr[i]) && ('1' != cstr[i]))) {
      break;
    }
    if ((4 == width) && (0 > cgraph_math_hex2dec(cstr[i]))) {
      break;
    }
    digits += 1;
  }
  res = FUNCTION(NAME, bitcalloc)((0 < digits) ? (digits * width) : 1,
                                  (0 < digits) ? (digits * width) : 1);
  if (NULL == res) {
    if (NULL != error) {
      *error = CGRAPH_TRUE;
    }
    return NULL;
  }
  if (0 < digits) {
    cgraph_size_t nib = 0;
    _error = CGRAPH_FALSE;
    for (i = len; i > start; i--) {
      cgraph_int_t v;
      cgraph_size_t j;
      if (cgraph_math_isspace(cstr[i - 1])) {
        continue;
      }
      v = (1 == width) ? (cstr[i - 1] - '0')
                       : cgraph_math_hex2dec(cstr[i - 1]);
      if ((0 > v) || (v >= (cgraph_int_t)(1 << width))) {
        _error = CGRAPH_TRUE;
        break;
      }
      for (j = 0; j < width; j++) {
        if (0 != (v & (1 << j))) {
          FUNCTION(NAME, _putbit)(res, nib * width + j, DATA_ONE);
        }
      }
      nib += 1;
    }
    FUNCTION(NAME, fmt)(res);
  }
  if (NULL == error) {
    return res;
  }
  *error = _error;

  return res;
}

/**
 * @brief Compute the absolute difference of two values for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, abssub)(const TYPE *x, const TYPE *y, TYPE *z) {
  return FUNCTION(NAME, sub)(x, y, z);
}

/**
 * @brief Compute the cube root for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, cube)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Truncate to the integer part for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, int)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Divide two values using integer division for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, idiv)(const TYPE *x, const TYPE *y, TYPE *z) {
  return FUNCTION(NAME, div)(x, y, z);
}

/**
 * @brief Compute the remainder of a division for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, mod)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *q = FUNCTION(NAME, div)(x, y, NULL);
  TYPE *p;
  if (NULL == q) {
    return z;
  }
  p = FUNCTION(NAME, mul)(y, q, NULL);
  FUNCTION(NAME, free)(q);
  if (NULL == p) {
    return z;
  }
  z = FUNCTION(NAME, sub)(x, p, z);
  FUNCTION(NAME, free)(p);

  return z;
}

/**
 * @brief Square a value for cgraph_bitset_t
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
  cthis = FUNCTION(NAME, _assign)(t, cthis);
  FUNCTION(NAME, free)(t);

  return cthis;
}

/**
 * @brief Cube a value for cgraph_bitset_t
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
  cthis = FUNCTION(NAME, _assign)(t2, cthis);
  FUNCTION(NAME, free)(t2);

  return cthis;
}

/**
 * @brief Return the multiplicative inverse for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, inv)(TYPE *cthis) {
  cgraph_bool_t error = CGRAPH_FALSE;
  if (NULL == cthis) {
    return cthis;
  }
  if ((CGRAPH_TRUE == FUNCTION(NAME, iszero)(cthis)) ||
      ((1 == FUNCTION(NAME, cntones)(cthis)) &&
       (CGRAPH_TRUE == FUNCTION(NAME, bit)(cthis, 0)))) {
    return cthis;
  }
  cthis = FUNCTION(NAME, _resize)(cthis, 1, &error);
  if (!((NULL != cthis) && (CGRAPH_FALSE == error))) {
    return cthis;
  }
  cthis->data[0] = DATA_ZERO;

  return cthis;
}

/**
 * @brief Normalize a value to unit magnitude for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, std)(TYPE *cthis) {
  cgraph_bool_t error = CGRAPH_FALSE;
  if ((NULL == cthis) || (CGRAPH_TRUE == FUNCTION(NAME, iszero)(cthis))) {
    return cthis;
  }
  cthis = FUNCTION(NAME, _resize)(cthis, 1, &error);
  if (!((NULL != cthis) && (CGRAPH_FALSE == error))) {
    return cthis;
  }
  FUNCTION(NAME, _putbit)(cthis, 0, DATA_ONE);

  return cthis;
}

/**
 * @brief Compute the inverse square root for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, sqrt_inv)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Reverse the value or its component order for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, rev)(const TYPE *cthis) {
  TYPE *res;
  cgraph_size_t bits =
      (CGRAPH_HASDATA(cthis)) ? BITSET_BITS_NUM(cthis) : 1;
  res = FUNCTION(NAME, bitcalloc)(bits, bits);
  if (NULL == res) {
    return res;
  }
  res = FUNCTION(NAME, _assign)(cthis, res);
  res = FUNCTION(NAME, swapbit1)(res);

  return res;
}

/**
 * @brief Transpose or swap components of the value for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, trans)(const TYPE *cthis) {
  TYPE *res;
  cgraph_size_t bits =
      (CGRAPH_HASDATA(cthis)) ? BITSET_BITS_NUM(cthis) : 1;
  res = FUNCTION(NAME, bitcalloc)(bits, bits);
  if (NULL == res) {
    return res;
  }
  res = FUNCTION(NAME, _assign)(cthis, res);

  return res;
}

/**
 * @brief Rotate the value left by the given count for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, rol)(TYPE *cthis, const cgraph_size_t len) {
  cgraph_size_t bits, k, i;
  TYPE *src;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  if (1 >= bits) {
    return cthis;
  }
  k = ((len % bits) + bits) % bits;
  if (0 == k) {
    return cthis;
  }
  src = FUNCTION(NAME, bitcalloc)(bits, bits);
  if (NULL == src) {
    return cthis;
  }
  src = FUNCTION(NAME, _assign)(cthis, src);
  for (i = 0; i < bits; i++) {
    cgraph_size_t j = (i + bits - k) % bits;
    FUNCTION(NAME, _putbit)(cthis, i, FUNCTION(NAME, _getbit)(src, j));
  }
  FUNCTION(NAME, free)(src);

  return cthis;
}

/**
 * @brief Rotate the value right by the given count for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, ror)(TYPE *cthis, const cgraph_size_t len) {
  return FUNCTION(NAME, rol)(cthis, -len);
}

/**
 * @brief Check whether the value is positive for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispos)(const TYPE *cthis) {
  return CGRAPH_TEST(NULL != cthis);
}

/**
 * @brief Check whether the value is negative for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isneg)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is NaN for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isnan)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is infinite for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isinf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is positive infinity for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispinf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is negative infinity for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isninf)(const TYPE *cthis) {
  (void)cthis;
  return CGRAPH_FALSE;
}

/**
 * @brief Check whether the value is NaN or invalid for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isx)(const TYPE *cthis) {
  return FUNCTION(NAME, isnan)(cthis);
}

/**
 * @brief Check whether the value is infinite for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isz)(const TYPE *cthis) {
  return FUNCTION(NAME, isinf)(cthis);
}

/**
 * @brief Check whether the value is even for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, iseven)(const TYPE *cthis) {
  return CGRAPH_TEST(CGRAPH_FALSE == FUNCTION(NAME, bit)(cthis, 0));
}

/**
 * @brief Check whether the value is odd for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, isodd)(const TYPE *cthis) {
  return CGRAPH_TEST(CGRAPH_TRUE == FUNCTION(NAME, bit)(cthis, 0));
}

/**
 * @brief Check whether the value is a power of two for cgraph_bitset_t
 */
__INLINE__ cgraph_bool_t FUNCTION(NAME, ispow2)(const TYPE *cthis) {
  return CGRAPH_TEST(1 == FUNCTION(NAME, cntones)(cthis));
}

/**
 * @brief Compute the arithmetic mean of two values for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, mean)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *sum = FUNCTION(NAME, add)(x, y, NULL);
  if (NULL == sum) {
    return z;
  }
  FUNCTION(NAME, shr)(sum, 1);
  z = FUNCTION(NAME, _assign)(sum, z);
  FUNCTION(NAME, free)(sum);

  return z;
}

/**
 * @brief Compute the harmonic mean of two values for cgraph_bitset_t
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
 * @brief Compute the variance-like difference of two values for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, varsub)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *m = FUNCTION(NAME, mean)(x, y, NULL);
  TYPE *dx = NULL, *dy = NULL, *dx2 = NULL, *dy2 = NULL, *sum = NULL;
  TYPE *two = FUNCTION(NAME, bitcalloc)(2, 2);
  if (NULL != two) {
    FUNCTION(NAME, _putbit)(two, 1, DATA_ONE);
    FUNCTION(NAME, fmt)(two);
  }
  if (NULL == m) {
    FUNCTION(NAME, free)(two);
    return z;
  }
  dx = FUNCTION(NAME, sub)(x, m, NULL);
  dy = FUNCTION(NAME, sub)(y, m, NULL);
  dx2 = FUNCTION(NAME, mul)(dx, dx, NULL);
  dy2 = FUNCTION(NAME, mul)(dy, dy, NULL);
  sum = FUNCTION(NAME, add)(dx2, dy2, NULL);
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
 *        cgraph_bitset_t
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

/**
 * @brief Initialize a value from a float32 value for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, initf32)(TYPE *cthis, const cgraph_float32_t data) {
  cgraph_float64_t d = (cgraph_float64_t)data;
  cgraph_uint64_t v = 0;
  cgraph_bool_t error = CGRAPH_FALSE;
  cgraph_size_t i;
  if (NULL == cthis) {
    return cthis;
  }
  if (0.0 < d) {
    v = (d >= 18446744073709551616.0) ? ~(cgraph_uint64_t)0
                                      : (cgraph_uint64_t)d;
  }
  cthis = FUNCTION(NAME, _resize)(cthis, 64, &error);
  if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
    return cthis;
  }
  for (i = 0; i < 64; i++) {
    if (0 != ((v >> i) & 1)) {
      FUNCTION(NAME, _putbit)(cthis, i, DATA_ONE);
    }
  }

  return FUNCTION(NAME, fmt)(cthis);
}

/**
 * @brief Initialize a value from a float64 value for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, initf64)(TYPE *cthis, const cgraph_float64_t data) {
  cgraph_uint64_t v = 0;
  cgraph_bool_t error = CGRAPH_FALSE;
  cgraph_size_t i;
  if (NULL == cthis) {
    return cthis;
  }
  if (0.0 < data) {
    v = (data >= 18446744073709551616.0) ? ~(cgraph_uint64_t)0
                                         : (cgraph_uint64_t)data;
  }
  cthis = FUNCTION(NAME, _resize)(cthis, 64, &error);
  if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
    return cthis;
  }
  for (i = 0; i < 64; i++) {
    if (0 != ((v >> i) & 1)) {
      FUNCTION(NAME, _putbit)(cthis, i, DATA_ONE);
    }
  }

  return FUNCTION(NAME, fmt)(cthis);
}

/**
 * @brief Convert the value to float32 for cgraph_bitset_t
 */
cgraph_float32_t FUNCTION(NAME, tof32_s)(const TYPE *cthis) {
  return (cgraph_float32_t)FUNCTION(NAME, tof64_s)(cthis);
}

/**
 * @brief Convert the value to float64 for cgraph_bitset_t
 */
cgraph_float64_t FUNCTION(NAME, tof64_s)(const TYPE *cthis) {
  cgraph_float64_t res = 0.0;
  cgraph_size_t i;
  if (!CGRAPH_HASDATA(cthis)) {
    return res;
  }
  i = BITSET_BITS_NUM(cthis);
  for (; 0 < i; i--) {
    res = res * 2.0 + (cgraph_float64_t)FUNCTION(NAME, _getbit)(cthis, i - 1);
  }

  return res;
}

/**
 * @brief set all bits in the inclusive range [min, max]
 * @details negative positions are counted from the end of the bitset, and the
 *          endpoints are exchanged when min is greater than max
 */
TYPE *FUNCTION(NAME, sets)(TYPE *cthis, const cgraph_size_t min,
                           const cgraph_size_t max) {
  cgraph_size_t bits, _min, _max, _min_byte, _min_bit, _max_byte, _max_bit, i;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  _min = BITSET_POS2POS(min, bits);
  _max = BITSET_POS2POS(max, bits);
  if (_min > _max) {
    cgraph_size_t tmp = _min;
    _min = _max;
    _max = tmp;
  }
  _min = (0 > _min) ? 0 : _min;
  _max = (bits <= _max) ? (bits - 1) : _max;
  if (_min > _max) {
    return cthis;
  }
  _min_byte = BITSET_BYTE_POSTION(_min);
  _min_bit = BITSET_BIT_POSTION(_min);
  _max_byte = BITSET_BYTE_POSTION(_max);
  _max_bit = BITSET_BIT_POSTION(_max);
  if (_min_byte == _max_byte) {
    cthis->data[_min_byte] |=
        (DATA_TYPE)(BITSET_BIT_RMASK1(_max_bit + 1) &
                    BITSET_BIT_LMASK1(_min_bit));
  } else {
    cthis->data[_min_byte] |= BITSET_BIT_LMASK1(_min_bit);
    cthis->data[_max_byte] |= BITSET_BIT_RMASK1(_max_bit + 1);
    for (i = _min_byte + 1; i < _max_byte; i++) {
      cthis->data[i] = DATA_ONES;
    }
  }

  return cthis;
}

/**
 * @brief clear all bits in the inclusive range [min, max]
 * @details negative positions are counted from the end of the bitset, and the
 *          endpoints are exchanged when min is greater than max
 */
TYPE *FUNCTION(NAME, clrs)(TYPE *cthis, const cgraph_size_t min,
                           const cgraph_size_t max) {
  cgraph_size_t bits, _min, _max, _min_byte, _min_bit, _max_byte, _max_bit, i;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  _min = BITSET_POS2POS(min, bits);
  _max = BITSET_POS2POS(max, bits);
  if (_min > _max) {
    cgraph_size_t tmp = _min;
    _min = _max;
    _max = tmp;
  }
  _min = (0 > _min) ? 0 : _min;
  _max = (bits <= _max) ? (bits - 1) : _max;
  if (_min > _max) {
    return cthis;
  }
  _min_byte = BITSET_BYTE_POSTION(_min);
  _min_bit = BITSET_BIT_POSTION(_min);
  _max_byte = BITSET_BYTE_POSTION(_max);
  _max_bit = BITSET_BIT_POSTION(_max);
  if (_min_byte == _max_byte) {
    cthis->data[_min_byte] &=
        (DATA_TYPE)(~(BITSET_BIT_RMASK1(_max_bit + 1) &
                      BITSET_BIT_LMASK1(_min_bit)));
  } else {
    cthis->data[_min_byte] &= BITSET_BIT_RMASK1(_min_bit);
    cthis->data[_max_byte] &= BITSET_BIT_LMASK1(_max_bit + 1);
    for (i = _min_byte + 1; i < _max_byte; i++) {
      cthis->data[i] = DATA_ZERO;
    }
  }

  return cthis;
}

/**
 * @brief shift the whole bit vector left by len bits
 * @details the width grows by len bits, so the low len bits become zero
 */
TYPE *FUNCTION(NAME, shl)(TYPE *cthis, const cgraph_size_t len) {
  cgraph_size_t bits, new_bits, old_len, new_len, bytes, byte, i;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) || (0 >= len)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  new_bits = bits + len;
  if (len > (CGRAPH_SIZE_MAX - bits)) {
    return cthis;
  }
  old_len = cthis->len;
  new_len = FUNCTION(NAME, _bits2bytes)(new_bits);
  bytes = FUNCTION(DATA_NAME, bitfloor)(len);
  byte = FUNCTION(DATA_NAME, bitmod)(len);
  error = CGRAPH_FALSE;
  if (new_len > cthis->size) {
    cthis = FUNCTION(NAME, realloc)(cthis, DATA_ID, cthis->size, new_len,
                                    &error);
  }
  if ((NULL == cthis) || (CGRAPH_FALSE != error)) {
    return cthis;
  }
  /** move the bytes from the most significant end to keep the order */
  for (i = new_len; 0 < i; i--) {
    cgraph_size_t j = i - 1, src = j - bytes;
    DATA_TYPE value = DATA_ZERO;
    if (0 > src) {
      cthis->data[j] = value;
      continue;
    }
    if (src < old_len) {
      value = (DATA_TYPE)(cthis->data[src] << byte);
    }
    if ((0 < byte) && (0 < src) && ((src - 1) < old_len)) {
      value |= (DATA_TYPE)(cthis->data[src - 1] >> (DATA_BITS - byte));
    }
    cthis->data[j] = value;
  }
  FUNCTION(NAME, _setbits)(cthis, new_bits);

  return cthis;
}

/**
 * @brief shift the whole bit vector right by len bits
 * @details the width shrinks by len bits, but at least one zero bit remains
 */
TYPE *FUNCTION(NAME, shr)(TYPE *cthis, const cgraph_size_t len) {
  cgraph_size_t bits, old_len, new_bits, new_len, bytes, byte, i;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(cthis)) || (0 >= len)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  old_len = cthis->len;
  if (bits <= len) {
    cthis->len = 1;
    cthis->data[0] = DATA_ZERO;
    BITSET_BITNUM_UPDATE(cthis, 1);
    return cthis;
  }
  new_bits = bits - len;
  new_len = FUNCTION(NAME, _bits2bytes)(new_bits);
  bytes = FUNCTION(DATA_NAME, bitfloor)(len);
  byte = FUNCTION(DATA_NAME, bitmod)(len);
  /** move the bytes from the least significant end */
  for (i = 0; i < new_len; i++) {
    cgraph_size_t src = i + bytes;
    DATA_TYPE value = DATA_ZERO;
    if (src >= old_len) {
      cthis->data[i] = value;
      continue;
    }
    value = (DATA_TYPE)(cthis->data[src] >> byte);
    if ((0 < byte) && ((src + 1) < old_len)) {
      value |= (DATA_TYPE)(cthis->data[src + 1] << (DATA_BITS - byte));
    }
    cthis->data[i] = value;
  }
  FUNCTION(NAME, _setbits)(cthis, new_bits);

  return cthis;
}

/**
 * @brief reverse the order of all valid bits (bit order becomes little endian)
 */
TYPE *FUNCTION(NAME, swapbit1)(TYPE *cthis) {
  cgraph_size_t i, j, bits;
  if (!CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  for (i = 0, j = bits - 1; i < j; i++, j--) {
    DATA_TYPE left = FUNCTION(NAME, _getbit)(cthis, i),
              right = FUNCTION(NAME, _getbit)(cthis, j);
    FUNCTION(NAME, _putbit)(cthis, i, right);
    FUNCTION(NAME, _putbit)(cthis, j, left);
  }

  return cthis;
}

/**
 * @brief reverse the order of bytes, valid when the bit width is a multiple
 *        of DATA_BITS (bytes); otherwise the value is left unchanged
 */
TYPE *FUNCTION(NAME, swapbit8)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (!(CGRAPH_HASDATA(cthis) && (0 == (BITSET_BITS_NUM(cthis) % DATA_BITS)))) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i++, j--) {
    DATA_SWAP(cthis->data[i], cthis->data[j]);
  }

  return cthis;
}

/**
 * @brief reverse the order of 16-bit units, valid when the bit width is a
 *        multiple of 16; otherwise the value is left unchanged
 */
TYPE *FUNCTION(NAME, swapbit16)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (!(CGRAPH_HASDATA(cthis) && (0 == (BITSET_BITS_NUM(cthis) % 16)))) {
    return cthis;
  }
  for (i = 0, j = cthis->len - 1; i < j; i += 2, j -= 2) {
    DATA_SWAP(cthis->data[i], cthis->data[j - 1]);
    DATA_SWAP(cthis->data[i + 1], cthis->data[j]);
  }

  return cthis;
}

/**
 * @brief reverse the order of 32-bit units, valid when the bit width is a
 *        multiple of 32; otherwise the value is left unchanged
 */
TYPE *FUNCTION(NAME, swapbit32)(TYPE *cthis) {
  cgraph_size_t i, j;
  if (!(CGRAPH_HASDATA(cthis) && (0 == (BITSET_BITS_NUM(cthis) % 32)))) {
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

/** the number of bits needed to represent the value (zero is one bit) */
cgraph_size_t FUNCTION(NAME, abitlen)(const TYPE *cthis) {
  cgraph_size_t len = 0;
  cgraph_size_t i;
  if (!CGRAPH_HASDATA(cthis)) {
    return len;
  }
  i = cthis->len;
  while ((1 < i) && (DATA_ZERO == cthis->data[i - 1])) {
    i--;
  }
  len = (i - 1) * DATA_BITS + cgraph_math_abitlen(cthis->data[i - 1]);

  return len;
}

/**
 * @brief Count set bits for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, cntones)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  cgraph_size_t i, len;
  if (!CGRAPH_HASDATA(cthis)) {
    return cnt;
  }
  len = cthis->len - 1;
  for (i = 0; i < len; i++) {
    cnt += FUNCTION(DATA_NAME, cntones)(cthis->data[i]);
  }
  cnt += FUNCTION(DATA_NAME, cntones)(cthis->data[len] &
                                      BITSET_GET_RMASK1(cthis));

  return cnt;
}

/**
 * @brief Count clear bits for cgraph_bitset_t
 */
cgraph_size_t FUNCTION(NAME, cntzeros)(const TYPE *cthis) {
  cgraph_size_t cnt = 0;
  if (!CGRAPH_HASDATA(cthis)) {
    return cnt;
  }
  cnt = BITSET_BITS_NUM(cthis) - FUNCTION(NAME, cntones)(cthis);

  return cnt;
}

/**
 * @brief unsigned binary addition of x and y
 * @details z receives max(width(x), width(y)) + 1 bits, the result is
 *          normalized by fmt(), and z should not be the same object as x or y
 */
TYPE *FUNCTION(NAME, add)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, i;
  cgraph_bool_t error;
  cgraph_int_t carry;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  error = CGRAPH_FALSE;
  carry = 0;
  z = FUNCTION(NAME, _resize)(z, bits + 1, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < bits; i++) {
    cgraph_int_t sum = carry;
    if (i < xbits) {
      sum += FUNCTION(NAME, _getbit)(x, i);
    }
    if (i < ybits) {
      sum += FUNCTION(NAME, _getbit)(y, i);
    }
    FUNCTION(NAME, _putbit)(z, i, (DATA_TYPE)(sum & 0x01));
    carry = sum >> 1;
  }
  FUNCTION(NAME, _putbit)(z, bits, (DATA_TYPE)carry);
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief unsigned binary subtraction of y from x
 * @details the result is computed modulo 2^max(width(x), width(y)) and then
 *          normalized by fmt(); z should not be the same object as x or y
 */
TYPE *FUNCTION(NAME, sub)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, i;
  cgraph_bool_t error;
  cgraph_int_t borrow;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  error = CGRAPH_FALSE;
  borrow = 0;
  z = FUNCTION(NAME, _resize)(z, bits, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < bits; i++) {
    cgraph_int_t diff = -borrow;
    if (i < xbits) {
      diff += FUNCTION(NAME, _getbit)(x, i);
    }
    if (i < ybits) {
      diff -= FUNCTION(NAME, _getbit)(y, i);
    }
    if (0 > diff) {
      diff += 2;
      borrow = 1;
    } else {
      borrow = 0;
    }
    FUNCTION(NAME, _putbit)(z, i, (DATA_TYPE)(diff & 0x01));
  }
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief unsigned binary multiplication using the shift-and-add algorithm
 * @details z receives width(x) + width(y) bits and is normalized by fmt();
 *          z should not be the same object as x or y
 */
TYPE *FUNCTION(NAME, mul)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, i, j, k;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  if (ybits > (CGRAPH_SIZE_MAX - xbits)) {
    return z;
  }
  bits = xbits + ybits;
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, _resize)(z, bits, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < xbits; i++) {
    cgraph_int_t carry, sum;
    if (CGRAPH_FALSE == FUNCTION(NAME, _getbit)(x, i)) {
      continue;
    }
    carry = 0;
    for (j = 0; j < ybits; j++) {
      sum = FUNCTION(NAME, _getbit)(z, i + j) +
            FUNCTION(NAME, _getbit)(y, j) + carry;
      FUNCTION(NAME, _putbit)(z, i + j, (DATA_TYPE)(sum & 0x01));
      carry = sum >> 1;
    }
    for (k = i + ybits; (0 < carry) && (k < bits); k++) {
      sum = FUNCTION(NAME, _getbit)(z, k) + carry;
      FUNCTION(NAME, _putbit)(z, k, (DATA_TYPE)(sum & 0x01));
      carry = sum >> 1;
    }
  }
  FUNCTION(NAME, fmt)(z);

  return z;
}

/**
 * @brief unsigned binary division using the restoring long division algorithm
 * @return the quotient in z, or NULL when x or y is empty or y is zero;
 *         z should not be the same object as x or y
 */
TYPE *FUNCTION(NAME, div)(const TYPE *x, const TYPE *y, TYPE *z) {
  TYPE *res = NULL;
  cgraph_size_t xbits, ybits, i, k;
  TYPE *rem;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y)) ||
      (CGRAPH_FALSE != FUNCTION(NAME, iszero)(y))) {
    return res;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  rem = FUNCTION(NAME, bitcalloc)(ybits + 1, ybits + 1);
  if (NULL == rem) {
    return res;
  }
  error = CGRAPH_FALSE;
  res = FUNCTION(NAME, _resize)(z, xbits, &error);
  if ((NULL == res) || (CGRAPH_FALSE != error)) {
    res = NULL;
    goto fail;
  }
  for (i = xbits; 0 < i; i--) {
    cgraph_bool_t ge = CGRAPH_TRUE;
    cgraph_int_t borrow = 0, diff;
    /** rem = (rem << 1) | the next bit of x */
    for (k = ybits; 0 < k; k--) {
      FUNCTION(NAME, _putbit)(rem, k, FUNCTION(NAME, _getbit)(rem, k - 1));
    }
    FUNCTION(NAME, _putbit)(rem, 0, FUNCTION(NAME, _getbit)(x, i - 1));
    /** test whether rem >= y */
    for (k = ybits; 0 <= k; k--) {
      DATA_TYPE rb = FUNCTION(NAME, _getbit)(rem, k),
                yb = (k < ybits) ? FUNCTION(NAME, _getbit)(y, k)
                                 : DATA_ZERO;
      if (rb != yb) {
        ge = (rb > yb) ? CGRAPH_TRUE : CGRAPH_FALSE;
        break;
      }
    }
    if (CGRAPH_FALSE == ge) {
      continue;
    }
    for (k = 0; k <= ybits; k++) {
      diff = FUNCTION(NAME, _getbit)(rem, k) - borrow;
      if (k < ybits) {
        diff -= FUNCTION(NAME, _getbit)(y, k);
      }
      if (0 > diff) {
        diff += 2;
        borrow = 1;
      } else {
        borrow = 0;
      }
      FUNCTION(NAME, _putbit)(rem, k, (DATA_TYPE)(diff & 0x01));
    }
    FUNCTION(NAME, _putbit)(res, i - 1, DATA_ONE);
  }
  FUNCTION(NAME, fmt)(res);
fail:
  FUNCTION(NAME, free)(rem);

  return res;
}

/**
 * @brief Compare two values for equality for cgraph_bitset_t
 */
cgraph_bool_t FUNCTION(NAME, eq)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  cgraph_size_t i, len;
  DATA_TYPE rmask;
  if ((NULL == x) && (NULL == y)) {
    flag = CGRAPH_TRUE;
    return flag;
  }
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y)) || (x->len != y->len) ||
      (BITSET_BITNUM(x) != BITSET_BITNUM(y))) {
    return flag;
  }
  len = x->len - 1;
  rmask = BITSET_GET_RMASK1(x);
  for (flag = CGRAPH_TRUE, i = 0; i < len; i++) {
    if (x->data[i] != y->data[i]) {
      flag = CGRAPH_FALSE;
      break;
    }
  }
  if ((CGRAPH_TRUE != flag) ||
      ((x->data[len] & rmask) == (y->data[len] & rmask))) {
    return flag;
  }
  flag = CGRAPH_FALSE;

  return flag;
}

/**
 * @brief compare two bitsets as (width, value), the wider one is greater
 */
cgraph_bool_t FUNCTION(NAME, gt)(const TYPE *x, const TYPE *y) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (CGRAPH_HASDATA(x) && CGRAPH_HASDATA(y)) {
    if (x->len != y->len) {
      flag = (x->len > y->len) ? CGRAPH_TRUE : CGRAPH_FALSE;
    } else if (BITSET_BITNUM(x) != BITSET_BITNUM(y)) {
      flag = (BITSET_BITNUM(x) > BITSET_BITNUM(y)) ? CGRAPH_TRUE : CGRAPH_FALSE;
    } else {
      cgraph_size_t i = x->len - 1;
      DATA_TYPE rmask = BITSET_GET_RMASK1(x);
      while ((0 < i) && (x->data[i] == y->data[i])) {
        i--;
      }
      if (i > 0) {
        flag = (x->data[i] > y->data[i]) ? CGRAPH_TRUE : CGRAPH_FALSE;
      } else if (1 < x->len) {
        flag = (x->data[0] > y->data[0]) ? CGRAPH_TRUE : CGRAPH_FALSE;
      } else {
        flag = ((x->data[0] & rmask) > (y->data[0] & rmask)) ? CGRAPH_TRUE
                                                              : CGRAPH_FALSE;
      }
    }
  } else if (NULL != x) {
    flag = CGRAPH_TRUE;
  }

  return flag;
}

/**
 * @brief normalize the representation: remove empty high bytes, trim the
 *        metadata of the highest byte and clear all padding bits
 */
TYPE *FUNCTION(NAME, fmt)(TYPE *cthis) {
  cgraph_size_t num;
  if (!CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  while ((1 < cthis->len) &&
         (DATA_ZERO == cthis->data[cthis->len - 1])) {
    cthis->len -= 1;
  }
  num = cgraph_math_abitlen(cthis->data[cthis->len - 1]);
  BITSET_BITNUM_UPDATE(cthis, num);

  return cthis;
}

/**
 * @brief Compute the bitwise AND for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, and)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, len, i;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  len = FUNCTION(NAME, _bits2bytes)(bits);
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < len; i++) {
    DATA_TYPE xd = (i < x->len) ? x->data[i] : DATA_ZERO,
              yd = (i < y->len) ? y->data[i] : DATA_ZERO;
    z->data[i] = (DATA_TYPE)CGRAPH_AND(xd, yd);
  }
  FUNCTION(NAME, _setbits)(z, bits);

  return z;
}

/**
 * @brief Compute the bitwise OR for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, or)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, len, i;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  len = FUNCTION(NAME, _bits2bytes)(bits);
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < len; i++) {
    DATA_TYPE xd = (i < x->len) ? x->data[i] : DATA_ZERO,
              yd = (i < y->len) ? y->data[i] : DATA_ZERO;
    z->data[i] = (DATA_TYPE)CGRAPH_OR(xd, yd);
  }
  FUNCTION(NAME, _setbits)(z, bits);

  return z;
}

/**
 * @brief Compute the bitwise XOR for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, xor)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, len, i;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  len = FUNCTION(NAME, _bits2bytes)(bits);
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < len; i++) {
    DATA_TYPE xd = (i < x->len) ? x->data[i] : DATA_ZERO,
              yd = (i < y->len) ? y->data[i] : DATA_ZERO;
    z->data[i] = (DATA_TYPE)CGRAPH_XOR(xd, yd);
  }
  FUNCTION(NAME, _setbits)(z, bits);

  return z;
}

/**
 * @brief Compute the bitwise XNOR for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, xnor)(const TYPE *x, const TYPE *y, TYPE *z) {
  cgraph_size_t xbits, ybits, bits, len, i;
  cgraph_bool_t error;
  if ((CGRAPH_FALSE == CGRAPH_HASDATA(x)) ||
      (CGRAPH_FALSE == CGRAPH_HASDATA(y))) {
    return z;
  }
  xbits = BITSET_BITS_NUM(x);
  ybits = BITSET_BITS_NUM(y);
  bits = CGRAPH_MAX(xbits, ybits);
  len = FUNCTION(NAME, _bits2bytes)(bits);
  error = CGRAPH_FALSE;
  z = FUNCTION(NAME, realloc)(z, DATA_ID, CGRAPH_SIZE(z), len, &error);
  if ((NULL == z) || (CGRAPH_FALSE != error)) {
    return z;
  }
  for (i = 0; i < len; i++) {
    DATA_TYPE xd = (i < x->len) ? x->data[i] : DATA_ZERO,
              yd = (i < y->len) ? y->data[i] : DATA_ZERO;
    z->data[i] = (DATA_TYPE)CGRAPH_XNOR(xd, yd);
  }
  FUNCTION(NAME, _setbits)(z, bits);

  return z;
}

/**
 * @brief Compute the bitwise NOT for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, not )(const TYPE *x, TYPE *y) {
  cgraph_size_t len, bits, i;
  cgraph_bool_t error;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return y;
  }
  len = x->len;
  bits = BITSET_BITS_NUM(x);
  error = CGRAPH_FALSE;
  y = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), len, &error);
  if ((NULL == y) || (CGRAPH_FALSE != error)) {
    return y;
  }
  for (i = 0; i < len; i++) {
    y->data[i] = (DATA_TYPE)CGRAPH_NOT(x->data[i]);
  }
  FUNCTION(NAME, _setbits)(y, bits);

  return y;
}

/** a bitset is unsigned, so its absolute value is itself */
TYPE *FUNCTION(NAME, abs)(TYPE *cthis) { return cthis; }

/**
 * @brief two's complement negation inside the current bit width
 * @details the width is kept unchanged, so the result of zero is still zero
 */
TYPE *FUNCTION(NAME, opp)(TYPE *cthis) {
  cgraph_size_t bits, i;
  cgraph_int_t carry;
  if (!CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  bits = BITSET_BITS_NUM(cthis);
  carry = 1;
  for (i = 0; i < bits; i++) {
    FUNCTION(NAME, _putbit)(
        cthis, i,
        (CGRAPH_TRUE == FUNCTION(NAME, _getbit)(cthis, i)) ? DATA_ZERO
                                                           : DATA_ONE);
  }
  for (i = 0; (i < bits) && (1 == carry); i++) {
    if (CGRAPH_TRUE == FUNCTION(NAME, _getbit)(cthis, i)) {
      FUNCTION(NAME, _putbit)(cthis, i, DATA_ZERO);
    } else {
      FUNCTION(NAME, _putbit)(cthis, i, DATA_ONE);
      carry = 0;
    }
  }

  return cthis;
}

/**
 * @brief Return the multiplicative identity value for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, unit)(TYPE *cthis) {
  if (!CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  cgraph_memset(cthis->data, DATA_MAX, cthis->len);
  CGRAPH_DATA(cthis, cthis->len - 1) &= BITSET_GET_RMASK1(cthis);

  return cthis;
}

/**
 * @brief Return the reciprocal unit value for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, unit_inv)(TYPE *cthis) {
  if (!CGRAPH_HASDATA(cthis)) {
    return cthis;
  }
  cgraph_memset(cthis->data, DATA_MIN, cthis->len);
  CGRAPH_DATA(cthis, cthis->len - 1) &= BITSET_GET_RMASK1(cthis);

  return cthis;
}

/**
 * @brief numeric interfaces required by the generic data template
 * @details a bitset is a bit vector rather than a floating-point number, so
 *          the functions below only copy x into the result object to keep
 *          the same interface as the integer-like types in this library
 */
TYPE *FUNCTION(NAME, ceil)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Round down to the nearest integer for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, floor)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Raise a value to the given power for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, pow)(const TYPE *x, const TYPE *y, TYPE *z) {
  return FUNCTION(NAME, _assign)(x, z);
}

/**
 * @brief Compute the sine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, sin)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the cosine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, cos)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the tangent for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, tan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the arcsine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, asin)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the arccosine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, acos)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the arctangent for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, atan)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the hyperbolic sine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, sinh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the hyperbolic cosine for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, cosh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the hyperbolic tangent for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, tanh)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the natural logarithm for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, log)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the base-2 logarithm for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, log2)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the base-10 logarithm for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, log10)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the exponential for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, exp)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief Compute the square root for cgraph_bitset_t
 */
TYPE *FUNCTION(NAME, sqrt)(const TYPE *x, TYPE *y) {
  return FUNCTION(NAME, _assign)(x, y);
}

/**
 * @brief AND the bits of x whose positions are marked in pos
 * @details pos bit i selects bit i of x, and the AND of an empty selection is
 *          true following the identity of the AND operation
 */
DATA_TYPE FUNCTION(NAME, pos_and)(const TYPE *x, const cgraph_size_t pos) {
  DATA_TYPE res = CGRAPH_FALSE;
  cgraph_size_t mask, i;
  if (NULL == x) {
    return res;
  }
  mask = pos;
  i = 0;
  for (res = CGRAPH_TRUE; 0 < mask; mask >>= 1, i++) {
    if (0 == (mask & 0x01)) {
      continue;
    }
    res = (DATA_TYPE)CGRAPH_AND(res, FUNCTION(NAME, bit)(x, i));
  }

  return res;
}

/**
 * @brief OR the bits of x whose positions are marked in pos
 * @details pos bit i selects bit i of x, and the OR of an empty selection is
 *          false following the identity of the OR operation
 */
DATA_TYPE FUNCTION(NAME, pos_or)(const TYPE *x, const cgraph_size_t pos) {
  DATA_TYPE res = CGRAPH_FALSE;
  cgraph_size_t mask, i;
  if (NULL == x) {
    return res;
  }
  mask = pos;
  i = 0;
  for (; 0 < mask; mask >>= 1, i++) {
    if (0 == (mask & 0x01)) {
      continue;
    }
    res = (DATA_TYPE)CGRAPH_OR(res, FUNCTION(NAME, bit)(x, i));
  }

  return res;
}

/**
 * @brief XOR (parity) the bits of x whose positions are marked in pos
 * @details pos bit i selects bit i of x, and the XOR of an empty selection is
 *          false
 */
DATA_TYPE FUNCTION(NAME, pos_xor)(const TYPE *x, const cgraph_size_t pos) {
  DATA_TYPE res = CGRAPH_FALSE;
  cgraph_size_t mask, i;
  if (NULL == x) {
    return res;
  }
  mask = pos;
  i = 0;
  for (; 0 < mask; mask >>= 1, i++) {
    if (0 == (mask & 0x01)) {
      continue;
    }
    res = (DATA_TYPE)CGRAPH_XOR(res, FUNCTION(NAME, bit)(x, i));
  }

  return res;
}

/**
 * @brief XNOR the bits of x whose positions are marked in pos
 * @details this is the complement of the XOR over the selected bits (even
 *          parity); the XNOR of an empty selection is true
 */
DATA_TYPE FUNCTION(NAME, pos_xnor)(const TYPE *x, const cgraph_size_t pos) {
  DATA_TYPE res = CGRAPH_FALSE;
  cgraph_size_t mask, i;
  if (NULL == x) {
    return res;
  }
  mask = pos;
  i = 0;
  for (res = CGRAPH_TRUE; 0 < mask; mask >>= 1, i++) {
    if (0 == (mask & 0x01)) {
      continue;
    }
    res = (DATA_TYPE)CGRAPH_XOR(res, FUNCTION(NAME, bit)(x, i));
  }

  return res;
}

/**
 * @brief the total number of bits of the Hamming code of x
 * @details with n data bits and p parity bits, the code is valid when
 *          2^(p) >= n + p + 1, i.e. 2^(p) - 1 >= n + p, and the returned
 *          length is n + p; zero is returned for an invalid object
 */
cgraph_size_t FUNCTION(NAME, hamming_bits)(const TYPE *x) {
  cgraph_size_t code_bits = 0;
  cgraph_size_t data_bits;
  cgraph_size_t parity_bits;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return code_bits;
  }
  data_bits = BITSET_BITS_NUM(x);
  parity_bits = 0;
  while ((parity_bits < 62) &&
         ((((cgraph_size_t)1) << parity_bits) <
          (data_bits + parity_bits + 1))) {
    parity_bits += 1;
  }
  code_bits = data_bits + parity_bits;

  return code_bits;
}

/**
 * @brief encode x with the single-error-correcting Hamming code
 * @details parity bits are placed at the 1-based positions 1, 2, 4, ...,
 *          the data bits of x are placed at the other positions from low to
 *          high, and every parity bit is the XOR of the positions that it
 *          covers; the result is written to y when y is not NULL
 */
TYPE *FUNCTION(NAME, hamming)(const TYPE *x, TYPE *y) {
  TYPE *res = NULL;
  cgraph_size_t data_bits, code_bits, parity_bits, len, pos, data_pos, p;
  cgraph_bool_t error;
  if (CGRAPH_FALSE == CGRAPH_HASDATA(x)) {
    return res;
  }
  data_bits = BITSET_BITS_NUM(x);
  code_bits = FUNCTION(NAME, hamming_bits)(x);
  parity_bits = code_bits - data_bits;
  len = FUNCTION(NAME, _bits2bytes)(code_bits);
  error = CGRAPH_FALSE;
  res = FUNCTION(NAME, realloc)(y, DATA_ID, CGRAPH_SIZE(y), len, &error);
  if ((NULL == res) || (CGRAPH_FALSE != error)) {
    res = (CGRAPH_FALSE == error) ? res : NULL;
    return res;
  }
  cgraph_memset(res->data, DATA_ZERO, len);
  res->len = len;
  BITSET_BITNUM_UPDATE(res, code_bits - ((len - 1) << DATA_L2BITS));
  for (pos = 1, data_pos = 0;
       (pos <= code_bits) && (data_pos < data_bits); pos++) {
    if (0 == (pos & (pos - 1))) {
      continue;
    }
    FUNCTION(NAME, _putbit)(res, pos - 1,
                            FUNCTION(NAME, _getbit)(x, data_pos));
    data_pos += 1;
  }
  for (p = 0; p < parity_bits; p++) {
    cgraph_size_t parity_pos = ((cgraph_size_t)1) << p;
    DATA_TYPE parity = CGRAPH_FALSE;
    for (pos = 1; pos <= code_bits; pos++) {
      if ((pos == parity_pos) || (0 == (pos & parity_pos))) {
        continue;
      }
      parity = (DATA_TYPE)CGRAPH_XOR(
          parity, FUNCTION(NAME, _getbit)(res, pos - 1));
    }
    FUNCTION(NAME, _putbit)(res, parity_pos - 1, parity);
  }

  return res;
}
