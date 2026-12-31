/**
 * @file cgraph_string.h
 * @brief the apis of DATA TYPE cgraph_string_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_STRING_H__
#define __CGRAPH_STRING_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

#include "cgraph_int8.h"

#include "cgraph_template_off.h"
#define TYPE_STRING
#include "cgraph_template.h"

/** data details: if needs another data memory, define Macro TYPE_WITH_DATA */
#define TYPE_WITH_DATA
#define DATA_NAME char
#define DATA_UNAME uchar
#define DATA_INAME int8
#define DATA_TYPE TYPE_T(DATA_NAME)
#define DATA_UTYPE TYPE_T(DATA_UNAME)
#define DATA_ID ID_T(CHAR)
#define DATA_BITS (8 * sizeof(DATA_TYPE))
#define DATA_BYTES(x) FUNCTION(DATA_INAME, ubitceil)((x))
#define DATA_END ('\0')
#define DATA_ZERO ('0')
#define DATA_ONE ('1')
#define DATA_ONES ('1')
#define DATA_MIN (' ')
#define DATA_MAX ('~')

/** type details: */
#define NAME string
#define TYPE TYPE_T(NAME)
#define ID ID_T(STRING)
#define BITS (8 * sizeof(TYPE))
#define OUT_FMT "%s"
#define ZERO(x) FUNCTION(NAME, zero)((x))
#define ONE(x) FUNCTION(NAME, one)((x))
#define ONES(x) FUNCTION(NAME, ones)((x))
#define MIN(x) FUNCTION(NAME, min)((x))
#define MAX(x) FUNCTION(NAME, max)((x))

/**
 * @struct cgraph_string_t
 * @brief the object of string
 */
typedef struct {
  CGRAPH_BASE
  CGRAPH_DATA_ROOT
} cgraph_string_t;

/** template module */
#include "cgraph_template_data.ht"

/** string hash functions */
extern cgraph_size_t FUNCTION(NAME, jshash)(const TYPE *cthis);
/**
 * @brief Compute the SDBM hash
 */
extern cgraph_size_t FUNCTION(NAME, sdbmhash)(const TYPE *cthis);
/**
 * @brief Compute the RS hash
 */
extern cgraph_size_t FUNCTION(NAME, rshash)(const TYPE *cthis);
/**
 * @brief Compute the ELF hash
 */
extern cgraph_size_t FUNCTION(NAME, elfhash)(const TYPE *cthis);
/**
 * @brief Compute the BKDR hash
 */
extern cgraph_size_t FUNCTION(NAME, bkdrhash)(const TYPE *cthis);
/**
 * @brief Initialize from a character buffer
 */
extern TYPE *FUNCTION(NAME, initc)(TYPE *cthis, const cgraph_char_t *data,
                                   const cgraph_size_t len);
/**
 * @brief Initialize from a formatted string
 */
extern TYPE *FUNCTION(NAME, initf)(TYPE *cthis, const cgraph_char_t *format,
                                   ...);

/**
 * @brief Check whether every character is alphanumeric
 */
extern cgraph_bool_t FUNCTION(NAME, isalnum)(const TYPE *cthis);
/**
 * @brief Check whether the value is alphabetic
 */
extern cgraph_bool_t FUNCTION(NAME, isalpha)(const TYPE *cthis);
/**
 * @brief Check whether the value is blank
 */
extern cgraph_bool_t FUNCTION(NAME, isblank)(const TYPE *cthis);
/**
 * @brief Check whether the value is a digit
 */
extern cgraph_bool_t FUNCTION(NAME, isdigit)(const TYPE *cthis);
/**
 * @brief Check whether the value is lowercase
 */
extern cgraph_bool_t FUNCTION(NAME, islower)(const TYPE *cthis);
/**
 * @brief Check whether the value is printable
 */
extern cgraph_bool_t FUNCTION(NAME, isprint)(const TYPE *cthis);
/**
 * @brief Check whether the value is whitespace
 */
extern cgraph_bool_t FUNCTION(NAME, isspace)(const TYPE *cthis);
/**
 * @brief Check whether the value is uppercase
 */
extern cgraph_bool_t FUNCTION(NAME, isupper)(const TYPE *cthis);

/**
 * @brief Check whether the value is a path split character
 */
extern cgraph_bool_t FUNCTION(NAME, ispsplit)(const TYPE *cthis);
/**
 * @brief Check whether the value is an end-of-line marker
 */
extern cgraph_bool_t FUNCTION(NAME, isendl)(const TYPE *cthis);

/**
 * @brief Convert to lowercase
 */
extern TYPE *FUNCTION(NAME, lower)(TYPE *cthis);
/**
 * @brief Convert to uppercase
 */
extern TYPE *FUNCTION(NAME, upper)(TYPE *cthis);
/**
 * @brief Convert to title case
 */
extern TYPE *FUNCTION(NAME, title)(TYPE *cthis);
/**
 * @brief Capitalize the first character
 */
extern TYPE *FUNCTION(NAME, capitalized)(TYPE *cthis);
/**
 * @brief Lowercase the first character
 */
extern TYPE *FUNCTION(NAME, flower)(TYPE *cthis);
/**
 * @brief Uppercase the first character
 */
extern TYPE *FUNCTION(NAME, fupper)(TYPE *cthis);

/**
 * @brief Remove occurrences of a character from a buffer
 */
extern TYPE *FUNCTION(NAME, subc)(const TYPE *x, const DATA_TYPE ch, TYPE *z);
/**
 * @brief Remove a name token from the string
 */
extern TYPE *FUNCTION(NAME, subnam)(const TYPE *x, TYPE *z);
/**
 * @brief Repeat the string a given number of times
 */
extern TYPE *FUNCTION(NAME, muli)(const TYPE *x, const cgraph_size_t y,
                                  TYPE *z);
/**
 * @brief Count occurrences of a character
 */
extern TYPE *FUNCTION(NAME, divc)(const TYPE *x, const DATA_TYPE ch, TYPE *z);
/**
 * @brief Remove occurrences of a character
 */
extern TYPE *FUNCTION(NAME, modc)(const TYPE *x, const DATA_TYPE ch, TYPE *z);

/**
 * @brief Replace occurrences of one substring with another
 */
extern TYPE *FUNCTION(NAME, replace)(TYPE *cthis, const TYPE *ch1,
                                     const TYPE *ch2);
/**
 * @brief Replace occurrences of one character with another
 */
extern TYPE *FUNCTION(NAME, replacec)(TYPE *cthis, const DATA_TYPE ch1,
                                      const DATA_TYPE ch2);

/**
 * @brief Remove a trailing newline
 */
extern TYPE *FUNCTION(NAME, chomp)(TYPE *cthis);
/**
 * @brief Strip characters from both ends
 */
extern TYPE *FUNCTION(NAME, strip)(TYPE *cthis, const cgraph_char_t *data);
/**
 * @brief Strip characters from the left
 */
extern TYPE *FUNCTION(NAME, lstrip)(TYPE *cthis, const cgraph_char_t *data);
/**
 * @brief Strip characters from the right
 */
extern TYPE *FUNCTION(NAME, rstrip)(TYPE *cthis, const cgraph_char_t *data);
/**
 * @brief Strip a character from both ends
 */
extern TYPE *FUNCTION(NAME, stripc)(TYPE *cthis, const DATA_TYPE ch);
/**
 * @brief Strip a character from the left
 */
extern TYPE *FUNCTION(NAME, lstripc)(TYPE *cthis, const DATA_TYPE ch);
/**
 * @brief Strip a character from the right
 */
extern TYPE *FUNCTION(NAME, rstripc)(TYPE *cthis, const DATA_TYPE ch);
/**
 * @brief Check whether the string starts with a prefix
 */
extern cgraph_bool_t FUNCTION(NAME, startswith)(const TYPE *cthis,
                                                const DATA_TYPE *cstr,
                                                const cgraph_size_t len);
/**
 * @brief Check whether the string ends with a suffix
 */
extern cgraph_bool_t FUNCTION(NAME, endswith)(const TYPE *cthis,
                                              const DATA_TYPE *cstr,
                                              const cgraph_size_t len);

/**
 * @brief Check whether the string starts with a character
 */
extern cgraph_bool_t FUNCTION(NAME, startswithc)(const TYPE *cthis,
                                                 const DATA_TYPE ch);
/**
 * @brief Check whether the string ends with a character
 */
extern cgraph_bool_t FUNCTION(NAME, endswithc)(const TYPE *cthis,
                                               const DATA_TYPE ch);

/**
 * @brief Check whether the string is GB2312 encoded
 */
extern cgraph_bool_t FUNCTION(NAME, isgb2312)(const TYPE *cthis);
/**
 * @brief Return the GB2312 length
 */
extern cgraph_size_t FUNCTION(NAME, len_gb2312)(const TYPE *cthis);
/**
 * @brief Check whether the string is GBK encoded
 */
extern cgraph_bool_t FUNCTION(NAME, isgbk)(const TYPE *cthis);
/**
 * @brief Return the GBK length
 */
extern cgraph_size_t FUNCTION(NAME, len_gbk)(const TYPE *cthis);
/**
 * @brief Check whether the string is Big5 encoded
 */
extern cgraph_bool_t FUNCTION(NAME, isbig5)(const TYPE *cthis);
/**
 * @brief Return the Big5 length
 */
extern cgraph_size_t FUNCTION(NAME, len_big5)(const TYPE *cthis);
/**
 * @brief Check whether the string is UTF-8 encoded
 */
extern cgraph_bool_t FUNCTION(NAME, isutf8)(const TYPE *cthis);
/**
 * @brief Return the UTF-8 length
 */
extern cgraph_size_t FUNCTION(NAME, len_utf8)(const TYPE *cthis);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_MACRO_CFLAG__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_STRING_H__ */
