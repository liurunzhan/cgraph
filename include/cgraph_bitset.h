/**
 * @file cgraph_bitset.h
 * @brief the apis of DATA TYPE cgraph_bitset_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_BITSET_H__
#define __CGRAPH_BITSET_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

#include "cgraph_template_off.h"
#define TYPE_BITSET
#include "cgraph_template.h"

/** data details: if needs another data memory, define Macro TYPE_WITH_DATA */
#define TYPE_WITH_DATA
#define DATA_NAME int8
#define DATA_UNAME uint8
#define DATA_TYPE TYPE_T(DATA_UNAME)
#define DATA_UTYPE TYPE_T(DATA_UNAME)
#define DATA_ID ID_T(UINT8)
#define DATA_BITS CGRAPH_UINT8_BITS
#define DATA_L2BITS CGRAPH_UINT8_L2BITS
#define DATA_BYTES(x) FUNCTION(DATA_NAME, ubitceil)((x))
#define DATA_END (0)
#define DATA_ZERO UINT8_C(0)
#define DATA_ONE UINT8_C(1)
#define DATA_ONES CGRAPH_UINT8_MAX
#define DATA_MIN CGRAPH_UINT8_MIN
#define DATA_MAX CGRAPH_UINT8_MAX
#define DATA_MASK CGRAPH_UINT8_MASK
#define DATA_EPSILON CGRAPH_UINT8_EPSILON
#define DATA_LSB CGRAPH_UINT8_LSB
#define DATA_MSB CGRAPH_UINT8_MSB

/** type details: */
#define NAME bitset
#define TYPE TYPE_T(NAME)
#define ID ID_T(BITSET)
#define BITS (8 * sizeof(TYPE))
#define OUT_FMT "%s"
#define ZERO(x) FUNCTION(NAME, zero)((x))
#define ONE(x) FUNCTION(NAME, one)((x))
#define ONES(x) FUNCTION(NAME, ones)((x))
#define MIN(x) FUNCTION(NAME, min)((x))
#define MAX(x) FUNCTION(NAME, max)((x))

/**
 * @struct cgraph_bitset_t
 * @brief the object of bit set
 */
#pragma pack(1)
typedef struct {
  CGRAPH_BASE
  struct {
    cgraph_uint32_t pos : 3;
    cgraph_uint32_t : 5;
    cgraph_uint32_t num : 4;
    cgraph_uint32_t : 4;
    cgraph_uint32_t half : 4;
    cgraph_uint32_t : 4;
    cgraph_uint32_t : 7;
    cgraph_uint32_t gthalf : 1;
  } firstbyte;
  CGRAPH_DATA_ROOT
} cgraph_bitset_t;
#pragma pack()

#define BITSET_BIT(x) ((x)->firstbyte)
#define BITSET_BITNUM(x) (BITSET_BIT(x).num)
#define BITSET_BITPOS(x) (BITSET_BIT(x).pos)
#define BITSET_HALF(x) (BITSET_BIT(x).half)
#define BITSET_GTHALF(x) (BITSET_BIT(x).gthalf)
#define BITSET_BITS_NUM(x)                                                     \
  ((((x)->len - 1) << DATA_L2BITS) + BITSET_BITNUM((x)))
#define BITSET_BITNUM_GRHALF(x) BITSET_GTHALF(x)
#define BITSET_BYTE_POSTION(postion) FUNCTION(DATA_NAME, bitfloor)((postion))
#define BITSET_BIT_POSTION(postion) FUNCTION(DATA_NAME, bitmod)((postion))
#define BITSET_POS2POS(x, bits) CGRAPH_POS((x), (bits))
#define BITSET_POS2NUM(x) ((0 == (x)) ? DATA_BITS : (x))
/** bits are numbered from the least significant bit of data[0] */
#define BITSET_GET_BIT(x, postion)                                             \
  ((((x)->data[BITSET_BYTE_POSTION(postion)]) >>                               \
    BITSET_BIT_POSTION(postion)) &                                             \
   0x1U)

/** template module */
#include "cgraph_template_data.ht"

/** binary and hexadecimal representations of a bitset */
extern cgraph_size_t FUNCTION(NAME, fprintb)(FILE *fp, const TYPE *cthis);
/**
 * @brief Print the value in hexadecimal form
 */
extern cgraph_size_t FUNCTION(NAME, fprinth)(FILE *fp, const TYPE *cthis);
/**
 * @brief Format the value in binary form into a buffer
 */
extern cgraph_size_t FUNCTION(NAME, snprintb)(cgraph_char_t *cbuf,
                                              const cgraph_size_t size,
                                              const TYPE *cthis);
/**
 * @brief Format the value in hexadecimal form into a buffer
 */
extern cgraph_size_t FUNCTION(NAME, snprinth)(cgraph_char_t *cbuf,
                                              const cgraph_size_t size,
                                              const TYPE *cthis);

/** update the number of valid bits in the last byte (0 means DATA_BITS) */
extern TYPE *FUNCTION(NAME, updatepos)(TYPE *cthis, const cgraph_size_t pos);
/** update the number of valid bits in the last byte (1..DATA_BITS) */
extern TYPE *FUNCTION(NAME, updatenum)(TYPE *cthis, const cgraph_size_t num);

/**
 * @brief allocate a bitset with len_bits valid bits and size_bits capacity
 * @details when size_bits is not positive the capacity equals len_bits;
 *          at least one bit is always allocated
 */
extern TYPE *FUNCTION(NAME, bitcalloc)(const cgraph_size_t len_bits,
                                       const cgraph_size_t size_bits);
/** read, set or clear a single bit; negative positions count from the end */
extern DATA_TYPE FUNCTION(NAME, bit)(const TYPE *cthis,
                                     const cgraph_size_t postion);
/**
 * @brief Set one bit
 */
extern TYPE *FUNCTION(NAME, set)(TYPE *cthis, const cgraph_size_t postion);
/** extract the inclusive range [min, max] into a new bitset */
extern TYPE *FUNCTION(NAME, bits)(const TYPE *cthis, const cgraph_size_t min,
                                  const cgraph_size_t max);
/** set the inclusive range [min, max] */
extern TYPE *FUNCTION(NAME, sets)(TYPE *cthis, const cgraph_size_t min,
                                  const cgraph_size_t max);
/**
 * @brief Clear one bit
 */
extern TYPE *FUNCTION(NAME, clr)(TYPE *cthis, const cgraph_size_t pos);
/** clear the inclusive range [min, max] */
extern TYPE *FUNCTION(NAME, clrs)(TYPE *cthis, const cgraph_size_t min,
                                  const cgraph_size_t max);

/**
 * @brief reverse the order of bits, bytes, 16-bit units or 32-bit units
 * @details swapbit1 supports any width, while the other three require the
 *          width to be a multiple of the unit size and otherwise do nothing
 */
extern TYPE *FUNCTION(NAME, swapbit1)(TYPE *cthis);
/**
 * @brief Reverse the order of bytes
 */
extern TYPE *FUNCTION(NAME, swapbit8)(TYPE *cthis);
/**
 * @brief Reverse the order of 16-bit units
 */
extern TYPE *FUNCTION(NAME, swapbit16)(TYPE *cthis);
/**
 * @brief Reverse the order of 32-bit units
 */
extern TYPE *FUNCTION(NAME, swapbit32)(TYPE *cthis);
/** the number of significant bits (zero is one bit) */
extern cgraph_size_t FUNCTION(NAME, abitlen)(const TYPE *cthis);

/** the numbers of one and zero bits in the valid range */
extern cgraph_size_t FUNCTION(NAME, cntones)(const TYPE *cthis);
/**
 * @brief Count clear bits
 */
extern cgraph_size_t FUNCTION(NAME, cntzeros)(const TYPE *cthis);

/** bitwise operations, the result width is the wider input of x and y */
extern TYPE *FUNCTION(NAME, and)(const TYPE *x, const TYPE *y, TYPE *z);
/**
 * @brief Compute the bitwise OR
 */
extern TYPE *FUNCTION(NAME, or)(const TYPE *x, const TYPE *y, TYPE *z);
/**
 * @brief Compute the bitwise XOR
 */
extern TYPE *FUNCTION(NAME, xor)(const TYPE *x, const TYPE *y, TYPE *z);
/**
 * @brief Compute the bitwise XNOR
 */
extern TYPE *FUNCTION(NAME, xnor)(const TYPE *x, const TYPE *y, TYPE *z);
/**
 * @brief Compute the bitwise NOT
 */
extern TYPE *FUNCTION(NAME, not )(const TYPE *x, TYPE *y);

/**
 * @brief reduce the bits of x whose positions are marked in pos
 * @details pos bit i selects bit i of x; the empty and/or/xor/xnor results
 *          are true/false/false/true respectively
 */
extern DATA_TYPE FUNCTION(NAME, pos_and)(const TYPE *x,
                                         const cgraph_size_t pos);
/**
 * @brief OR the bits of x whose positions are marked in pos
 */
extern DATA_TYPE FUNCTION(NAME, pos_or)(const TYPE *x, const cgraph_size_t pos);
/**
 * @brief XOR (parity) the bits of x whose positions are marked in pos
 */
extern DATA_TYPE FUNCTION(NAME, pos_xor)(const TYPE *x,
                                         const cgraph_size_t pos);
/**
 * @brief XNOR the bits of x whose positions are marked in pos
 */
extern DATA_TYPE FUNCTION(NAME, pos_xnor)(const TYPE *x,
                                          const cgraph_size_t pos);

/** the total number of bits of the Hamming code of x */
extern cgraph_size_t FUNCTION(NAME, hamming_bits)(const TYPE *x);
/** encode x with the single-error-correcting Hamming code into y */
extern TYPE *FUNCTION(NAME, hamming)(const TYPE *x, TYPE *y);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_MACRO_CFLAG__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_BITSET_H__ */
