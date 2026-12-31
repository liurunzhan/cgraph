#include "cgraph_hash.h"
#include "cgraph_memory.h"

/**
 * @brief Compute the JS hash of a byte buffer
 */
cgraph_size_t cgraph_hash_js(const cgraph_uint8_t *data,
                             const cgraph_size_t len) {
  cgraph_size_t hash = 1315423911L;
  CGRAPH_LOOP(i, 0, len)
  hash ^= ((hash << 5) + (hash >> 2) + data[i]);
  CGRAPH_LOOP_END

  return hash;
}

/**
 * @brief Compute the SDBM hash of a byte buffer
 */
cgraph_size_t cgraph_hash_sdbm(const cgraph_uint8_t *data,
                               const cgraph_size_t len) {
  cgraph_size_t hash = 0;
  CGRAPH_LOOP(i, 0, len)
  hash = ((hash << 6) - hash + (hash << 16) + data[i]);
  CGRAPH_LOOP_END

  return hash;
}

/**
 * @brief Compute the RS hash of a byte buffer
 */
cgraph_size_t cgraph_hash_rs(const cgraph_uint8_t *data,
                             const cgraph_size_t len) {
  cgraph_size_t hash = 0, a = 63689;
  CGRAPH_LOOP(i, 0, len)
  hash = hash * a + data[i];
  a *= 378551;
  CGRAPH_LOOP_END

  return hash;
}

/**
 * @brief Compute the ELF hash of a byte buffer
 */
cgraph_size_t cgraph_hash_elf(const cgraph_uint8_t *data,
                              const cgraph_size_t len) {
  cgraph_size_t hash = 0, hbyte = 0;
  CGRAPH_LOOP(i, 0, len)
  hash = (hash << (CGRAPH_SIZE_BITS / 8)) + data[i];
  if (0 != (hbyte = hash & (USIZE_C(0xF) << (7 * CGRAPH_SIZE_BITS / 8)))) {
    hash ^= (hbyte >> (3 * CGRAPH_SIZE_BITS / 4));
    hash &= ~hbyte;
  }
  CGRAPH_LOOP_END

  return hash;
}

/**
 * @brief Compute the BKDR hash of a byte buffer
 */
cgraph_size_t cgraph_hash_bkdr(const cgraph_uint8_t *data,
                               const cgraph_size_t len) {
  cgraph_size_t hash = 0;
  CGRAPH_LOOP(i, 0, len)
  hash = hash * 131 + data[i];
  CGRAPH_LOOP_END

  return CGRAPH_ABS(hash);
}

#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))
#define HASH_TIMES(item) ARRAY_SIZE(item.data)
#define HASH_INIT(item) cgraph_memset(&(item.data), 0, sizeof(item.data))
#define HASH_FPRINT(fp, item, sep)                                             \
  do {                                                                         \
    CGRAPH_LOOP(i, 0, HASH_TIMES(item) - 1)                                    \
    cgraph_file_fprintf((fp), "%0x%c", item.data[i], sep);                     \
    CGRAPH_LOOP_END                                                            \
    cgraph_file_fprintfln((fp), "%0x", item.data[HASH_TIMES(item) - 1]);       \
  } while (0)

/** AES algorithm */
static const cgraph_uint8_t aes_s[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b,
    0xfe, 0xd7, 0xab, 0x76, 0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0,
    0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0, 0xb7, 0xfd, 0x93, 0x26,
    0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2,
    0xeb, 0x27, 0xb2, 0x75, 0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0,
    0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84, 0x53, 0xd1, 0x00, 0xed,
    0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f,
    0x50, 0x3c, 0x9f, 0xa8, 0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5,
    0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2, 0xcd, 0x0c, 0x13, 0xec,
    0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14,
    0xde, 0x5e, 0x0b, 0xdb, 0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c,
    0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79, 0xe7, 0xc8, 0x37, 0x6d,
    0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f,
    0x4b, 0xbd, 0x8b, 0x8a, 0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e,
    0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e, 0xe1, 0xf8, 0x98, 0x11,
    0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f,
    0xb0, 0x54, 0xbb, 0x16};

static const cgraph_uint8_t aes_sT[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e,
    0x81, 0xf3, 0xd7, 0xfb, 0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87,
    0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb, 0x54, 0x7b, 0x94, 0x32,
    0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49,
    0x6d, 0x8b, 0xd1, 0x25, 0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16,
    0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92, 0x6c, 0x70, 0x48, 0x50,
    0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05,
    0xb8, 0xb3, 0x45, 0x06, 0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02,
    0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b, 0x3a, 0x91, 0x11, 0x41,
    0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8,
    0x1c, 0x75, 0xdf, 0x6e, 0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89,
    0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b, 0xfc, 0x56, 0x3e, 0x4b,
    0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59,
    0x27, 0x80, 0xec, 0x5f, 0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d,
    0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef, 0xa0, 0xe0, 0x3b, 0x4d,
    0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63,
    0x55, 0x21, 0x0c, 0x7d};

static __attribute__((unused)) const cgraph_uint8_t aes_type[3][3] = {
    {4, 4, 10}, {6, 4, 12}, {8, 4, 14}};

/** DES algorithm */
static const cgraph_uint8_t des_ip[64] = {
    58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9,  1, 59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7};

static const cgraph_uint8_t des_pc1[56] = {
    57, 49, 41, 33, 25, 17, 9,  1,  58, 50, 42, 34, 26, 18, 10, 2,  59, 51, 43,
    35, 27, 19, 11, 3,  60, 52, 44, 36, 63, 55, 47, 39, 31, 23, 15, 7,  62, 54,
    46, 38, 30, 22, 14, 6,  61, 53, 45, 37, 29, 21, 13, 5,  28, 20, 12, 4};

static const cgraph_uint8_t des_pc2[48] = {
    14, 17, 11, 24, 1,  5,  3,  28, 15, 6,  21, 10, 23, 19, 12, 4,
    26, 8,  16, 7,  27, 20, 13, 2,  41, 52, 31, 37, 47, 55, 30, 40,
    51, 45, 33, 48, 44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32};

static const cgraph_uint8_t des_number[16] = {1, 1, 2, 2, 2, 2, 2, 2,
                                              1, 2, 2, 2, 2, 2, 2, 1};

static const cgraph_uint8_t des_e[48] = {
    32, 1,  2,  3,  4,  5,  4,  5,  6,  7,  8,  9,  8,  9,  10, 11,
    12, 13, 12, 13, 14, 15, 16, 17, 16, 17, 18, 19, 20, 21, 20, 21,
    22, 23, 24, 25, 24, 25, 26, 27, 28, 29, 28, 29, 30, 31, 32, 1};

static const cgraph_uint8_t des_s[8][64] = {
    {14, 4,  13, 1, 2,  15, 11, 8,  3,  10, 6,  12, 5,  9,  0, 7,
     0,  15, 7,  4, 14, 2,  13, 1,  10, 6,  12, 11, 9,  5,  3, 8,
     4,  1,  14, 8, 13, 6,  2,  11, 15, 12, 9,  7,  3,  10, 5, 0,
     15, 12, 8,  2, 4,  9,  1,  7,  5,  11, 3,  14, 10, 0,  6, 13},
    {15, 1,  8,  14, 6,  11, 3,  4,  9,  7, 2,  13, 12, 0, 5,  10,
     3,  13, 4,  7,  15, 2,  8,  14, 12, 0, 1,  10, 6,  9, 11, 5,
     0,  14, 7,  11, 10, 4,  13, 1,  5,  8, 12, 6,  9,  3, 2,  15,
     13, 8,  10, 1,  3,  15, 4,  2,  11, 6, 7,  12, 0,  5, 14, 9},
    {10, 0,  9,  14, 6, 3,  15, 5,  1,  13, 12, 7,  11, 4,  2,  8,
     13, 7,  0,  9,  3, 4,  6,  10, 2,  8,  5,  14, 12, 11, 15, 1,
     13, 6,  4,  9,  8, 15, 3,  0,  11, 1,  2,  12, 5,  10, 14, 7,
     1,  10, 13, 0,  6, 9,  8,  7,  4,  15, 14, 3,  11, 5,  2,  12},
    {7,  13, 14, 3, 0,  6,  9,  10, 1,  2, 8, 5,  11, 12, 4,  15,
     13, 8,  11, 5, 6,  15, 0,  3,  4,  7, 2, 12, 1,  10, 14, 9,
     10, 6,  9,  0, 12, 11, 7,  13, 15, 1, 3, 14, 5,  2,  8,  4,
     3,  15, 0,  6, 10, 1,  13, 8,  9,  4, 5, 11, 12, 7,  2,  14},
    {2,  12, 4,  1,  7,  10, 11, 6,  8,  5,  3,  15, 13, 0, 14, 9,
     14, 11, 2,  12, 4,  7,  13, 1,  5,  0,  15, 10, 3,  9, 8,  6,
     4,  2,  1,  11, 10, 13, 7,  8,  15, 9,  12, 5,  6,  3, 0,  14,
     11, 8,  12, 7,  1,  14, 2,  13, 6,  15, 0,  9,  10, 4, 5,  3},
    {12, 1,  10, 15, 9, 2,  6,  8,  0,  13, 3,  4,  14, 7,  5,  11,
     10, 15, 4,  2,  7, 12, 9,  5,  6,  1,  13, 14, 0,  11, 3,  8,
     9,  14, 15, 5,  2, 8,  12, 3,  7,  0,  4,  10, 1,  13, 11, 6,
     4,  3,  2,  12, 9, 5,  15, 10, 11, 14, 1,  7,  6,  0,  8,  13},
    {4,  11, 2,  14, 15, 0, 8,  13, 3,  12, 9, 7,  5,  10, 6, 1,
     13, 0,  11, 7,  4,  9, 1,  10, 14, 3,  5, 12, 2,  15, 8, 6,
     1,  4,  11, 13, 12, 3, 7,  14, 10, 15, 6, 8,  0,  5,  9, 2,
     6,  11, 13, 8,  1,  4, 10, 7,  9,  5,  0, 15, 14, 2,  3, 12},
    {13, 2,  8,  4, 6,  15, 11, 1,  10, 9,  3,  14, 5,  0,  12, 7,
     1,  15, 13, 8, 10, 3,  7,  4,  12, 5,  6,  11, 0,  14, 9,  2,
     7,  11, 4,  1, 9,  12, 14, 2,  0,  6,  10, 13, 15, 3,  5,  8,
     2,  1,  14, 7, 4,  10, 8,  13, 15, 12, 9,  0,  3,  5,  6,  11}};

static const cgraph_uint8_t des_p[32] = {
    16, 7, 20, 21, 29, 12, 28, 17, 1,  15, 23, 26, 5,  18, 31, 10,
    2,  8, 24, 14, 32, 27, 3,  9,  19, 13, 30, 6,  22, 11, 4,  25};

static const cgraph_uint8_t des_ipt[64] = {
    40, 8,  48, 16, 56, 24, 64, 32, 39, 7,  47, 15, 55, 23, 63, 31, 38,
    6,  46, 14, 54, 22, 62, 30, 37, 5,  45, 13, 53, 21, 61, 29, 36, 4,
    44, 12, 52, 20, 60, 28, 35, 3,  43, 11, 51, 19, 59, 27, 34, 2,  42,
    10, 50, 18, 58, 26, 33, 1,  41, 9,  49, 17, 57, 25

};

/** fixed default key used by the key-less cipher API (the standard SM4
 *  test-vector key 0123456789abcdeffedcba9876543210) */
static const cgraph_uint8_t __sm4_key__[16] = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
    0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10};

/** fixed default key used by the key-less cipher API (the standard AES-128
 *  test-vector key 000102030405060708090a0b0c0d0e0f) */
static const cgraph_uint8_t __aes_key__[16] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

/** fixed default key used by the key-less cipher API (the standard DES
 *  test-vector key 133457799bbcdff1) */
static const cgraph_uint8_t __des_key__[8] = {
    0x13, 0x34, 0x57, 0x79, 0x9b, 0xbc, 0xdf, 0xf1};

/** load 4 bytes little-endian (the digest convention of MD5/SM3) */
static cgraph_uint32_t __hash_ld32(const cgraph_uint8_t *p) {
  return ((cgraph_uint32_t)p[0]) | ((cgraph_uint32_t)p[1] << 8) |
         ((cgraph_uint32_t)p[2] << 16) | ((cgraph_uint32_t)p[3] << 24);
}

/** load 4 bytes big-endian (the block-cipher convention) */
static cgraph_uint32_t __hash_bd32(const cgraph_uint8_t *p) {
  return ((cgraph_uint32_t)p[0] << 24) | ((cgraph_uint32_t)p[1] << 16) |
         ((cgraph_uint32_t)p[2] << 8) | ((cgraph_uint32_t)p[3]);
}

/** store 4 bytes big-endian */
static void __hash_bs32(cgraph_uint8_t *p, const cgraph_uint32_t v) {
  p[0] = (cgraph_uint8_t)(v >> 24);
  p[1] = (cgraph_uint8_t)(v >> 16);
  p[2] = (cgraph_uint8_t)(v >> 8);
  p[3] = (cgraph_uint8_t)v;
}

/** XOR one 128-bit cipher block into the running digest */
static void __hash_xor128(cgraph_hash128_t *acc, const cgraph_uint8_t *block) {
  acc->data[0] ^= __hash_ld32(block);
  acc->data[1] ^= __hash_ld32(block + 4);
  acc->data[2] ^= __hash_ld32(block + 8);
  acc->data[3] ^= __hash_ld32(block + 12);
}

/* the SM4 tables are defined at the end of this file */
static const cgraph_uint8_t sm4_s[256];
static const cgraph_uint32_t sm4_fk[4];
static const cgraph_uint32_t sm4_ck[32];

/* ============================== SM4 ============================== */

#define SM4_ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

/**
 * @brief Internal helper for SM4 tau
 */
static cgraph_uint32_t __sm4_tau(cgraph_uint32_t a) {
  return ((cgraph_uint32_t)sm4_s[(a >> 24) & 0xFF] << 24) |
         ((cgraph_uint32_t)sm4_s[(a >> 16) & 0xFF] << 16) |
         ((cgraph_uint32_t)sm4_s[(a >> 8) & 0xFF] << 8) |
         ((cgraph_uint32_t)sm4_s[a & 0xFF]);
}

/**
 * @brief Internal helper for SM4 lin
 */
static cgraph_uint32_t __sm4_lin(cgraph_uint32_t b) {
  return b ^ SM4_ROTL(b, 2) ^ SM4_ROTL(b, 10) ^ SM4_ROTL(b, 18) ^
         SM4_ROTL(b, 24);
}

/**
 * @brief Internal helper for SM4 keyexpand
 */
static void __sm4_keyexpand(const cgraph_uint8_t key[16],
                            cgraph_uint32_t rk[32]) {
  cgraph_uint32_t k[4];
  cgraph_size_t i;
  for (i = 0; i < 4; i++) {
    k[i] = __hash_bd32(key + 4 * i) ^ sm4_fk[i];
  }
  for (i = 0; i < 32; i++) {
    cgraph_uint32_t x = k[1] ^ k[2] ^ k[3] ^ sm4_ck[i];
    x = __sm4_tau(x);
    x = k[0] ^ x ^ SM4_ROTL(x, 13) ^ SM4_ROTL(x, 23);
    k[0] = k[1];
    k[1] = k[2];
    k[2] = k[3];
    k[3] = x;
    rk[i] = x;
  }
}

/**
 * @brief Internal helper for SM4 crypt
 */
static void __sm4_crypt(const cgraph_uint8_t in[16], cgraph_uint8_t out[16],
                        const cgraph_uint32_t rk[32]) {
  cgraph_uint32_t x[36];
  cgraph_size_t i;
  for (i = 0; i < 4; i++) {
    x[i] = __hash_bd32(in + 4 * i);
  }
  for (i = 0; i < 32; i++) {
    x[i + 4] = x[i] ^ __sm4_lin(__sm4_tau(x[i + 1] ^ x[i + 2] ^ x[i + 3] ^
                                            rk[i]));
  }
  __hash_bs32(out, x[35]);
  __hash_bs32(out + 4, x[34]);
  __hash_bs32(out + 8, x[33]);
  __hash_bs32(out + 12, x[32]);
}

/**
 * @brief Encrypt the byte buffer with SM4 and fold each block into the result
 */
cgraph_hash128_t cgraph_encrypt_sm4(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_uint32_t rk[32];
  cgraph_size_t off;
  HASH_INIT(res);
  __sm4_keyexpand(__sm4_key__, rk);
  for (off = 0; off < len; off += 16) {
    cgraph_uint8_t block[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 16));
    __sm4_crypt(block, block, rk);
    __hash_xor128(&res, block);
  }

  return res;
}

/**
 * @brief Decrypt the byte buffer with SM4 and fold each block into the result
 */
cgraph_hash128_t cgraph_decrypt_sm4(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_uint32_t rk[32], drk[32];
  cgraph_size_t off, i;
  HASH_INIT(res);
  __sm4_keyexpand(__sm4_key__, rk);
  for (i = 0; i < 32; i++) {
    drk[i] = rk[31 - i];
  }
  for (off = 0; off < len; off += 16) {
    cgraph_uint8_t block[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 16));
    __sm4_crypt(block, block, drk);
    __hash_xor128(&res, block);
  }

  return res;
}

/* ============================== DES ============================== */

#define __DES_GETBIT(v, pos) (((v) >> (pos)) & 1U)

/**
 * @brief Internal helper for DES f
 */
static void __des_f(cgraph_uint8_t r[4], const cgraph_uint8_t sk[6]) {
  cgraph_uint32_t rv = __hash_bd32(r);
  cgraph_uint8_t e48[6] = {0};
  cgraph_uint32_t out = 0, pv = 0;
  cgraph_size_t i;
  /** expansion E: 32 -> 48 bits */
  for (i = 0; i < 48; i++) {
    const cgraph_size_t src = (cgraph_size_t)des_e[i] - 1;
    if (__DES_GETBIT(rv, 31 - src)) {
      e48[i >> 3] |= (cgraph_uint8_t)(1U << (7 - (i & 7)));
    }
  }
  for (i = 0; i < 6; i++) {
    e48[i] ^= sk[i];
  }
  /** S-boxes: 8 x 6-bit -> 4-bit */
  for (i = 0; i < 8; i++) {
    const cgraph_size_t off = i * 6;
    const cgraph_size_t row =
        (((e48[off >> 3] >> (7 - (off & 7))) & 1U) << 1) |
        ((e48[(off + 5) >> 3] >> (7 - ((off + 5) & 7))) & 1U);
    const cgraph_size_t col =
        (((e48[(off + 1) >> 3] >> (7 - ((off + 1) & 7))) & 1U) << 3) |
        (((e48[(off + 2) >> 3] >> (7 - ((off + 2) & 7))) & 1U) << 2) |
        (((e48[(off + 3) >> 3] >> (7 - ((off + 3) & 7))) & 1U) << 1) |
        ((e48[(off + 4) >> 3] >> (7 - ((off + 4) & 7))) & 1U);
    out |= (cgraph_uint32_t)des_s[i][row * 16 + col] << (28 - 4 * i);
  }
  /** permutation P */
  for (i = 0; i < 32; i++) {
    const cgraph_size_t src = (cgraph_size_t)des_p[i] - 1;
    if (__DES_GETBIT(out, 31 - src)) {
      pv |= (1U << (31 - i));
    }
  }
  __hash_bs32(r, pv);
}

/**
 * @brief Internal helper for DES crypt
 */
static void __des_crypt(const cgraph_uint8_t in[8], cgraph_uint8_t out[8],
                        const cgraph_uint8_t key[8],
                        const cgraph_bool_t enc) {
  cgraph_uint8_t cd[7] = {0}, subkeys[16][6];
  cgraph_size_t i, round;
  /** PC1: 64-bit key -> 56 bits, msb-aligned in cd[0..6] */
  for (i = 0; i < 56; i++) {
    const cgraph_size_t src = (cgraph_size_t)des_pc1[i] - 1;
    if (__DES_GETBIT(key[src >> 3], 7 - (src & 7))) {
      cd[i >> 3] |= (cgraph_uint8_t)(1U << (7 - (i & 7)));
    }
  }
  for (round = 0; round < 16; round++) {
    const cgraph_size_t sh = des_number[round];
    cgraph_uint8_t ncd[7] = {0};
    for (i = 0; i < 28; i++) {
      if (__DES_GETBIT(cd[i >> 3], 7 - (i & 7))) {
        /** rotate toward the MSB: bit i moves to bit (i - sh) mod 28 */
        const cgraph_size_t ni = (i + 28 - sh) % 28;
        ncd[ni >> 3] |= (cgraph_uint8_t)(1U << (7 - (ni & 7)));
      }
    }
    for (i = 28; i < 56; i++) {
      if (__DES_GETBIT(cd[i >> 3], 7 - (i & 7))) {
        const cgraph_size_t ni = 28 + ((i - 28 + 28 - sh) % 28);
        ncd[ni >> 3] |= (cgraph_uint8_t)(1U << (7 - (ni & 7)));
      }
    }
    cgraph_memcpy(cd, ncd, 7);
    /** PC2: 56 -> 48 */
    cgraph_memset(subkeys[round], 0, 6);
    for (i = 0; i < 48; i++) {
      const cgraph_size_t src = (cgraph_size_t)des_pc2[i] - 1;
      if (__DES_GETBIT(cd[src >> 3], 7 - (src & 7))) {
        subkeys[round][i >> 3] |= (cgraph_uint8_t)(1U << (7 - (i & 7)));
      }
    }
  }
  {
    cgraph_uint8_t ip[8] = {0};
    cgraph_uint8_t l[4], r[4], t[4];
    /** IP */
    for (i = 0; i < 64; i++) {
      const cgraph_size_t src = (cgraph_size_t)des_ip[i] - 1;
      if (__DES_GETBIT(in[src >> 3], 7 - (src & 7))) {
        ip[i >> 3] |= (cgraph_uint8_t)(1U << (7 - (i & 7)));
      }
    }
    cgraph_memcpy(l, ip, 4);
    cgraph_memcpy(r, ip + 4, 4);
    for (round = 0; round < 16; round++) {
      const cgraph_uint8_t *sk = subkeys[enc ? round : 15 - round];
      cgraph_memcpy(t, r, 4);
      __des_f(r, sk);
      for (i = 0; i < 4; i++) {
        r[i] ^= l[i];
      }
      cgraph_memcpy(l, t, 4);
    }
    /** swap halves, then FP (inverse of IP) */
    {
      cgraph_uint8_t pre[8];
      cgraph_memcpy(pre, r, 4);
      cgraph_memcpy(pre + 4, l, 4);
      cgraph_memset(out, 0, 8);
      for (i = 0; i < 64; i++) {
        const cgraph_size_t src = (cgraph_size_t)des_ipt[i] - 1;
        if (__DES_GETBIT(pre[src >> 3], 7 - (src & 7))) {
          out[i >> 3] |= (cgraph_uint8_t)(1U << (7 - (i & 7)));
        }
      }
    }
  }
}

/**
 * @brief Encrypt the byte buffer with DES and fold each block into the result
 */
cgraph_hash128_t cgraph_encrypt_des(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_size_t off;
  HASH_INIT(res);
  for (off = 0; off < len; off += 8) {
    cgraph_uint8_t block[8] = {0}, wide[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 8));
    __des_crypt(block, block, __des_key__, CGRAPH_TRUE);
    cgraph_memcpy(wide, block, 8);
    __hash_xor128(&res, wide);
  }

  return res;
}

/**
 * @brief Decrypt the byte buffer with DES and fold each block into the result
 */
cgraph_hash128_t cgraph_decrypt_des(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_size_t off;
  HASH_INIT(res);
  for (off = 0; off < len; off += 8) {
    cgraph_uint8_t block[8] = {0}, wide[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 8));
    __des_crypt(block, block, __des_key__, CGRAPH_FALSE);
    cgraph_memcpy(wide, block, 8);
    __hash_xor128(&res, wide);
  }

  return res;
}

/* ============================== AES ============================== */

static void __aes_keyexpand128(const cgraph_uint8_t key[16],
                               cgraph_uint8_t rk[176]) {
  static const cgraph_uint8_t rcon[10] = {0x01, 0x02, 0x04, 0x08, 0x10,
                                          0x20, 0x40, 0x80, 0x1b, 0x36};
  cgraph_size_t i;
  cgraph_memcpy(rk, key, 16);
  for (i = 1; i <= 10; i++) {
    cgraph_uint8_t t[4];
    cgraph_uint8_t *prev = rk + 16 * (i - 1);
    cgraph_uint8_t *cur = rk + 16 * i;
    t[0] = aes_s[prev[13]] ^ rcon[i - 1];
    t[1] = aes_s[prev[14]];
    t[2] = aes_s[prev[15]];
    t[3] = aes_s[prev[12]];
    cur[0] = prev[0] ^ t[0];
    cur[1] = prev[1] ^ t[1];
    cur[2] = prev[2] ^ t[2];
    cur[3] = prev[3] ^ t[3];
    cur[4] = prev[4] ^ cur[0];
    cur[5] = prev[5] ^ cur[1];
    cur[6] = prev[6] ^ cur[2];
    cur[7] = prev[7] ^ cur[3];
    cur[8] = prev[8] ^ cur[4];
    cur[9] = prev[9] ^ cur[5];
    cur[10] = prev[10] ^ cur[6];
    cur[11] = prev[11] ^ cur[7];
    cur[12] = prev[12] ^ cur[8];
    cur[13] = prev[13] ^ cur[9];
    cur[14] = prev[14] ^ cur[10];
    cur[15] = prev[15] ^ cur[11];
  }
}

#define __AES_XT(v)                                                            \
  ((cgraph_uint8_t)(((v) << 1) ^ ((((v) >> 7) & 1U) * 0x1b)))

/**
 * @brief Internal helper for AES subbytes
 */
static void __aes_subbytes(cgraph_uint8_t s[16],
                           const cgraph_uint8_t box[256]) {
  cgraph_size_t i;
  for (i = 0; i < 16; i++) {
    s[i] = box[s[i]];
  }
}

/**
 * @brief Internal helper for AES shiftrows
 */
static void __aes_shiftrows(cgraph_uint8_t s[16]) {
  /** rows 1..3 rotate left by 1..3 (state is column-major) */
  const cgraph_uint8_t t = s[1];
  s[1] = s[5];
  s[5] = s[9];
  s[9] = s[13];
  s[13] = t;
  {
    const cgraph_uint8_t u = s[2];
    const cgraph_uint8_t w = s[6];
    s[2] = s[10];
    s[10] = u;
    s[6] = s[14];
    s[14] = w;
  }
  {
    const cgraph_uint8_t v = s[15];
    s[15] = s[11];
    s[11] = s[7];
    s[7] = s[3];
    s[3] = v;
  }
}

/**
 * @brief Internal helper for AES ishiftrows
 */
static void __aes_ishiftrows(cgraph_uint8_t s[16]) {
  const cgraph_uint8_t t = s[13];
  s[13] = s[9];
  s[9] = s[5];
  s[5] = s[1];
  s[1] = t;
  {
    const cgraph_uint8_t u = s[2];
    const cgraph_uint8_t w = s[6];
    s[2] = s[10];
    s[10] = u;
    s[6] = s[14];
    s[14] = w;
  }
  {
    const cgraph_uint8_t v = s[3];
    s[3] = s[7];
    s[7] = s[11];
    s[11] = s[15];
    s[15] = v;
  }
}

/**
 * @brief Internal helper for AES mixcolumns
 */
static void __aes_mixcolumns(cgraph_uint8_t s[16]) {
  cgraph_size_t i;
  for (i = 0; i < 4; i++) {
    cgraph_uint8_t *c = s + 4 * i;
    const cgraph_uint8_t t = (cgraph_uint8_t)(c[0] ^ c[1] ^ c[2] ^ c[3]);
    const cgraph_uint8_t u = c[0];
    c[0] ^= (cgraph_uint8_t)(t ^ __AES_XT(c[0] ^ c[1]));
    c[1] ^= (cgraph_uint8_t)(t ^ __AES_XT(c[1] ^ c[2]));
    c[2] ^= (cgraph_uint8_t)(t ^ __AES_XT(c[2] ^ c[3]));
    c[3] ^= (cgraph_uint8_t)(t ^ __AES_XT(c[3] ^ u));
  }
}

/**
 * @brief Internal helper for AES gfmul
 */
static cgraph_uint8_t __aes_gfmul(cgraph_uint8_t a, cgraph_uint8_t b) {
  cgraph_uint8_t p = 0;
  cgraph_size_t i;
  for (i = 0; i < 8; i++) {
    const cgraph_uint8_t hi = (cgraph_uint8_t)(a & 0x80);
    if (b & 1U) {
      p ^= a;
    }
    a = (cgraph_uint8_t)(a << 1);
    if (hi) {
      a ^= 0x1b;
    }
    b = (cgraph_uint8_t)(b >> 1);
  }

  return p;
}

/** InvMixColumns: multiply each column by {0e,0b,0d,09} */
static void __aes_imixcolumns(cgraph_uint8_t s[16]) {
  cgraph_size_t i;
  for (i = 0; i < 4; i++) {
    cgraph_uint8_t *c = s + 4 * i;
    const cgraph_uint8_t a0 = c[0], a1 = c[1], a2 = c[2], a3 = c[3];
    c[0] = (cgraph_uint8_t)(__aes_gfmul(a0, 0x0e) ^ __aes_gfmul(a1, 0x0b) ^
                            __aes_gfmul(a2, 0x0d) ^ __aes_gfmul(a3, 0x09));
    c[1] = (cgraph_uint8_t)(__aes_gfmul(a0, 0x09) ^ __aes_gfmul(a1, 0x0e) ^
                            __aes_gfmul(a2, 0x0b) ^ __aes_gfmul(a3, 0x0d));
    c[2] = (cgraph_uint8_t)(__aes_gfmul(a0, 0x0d) ^ __aes_gfmul(a1, 0x09) ^
                            __aes_gfmul(a2, 0x0e) ^ __aes_gfmul(a3, 0x0b));
    c[3] = (cgraph_uint8_t)(__aes_gfmul(a0, 0x0b) ^ __aes_gfmul(a1, 0x0d) ^
                            __aes_gfmul(a2, 0x09) ^ __aes_gfmul(a3, 0x0e));
  }
}

/**
 * @brief Internal helper for AES encrypt
 */
static void __aes_encrypt(const cgraph_uint8_t in[16], cgraph_uint8_t out[16],
                          const cgraph_uint8_t rk[176]) {
  cgraph_uint8_t s[16];
  cgraph_size_t round, i;
  cgraph_memcpy(s, in, 16);
  /** 9 x (AddRoundKey, SubBytes, ShiftRows, MixColumns) */
  for (round = 0; round < 9; round++) {
    for (i = 0; i < 16; i++) {
      s[i] ^= rk[16 * round + i];
    }
    __aes_subbytes(s, aes_s);
    __aes_shiftrows(s);
    __aes_mixcolumns(s);
  }
  /** final: AddRoundKey(K9), SubBytes, ShiftRows, AddRoundKey(K10) */
  for (i = 0; i < 16; i++) {
    s[i] ^= rk[144 + i];
  }
  __aes_subbytes(s, aes_s);
  __aes_shiftrows(s);
  for (i = 0; i < 16; i++) {
    s[i] ^= rk[160 + i];
  }
  cgraph_memcpy(out, s, 16);
}

/**
 * @brief Internal helper for AES decrypt
 */
static void __aes_decrypt(const cgraph_uint8_t in[16], cgraph_uint8_t out[16],
                          const cgraph_uint8_t rk[176]) {
  cgraph_uint8_t s[16];
  cgraph_size_t round, i;
  cgraph_memcpy(s, in, 16);
  /** AddRoundKey(K10) -> 9 x (InvShiftRows, InvSubBytes, AddRoundKey,
   *  InvMixColumns) -> InvShiftRows, InvSubBytes, AddRoundKey(K0) */
  for (i = 0; i < 16; i++) {
    s[i] ^= rk[160 + i];
  }
  for (round = 9; round >= 1; round--) {
    __aes_ishiftrows(s);
    __aes_subbytes(s, aes_sT);
    for (i = 0; i < 16; i++) {
      s[i] ^= rk[16 * round + i];
    }
    __aes_imixcolumns(s);
  }
  __aes_ishiftrows(s);
  __aes_subbytes(s, aes_sT);
  for (i = 0; i < 16; i++) {
    s[i] ^= rk[i];
  }
  cgraph_memcpy(out, s, 16);
}

/**
 * @brief Encrypt the byte buffer with AES and fold each block into the result
 */
cgraph_hash128_t cgraph_encrypt_aes(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_uint8_t rk[176];
  cgraph_size_t off;
  HASH_INIT(res);
  __aes_keyexpand128(__aes_key__, rk);
  for (off = 0; off < len; off += 16) {
    cgraph_uint8_t block[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 16));
    __aes_encrypt(block, block, rk);
    __hash_xor128(&res, block);
  }

  return res;
}

/**
 * @brief Decrypt the byte buffer with AES and fold each block into the result
 */
cgraph_hash128_t cgraph_decrypt_aes(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_uint8_t rk[176];
  cgraph_size_t off;
  HASH_INIT(res);
  __aes_keyexpand128(__aes_key__, rk);
  for (off = 0; off < len; off += 16) {
    cgraph_uint8_t block[16] = {0};
    cgraph_memcpy(block, data + off, CGRAPH_MIN(len - off, 16));
    __aes_decrypt(block, block, rk);
    __hash_xor128(&res, block);
  }

  return res;
}

/* ============================== MD5 ============================== */

static const cgraph_uint32_t __md5_s[64] = {
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};

static const cgraph_uint32_t __md5_k[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a,
    0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340,
    0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8,
    0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70, 0x289b7ec6, 0xeaa127fa,
    0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92,
    0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};

#define MD5_ROTL(v, n) (((v) << (n)) | ((v) >> (32 - (n))))

/**
 * @brief Internal helper for MD5 block
 */
static void __md5_block(cgraph_uint32_t state[4],
                        const cgraph_uint8_t block[64]) {
  cgraph_uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
  cgraph_uint32_t m[16];
  cgraph_size_t i;
  for (i = 0; i < 16; i++) {
    m[i] = __hash_ld32(block + 4 * i);
  }
  for (i = 0; i < 64; i++) {
    cgraph_uint32_t f, g;
    switch (i >> 4) {
      case 0:
        f = (b & c) | (~b & d);
        g = i;
        break;
      case 1:
        f = (d & b) | (~d & c);
        g = (5 * i + 1) % 16;
        break;
      case 2:
        f = b ^ c ^ d;
        g = (3 * i + 5) % 16;
        break;
      default:
        f = c ^ (b | ~d);
        g = (7 * i) % 16;
        break;
    }
    {
      const cgraph_uint32_t tmp = d;
      d = c;
      c = b;
      b = b + MD5_ROTL(a + f + __md5_k[i] + m[g], __md5_s[i]);
      a = tmp;
    }
  }
  state[0] += a;
  state[1] += b;
  state[2] += c;
  state[3] += d;
}

/**
 * @brief Compute the MD5 digest of the byte buffer
 */
cgraph_hash128_t cgraph_encrypt_md5(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  cgraph_hash128_t res;
  cgraph_uint32_t state[4] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
  cgraph_uint64_t bits = (cgraph_uint64_t)len * 8;
  cgraph_size_t off = 0, tail_len;
  cgraph_uint8_t tail[128];
  for (; off + 64 <= len; off += 64) {
    __md5_block(state, data + off);
  }
  tail_len = len - off;
  cgraph_memcpy(tail, data + off, tail_len);
  tail[tail_len] = 0x80;
  tail_len += 1;
  if (56 < tail_len) {
    cgraph_memset(tail + tail_len, 0, 64 - tail_len);
    __md5_block(state, tail);
    tail_len = 0;
  }
  cgraph_memset(tail + tail_len, 0, 56 - tail_len);
  tail[56] = (cgraph_uint8_t)bits;
  tail[57] = (cgraph_uint8_t)(bits >> 8);
  tail[58] = (cgraph_uint8_t)(bits >> 16);
  tail[59] = (cgraph_uint8_t)(bits >> 24);
  tail[60] = (cgraph_uint8_t)(bits >> 32);
  tail[61] = (cgraph_uint8_t)(bits >> 40);
  tail[62] = (cgraph_uint8_t)(bits >> 48);
  tail[63] = (cgraph_uint8_t)(bits >> 56);
  __md5_block(state, tail);
  HASH_INIT(res);
  res.data[0] = state[0];
  res.data[1] = state[1];
  res.data[2] = state[2];
  res.data[3] = state[3];

  return res;
}

/** MD5 has no inverse: the decrypt entry mirrors the digest */
cgraph_hash128_t cgraph_decrypt_md5(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  return cgraph_encrypt_md5(data, len);
}

/* ============================== SM3 (SM2 hash) ============================ */

static cgraph_uint32_t __sm3_rotl(cgraph_uint32_t v, const cgraph_size_t n) {
  return (v << n) | (v >> (32 - n));
}

/**
 * @brief Internal helper for SM3 p0
 */
static cgraph_uint32_t __sm3_p0(cgraph_uint32_t v) {
  return v ^ __sm3_rotl(v, 9) ^ __sm3_rotl(v, 17);
}

/**
 * @brief Internal helper for SM3 p1
 */
static cgraph_uint32_t __sm3_p1(cgraph_uint32_t v) {
  return v ^ __sm3_rotl(v, 15) ^ __sm3_rotl(v, 23);
}

/**
 * @brief Internal helper for SM3 block
 */
static void __sm3_block(cgraph_uint32_t v[8], const cgraph_uint8_t block[64]) {
  cgraph_uint32_t w[68], wp[64];
  cgraph_uint32_t a = v[0], b = v[1], c = v[2], d = v[3], e = v[4], f = v[5],
                  g = v[6], h = v[7];
  cgraph_size_t j;
  for (j = 0; j < 16; j++) {
    w[j] = __hash_bd32(block + 4 * j);
  }
  for (j = 16; j < 68; j++) {
    w[j] = __sm3_p1(w[j - 16] ^ w[j - 9] ^ __sm3_rotl(w[j - 3], 15)) ^
           __sm3_rotl(w[j - 13], 7) ^ w[j - 6];
  }
  for (j = 0; j < 64; j++) {
    wp[j] = w[j] ^ w[j + 4];
  }
  for (j = 0; j < 64; j++) {
    const cgraph_uint32_t t = (j < 16) ? (0x79cc4519U) : (0x7a879d8aU);
    const cgraph_uint32_t ss1 =
        __sm3_rotl(__sm3_rotl(a, 12) + e + __sm3_rotl(t, j % 32), 7);
    const cgraph_uint32_t ss2 = ss1 ^ __sm3_rotl(a, 12);
    const cgraph_uint32_t ff =
        (j < 16) ? (a ^ b ^ c) : ((a & b) | (a & c) | (b & c));
    const cgraph_uint32_t gg =
        (j < 16) ? (e ^ f ^ g) : ((e & f) | (~e & g));
    const cgraph_uint32_t tt1 = ff + d + ss2 + wp[j];
    const cgraph_uint32_t tt2 = gg + h + ss1 + w[j];
    d = c;
    c = __sm3_rotl(b, 9);
    b = a;
    a = tt1;
    h = g;
    g = __sm3_rotl(f, 19);
    f = e;
    e = __sm3_p0(tt2);
  }
  v[0] ^= a;
  v[1] ^= b;
  v[2] ^= c;
  v[3] ^= d;
  v[4] ^= e;
  v[5] ^= f;
  v[6] ^= g;
  v[7] ^= h;
}

/**
 * @brief Compute the SM3 digest used by SM2 for the byte buffer
 */
cgraph_hash128_t cgraph_encrypt_sm2(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  /** SM2 uses the SM3 digest; expose its first 128 bits here */
  cgraph_hash128_t res;
  cgraph_uint32_t v[8] = {0x7380166f, 0x4914b2b9, 0x172442d7, 0xda8a0600,
                          0xa96f30bc, 0x163138aa, 0xe38dee4d, 0xb0fb0e4e};
  cgraph_uint64_t bits = (cgraph_uint64_t)len * 8;
  cgraph_size_t off = 0, tail_len;
  cgraph_uint8_t tail[128];
  for (; off + 64 <= len; off += 64) {
    __sm3_block(v, data + off);
  }
  tail_len = len - off;
  cgraph_memcpy(tail, data + off, tail_len);
  tail[tail_len] = 0x80;
  tail_len += 1;
  if (56 < tail_len) {
    cgraph_memset(tail + tail_len, 0, 64 - tail_len);
    __sm3_block(v, tail);
    tail_len = 0;
  }
  cgraph_memset(tail + tail_len, 0, 56 - tail_len);
  tail[56] = (cgraph_uint8_t)(bits >> 56);
  tail[57] = (cgraph_uint8_t)(bits >> 48);
  tail[58] = (cgraph_uint8_t)(bits >> 40);
  tail[59] = (cgraph_uint8_t)(bits >> 32);
  tail[60] = (cgraph_uint8_t)(bits >> 24);
  tail[61] = (cgraph_uint8_t)(bits >> 16);
  tail[62] = (cgraph_uint8_t)(bits >> 8);
  tail[63] = (cgraph_uint8_t)bits;
  __sm3_block(v, tail);
  HASH_INIT(res);
  res.data[0] = v[0];
  res.data[1] = v[1];
  res.data[2] = v[2];
  res.data[3] = v[3];

  return res;
}

/** SM2 has no symmetric inverse: the decrypt entry mirrors the digest */
cgraph_hash128_t cgraph_decrypt_sm2(const cgraph_uint8_t *data,
                                    const cgraph_size_t len) {
  return cgraph_encrypt_sm2(data, len);
}

/** SM4 algorithm */
static const cgraph_uint8_t sm4_s[256] = {
    0xd6, 0x90, 0xe9, 0xfe, 0xcc, 0xe1, 0x3d, 0xb7, 0x16, 0xb6, 0x14, 0xc2,
    0x28, 0xfb, 0x2c, 0x05, 0x2b, 0x67, 0x9a, 0x76, 0x2a, 0xbe, 0x04, 0xc3,
    0xaa, 0x44, 0x13, 0x26, 0x49, 0x86, 0x06, 0x99, 0x9c, 0x42, 0x50, 0xf4,
    0x91, 0xef, 0x98, 0x7a, 0x33, 0x54, 0x0b, 0x43, 0xed, 0xcf, 0xac, 0x62,
    0xe4, 0xb3, 0x1c, 0xa9, 0xc9, 0x08, 0xe8, 0x95, 0x80, 0xdf, 0x94, 0xfa,
    0x75, 0x8f, 0x3f, 0xa6, 0x47, 0x07, 0xa7, 0xfc, 0xf3, 0x73, 0x17, 0xba,
    0x83, 0x59, 0x3c, 0x19, 0xe6, 0x85, 0x4f, 0xa8, 0x68, 0x6b, 0x81, 0xb2,
    0x71, 0x64, 0xda, 0x8b, 0xf8, 0xeb, 0x0f, 0x4b, 0x70, 0x56, 0x9d, 0x35,
    0x1e, 0x24, 0x0e, 0x5e, 0x63, 0x58, 0xd1, 0xa2, 0x25, 0x22, 0x7c, 0x3b,
    0x01, 0x21, 0x78, 0x87, 0xd4, 0x00, 0x46, 0x57, 0x9f, 0xd3, 0x27, 0x52,
    0x4c, 0x36, 0x02, 0xe7, 0xa0, 0xc4, 0xc8, 0x9e, 0xea, 0xbf, 0x8a, 0xd2,
    0x40, 0xc7, 0x38, 0xb5, 0xa3, 0xf7, 0xf2, 0xce, 0xf9, 0x61, 0x15, 0xa1,
    0xe0, 0xae, 0x5d, 0xa4, 0x9b, 0x34, 0x1a, 0x55, 0xad, 0x93, 0x32, 0x30,
    0xf5, 0x8c, 0xb1, 0xe3, 0x1d, 0xf6, 0xe2, 0x2e, 0x82, 0x66, 0xca, 0x60,
    0xc0, 0x29, 0x23, 0xab, 0x0d, 0x53, 0x4e, 0x6f, 0xd5, 0xdb, 0x37, 0x45,
    0xde, 0xfd, 0x8e, 0x2f, 0x03, 0xff, 0x6a, 0x72, 0x6d, 0x6c, 0x5b, 0x51,
    0x8d, 0x1b, 0xaf, 0x92, 0xbb, 0xdd, 0xbc, 0x7f, 0x11, 0xd9, 0x5c, 0x41,
    0x1f, 0x10, 0x5a, 0xd8, 0x0a, 0xc1, 0x31, 0x88, 0xa5, 0xcd, 0x7b, 0xbd,
    0x2d, 0x74, 0xd0, 0x12, 0xb8, 0xe5, 0xb4, 0xb0, 0x89, 0x69, 0x97, 0x4a,
    0x0c, 0x96, 0x77, 0x7e, 0x65, 0xb9, 0xf1, 0x09, 0xc5, 0x6e, 0xc6, 0x84,
    0x18, 0xf0, 0x7d, 0xec, 0x3a, 0xdc, 0x4d, 0x20, 0x79, 0xee, 0x5f, 0x3e,
    0xd7, 0xcb, 0x39, 0x48};

static const cgraph_uint32_t sm4_fk[4] = {0xa3b1bac6, 0x56aa3350, 0x677d9197,
                                          0xb27022dc};

static const cgraph_uint32_t sm4_ck[32] = {
    0x00070e15, 0x1c232a31, 0x383f464d, 0x545b6269, 0x70777e85, 0x8c939aa1,
    0xa8afb6bd, 0xc4cbd2d9, 0xe0e7eef5, 0xfc030a11, 0x181f262d, 0x343b4249,
    0x50575e65, 0x6c737a81, 0x888f969d, 0xa4abb2b9, 0xc0c7ced5, 0xdce3eaf1,
    0xf8ff060d, 0x141b2229, 0x30373e45, 0x4c535a61, 0x686f767d, 0x848b9299,
    0xa0a7aeb5, 0xbcc3cad1, 0xd8dfe6ed, 0xf4fb0209, 0x10171e25, 0x2c333a41,
    0x484f565d, 0x646b7279};

#ifdef ARRAY_SIZE
#undef ARRAY_SIZE
#endif

#ifdef HASH_TIMES
#undef HASH_TIMES
#endif

#ifdef HASH_INIT
#undef HASH_INIT
#endif

#ifdef HASH_FPRINT
#undef HASH_FPRINT
#endif
