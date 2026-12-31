#include <stdio.h>
#include <string.h>

#include "cgraph_base.h"

#include "cgraph_bitset.h"
#include "cgraph_assert.h"

/**
 * @brief Test helper allocating a bitset with the given width and value
 */
static TYPE *make_bitset(const cgraph_size_t width,
                         const cgraph_uint64_t value) {
  TYPE *x = FUNCTION(NAME, bitcalloc)(width, width);
  cgraph_size_t i;
  for (i = 0; (i < width) && (i < 64); i++) {
    if (0 != ((value >> i) & 1)) {
      FUNCTION(NAME, set)(x, i);
    }
  }
  return x;
}

/**
 * @brief Test helper extracting a 64-bit value from a bitset
 */
static cgraph_uint64_t bitset_value(const TYPE *x) {
  cgraph_uint64_t value = 0;
  cgraph_size_t i, bits = BITSET_BITS_NUM(x);
  for (i = 0; (i < bits) && (i < 64); i++) {
    if (CGRAPH_TRUE == FUNCTION(NAME, bit)(x, i)) {
      value |= (UINT64_C(1) << i);
    }
  }
  return value;
}

/**
 * @brief Test helper reversing the low bits of a value
 */
static cgraph_uint64_t reverse_bits(cgraph_uint64_t value,
                                    const cgraph_size_t width) {
  cgraph_uint64_t result = 0;
  cgraph_size_t i;
  for (i = 0; i < width; i++) {
    if (0 != ((value >> i) & 1)) {
      result |= (UINT64_C(1) << (width - 1 - i));
    }
  }
  return result;
}

/**
 * @brief Test helper computing the expected Hamming code for a data word
 */
static cgraph_uint64_t hamming_expected(const cgraph_uint64_t data,
                                        const cgraph_size_t n) {
  cgraph_size_t parity = 0, total, pos, i;
  cgraph_uint64_t code = 0;
  while ((UINT64_C(1) << parity) < (cgraph_uint64_t)(n + parity + 1)) {
    parity++;
  }
  total = n + parity;
  for (i = 0, pos = 1; pos <= total; pos++) {
    if (0 == (pos & (pos - 1))) {
      continue;
    }
    if (0 != ((data >> i) & 1)) {
      code |= (UINT64_C(1) << (pos - 1));
    }
    i++;
  }
  for (i = 0; i < parity; i++) {
    cgraph_size_t pp = (cgraph_size_t)1 << i, k;
    cgraph_uint64_t parity_bit = 0;
    for (k = 1; k <= total; k++) {
      if ((k != pp) && (0 != (k & pp))) {
        parity_bit ^= ((code >> (k - 1)) & 1);
      }
    }
    if (0 != parity_bit) {
      code |= (UINT64_C(1) << (pp - 1));
    }
  }
  return code;
}

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("bitset");
  TYPE *x, *y, *z;
  cgraph_char_t buf[128];
  (void)argc;
  (void)argv;

  x = FUNCTION(NAME, bitcalloc)(20, 0);
  CGRAPH_ASSERT((NULL != x) && (20 == BITSET_BITS_NUM(x)) && (3 == x->len) &&
                (4 == BITSET_BITNUM(x)),
                "bitcalloc metadata");
  CGRAPH_ASSERT(FUNCTION(NAME, check)(x), "check");
  CGRAPH_ASSERT(0 == bitset_value(x), "zero value");
  FUNCTION(NAME, set)(x, 0);
  FUNCTION(NAME, set)(x, 19);
  FUNCTION(NAME, set)(x, -1);
  FUNCTION(NAME, set)(x, -20);
  FUNCTION(NAME, set)(x, 20);
  FUNCTION(NAME, set)(x, -21);
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, bit)(x, 0), "bit 0");
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, bit)(x, 19), "bit 19");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, bit)(x, 20),
                "bit 20 out of range");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, bit)(x, -21),
                "bit -21 out of range");
  CGRAPH_ASSERT((UINT64_C(1) | (UINT64_C(1) << 19)) == bitset_value(x),
                "set negative positions");
  FUNCTION(NAME, clr)(x, 0);
  FUNCTION(NAME, clr)(x, 19);
  CGRAPH_ASSERT(0 == bitset_value(x) && FUNCTION(NAME, check)(x), "clr");
  FUNCTION(NAME, free)(x);

  x = make_bitset(20, 0);
  FUNCTION(NAME, sets)(x, 2, 6);
  CGRAPH_ASSERT(0x7C == bitset_value(x), "sets inclusive");
  FUNCTION(NAME, clrs)(x, 4, 5);
  CGRAPH_ASSERT(0x4C == bitset_value(x), "clrs inclusive");
  FUNCTION(NAME, sets)(x, 8, 15);
  CGRAPH_ASSERT(0xFF4C == bitset_value(x), "sets second byte");
  FUNCTION(NAME, free)(x);

  x = make_bitset(16, 0);
  FUNCTION(NAME, sets)(x, 12, 3);
  CGRAPH_ASSERT(0x1FF8 == bitset_value(x), "sets reversed endpoints");
  FUNCTION(NAME, clrs)(x, 9, 4);
  CGRAPH_ASSERT(0x1C08 == bitset_value(x), "clrs reversed endpoints");
  FUNCTION(NAME, free)(x);

  x = make_bitset(20, 0xABCDE);
  y = FUNCTION(NAME, bits)(x, 4, 11);
  CGRAPH_ASSERT((NULL != y) && (8 == BITSET_BITS_NUM(y)) &&
                (0xCD == bitset_value(y)),
                "bits extract");
  FUNCTION(NAME, free)(y);
  y = FUNCTION(NAME, bits)(x, -8, -1);
  CGRAPH_ASSERT((NULL != y) && (0xAB == bitset_value(y)), "bits negative");
  FUNCTION(NAME, free)(y);
  y = FUNCTION(NAME, bits)(x, 30, 40);
  CGRAPH_ASSERT(NULL == y, "bits outside range");
  y = FUNCTION(NAME, bits)(x, 0, 100);
  CGRAPH_ASSERT((NULL != y) && (20 == BITSET_BITS_NUM(y)) &&
                (0xABCDE == bitset_value(y)),
                "bits clamped");
  FUNCTION(NAME, free)(y);
  FUNCTION(NAME, free)(x);

  x = make_bitset(12, 0xABC);
  x = FUNCTION(NAME, shl)(x, 5);
  CGRAPH_ASSERT((17 == BITSET_BITS_NUM(x)) && (0x15780 == bitset_value(x)) &&
                FUNCTION(NAME, check)(x),
                "shl");
  x = FUNCTION(NAME, shr)(x, 5);
  CGRAPH_ASSERT((12 == BITSET_BITS_NUM(x)) && (0xABC == bitset_value(x)),
                "shr");
  x = FUNCTION(NAME, shr)(x, 100);
  CGRAPH_ASSERT((1 == BITSET_BITS_NUM(x)) && (0 == bitset_value(x)),
                "shr beyond width");
  FUNCTION(NAME, free)(x);

  x = make_bitset(20, 0xABCDE);
  z = FUNCTION(NAME, swapbit1)(x);
  CGRAPH_ASSERT((z == x) && (reverse_bits(0xABCDE, 20) == bitset_value(x)),
                "swapbit1");
  FUNCTION(NAME, free)(x);
  x = make_bitset(24, 0xABCDEF);
  FUNCTION(NAME, swapbit8)(x);
  CGRAPH_ASSERT(0xEFCDAB == bitset_value(x) && FUNCTION(NAME, check)(x),
                "swapbit8");
  FUNCTION(NAME, free)(x);
  x = make_bitset(32, 0x12345678);
  FUNCTION(NAME, swapbit16)(x);
  CGRAPH_ASSERT(0x56781234 == bitset_value(x), "swapbit16");
  FUNCTION(NAME, free)(x);
  x = make_bitset(64, (UINT64_C(0x01234567) << 32) | UINT64_C(0x89ABCDEF));
  FUNCTION(NAME, swapbit32)(x);
  CGRAPH_ASSERT(((UINT64_C(0x89ABCDEF) << 32) | UINT64_C(0x01234567)) ==
                bitset_value(x),
                "swapbit32");
  FUNCTION(NAME, free)(x);

  x = make_bitset(12, 0xABC);
  y = make_bitset(8, 0x5A);
  z = FUNCTION(NAME, and)(x, y, NULL);
  CGRAPH_ASSERT((0xABC & 0x5A) == bitset_value(z) && 12 == BITSET_BITS_NUM(z) &&
                FUNCTION(NAME, check)(z),
                "and");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, or)(x, y, NULL);
  CGRAPH_ASSERT((0xABC | 0x5A) == bitset_value(z) && 12 == BITSET_BITS_NUM(z),
                "or");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, xor)(x, y, NULL);
  CGRAPH_ASSERT((0xABC ^ 0x5A) == bitset_value(z) && 12 == BITSET_BITS_NUM(z),
                "xor");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, xnor)(x, y, NULL);
  CGRAPH_ASSERT(((~(0xABC ^ 0x5A)) & 0xFFF) == bitset_value(z) &&
                12 == BITSET_BITS_NUM(z),
                "xnor");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, not)(x, NULL);
  CGRAPH_ASSERT(((~0xABC) & 0xFFF) == bitset_value(z) &&
                12 == BITSET_BITS_NUM(z),
                "not");
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(x);
  FUNCTION(NAME, free)(y);

  x = make_bitset(8, 0xF0);
  y = make_bitset(8, 0x0F);
  z = FUNCTION(NAME, add)(x, y, NULL);
  CGRAPH_ASSERT(0xFF == bitset_value(z) && FUNCTION(NAME, check)(z), "add");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, sub)(x, y, NULL);
  CGRAPH_ASSERT(0xE1 == bitset_value(z), "sub");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, mul)(x, y, NULL);
  CGRAPH_ASSERT(0xE10 == bitset_value(z) && FUNCTION(NAME, check)(z), "mul");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, div)(x, y, NULL);
  CGRAPH_ASSERT(0x10 == bitset_value(z), "div");
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(x);
  FUNCTION(NAME, free)(y);

  x = make_bitset(8, 0xFF);
  y = make_bitset(8, 0x01);
  z = FUNCTION(NAME, add)(x, y, NULL);
  CGRAPH_ASSERT(0x100 == bitset_value(z) && 9 == BITSET_BITS_NUM(z),
                "add carry");
  FUNCTION(NAME, free)(z);
  z = FUNCTION(NAME, sub)(y, x, NULL);
  CGRAPH_ASSERT(0x02 == bitset_value(z) && FUNCTION(NAME, check)(z),
                "sub wrap");
  FUNCTION(NAME, free)(z);
  FUNCTION(NAME, free)(x);
  FUNCTION(NAME, free)(y);

  x = make_bitset(16, 0x1234);
  FUNCTION(NAME, opp)(x);
  CGRAPH_ASSERT(0xEDCC == bitset_value(x) && 16 == BITSET_BITS_NUM(x), "opp");
  FUNCTION(NAME, free)(x);
  x = make_bitset(20, 5);
  FUNCTION(NAME, fmt)(x);
  CGRAPH_ASSERT(3 == BITSET_BITS_NUM(x) && 5 == bitset_value(x), "fmt");
  FUNCTION(NAME, free)(x);

  x = make_bitset(8, 0x5B);
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, pos_and)(x, 0xB), "pos_and");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, pos_and)(x, 0xB | 0x20),
                "pos_and zero bit");
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, pos_and)(x, 0), "pos_and empty");
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, pos_or)(x, 0xA), "pos_or");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, pos_or)(x, 0xA000),
                "pos_or empty");
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, pos_xor)(x, 0xB), "pos_xor");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, pos_xor)(x, 0x3),
                "pos_xor even");
  CGRAPH_ASSERT(CGRAPH_TRUE == FUNCTION(NAME, pos_xnor)(x, 0x3), "pos_xnor");
  CGRAPH_ASSERT(CGRAPH_FALSE == FUNCTION(NAME, pos_xnor)(x, 0xB),
                "pos_xnor odd");
  FUNCTION(NAME, free)(x);

  x = make_bitset(11, 0x5A3);
  CGRAPH_ASSERT(15 == FUNCTION(NAME, hamming_bits)(x), "hamming_bits 11");
  y = FUNCTION(NAME, hamming)(x, NULL);
  CGRAPH_ASSERT((NULL != y) && (15 == BITSET_BITS_NUM(y)) &&
                (hamming_expected(0x5A3, 11) == bitset_value(y)) &&
                FUNCTION(NAME, check)(y),
                "hamming");
  FUNCTION(NAME, free)(y);
  FUNCTION(NAME, free)(x);
  x = make_bitset(4, 0xB);
  CGRAPH_ASSERT(7 == FUNCTION(NAME, hamming_bits)(x), "hamming_bits 4");
  FUNCTION(NAME, free)(x);
  x = make_bitset(1, 1);
  CGRAPH_ASSERT(3 == FUNCTION(NAME, hamming_bits)(x), "hamming_bits 1");
  FUNCTION(NAME, free)(x);
  CGRAPH_ASSERT(0 == FUNCTION(NAME, hamming_bits)(NULL), "hamming_bits NULL");
  CGRAPH_ASSERT(NULL == FUNCTION(NAME, hamming)(NULL, NULL), "hamming NULL");

  x = make_bitset(20, 0xABCDE);
  CGRAPH_ASSERT(7 == FUNCTION(NAME, snprinth)(buf, sizeof(buf), x) &&
                0 == strcmp(buf, "0xABCDE"),
                "snprinth");
  CGRAPH_ASSERT(22 == FUNCTION(NAME, snprintb)(buf, sizeof(buf), x) &&
                0 == strcmp(buf, "0b10101011110011011110"),
                "snprintb");
  {
    cgraph_char_t small[8];
    memset(small, 'Z', sizeof(small));
    CGRAPH_ASSERT(4 == FUNCTION(NAME, snprinth)(small, 5, x) &&
                  ('\0' == small[4]),
                  "snprinth truncation");
  }
  FUNCTION(NAME, free)(x);

  x = FUNCTION(NAME, bitcalloc)(24, 24);
  FUNCTION(NAME, updatepos)(x, 8);
  CGRAPH_ASSERT((3 == x->len) && (8 == BITSET_BITNUM(x)) &&
                FUNCTION(NAME, check)(x),
                "updatepos");
  FUNCTION(NAME, updatenum)(x, 5);
  CGRAPH_ASSERT((21 == BITSET_BITS_NUM(x)) && FUNCTION(NAME, check)(x),
                "updatenum");
  FUNCTION(NAME, free)(x);

  x = make_bitset(20, 0xABCDE);
  CGRAPH_ASSERT((13 == FUNCTION(NAME, cntones)(x)) &&
                (7 == FUNCTION(NAME, cntzeros)(x)) &&
                (20 == FUNCTION(NAME, abitlen)(x)),
                "bit counts");
  FUNCTION(NAME, free)(x);

  return CGRAPH_ASSERT_SUMMARY();
}
