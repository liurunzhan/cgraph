/**
 * @file cgraph_memory.h
 * @brief the apis of memory management
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_MEMORY_H__
#define __CGRAPH_MEMORY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

/*
 * mem management functions:
 * 1) is packaged with standard library functions
 * 2) with error information added
 * 3) except for cgraph_calloc and cgraph_realloc, the operated mem length
 * can be a postive or negative number, where a postive number means forward
 * operation and a negative number means reverse operation
 */
extern void *cgraph_calloc(const cgraph_size_t size);
/**
 * @brief Resize a tracked allocation from
 */
extern void *cgraph_realloc(void *mem, const cgraph_size_t size1,
                            const cgraph_size_t size2, cgraph_bool_t *error);
/** number of live allocations made through cgraph_calloc */
extern cgraph_size_t cgraph_memory_count(void);
/**
 * @brief Fill
 */
extern void *cgraph_memset(void *mem, cgraph_uint_t ch, cgraph_size_t n);
/**
 * @brief Copy
 */
extern void *cgraph_memcpy(void *dest, const void *src, const cgraph_size_t n);
/**
 * @brief Copy at most
 */
extern void *cgraph_memscpy(void *dest, const void *src, const cgraph_size_t dn,
                            const cgraph_size_t sn);
/**
 * @brief Count bytes before the first byte equal to
 */
extern cgraph_size_t cgraph_memlen(const void *mem, const cgraph_uint_t end);
/**
 * @brief Find the first byte equal to
 */
extern void *cgraph_memend(const void *mem, const cgraph_uint_t end);
/**
 * @brief Compare two byte blocks of
 */
extern cgraph_bool_t cgraph_memcmp(const void *mem1, const void *mem2,
                                   const cgraph_size_t n);
/**
 * @brief Reverse
 */
extern void *cgraph_memrev(void *mem, cgraph_size_t n);
/**
 * @brief Search for byte
 */
extern void *cgraph_memchr(const void *mem, cgraph_int_t ch,
                           const cgraph_size_t n);
/**
 * @brief Search for byte
 */
extern void *cgraph_memrchr(const void *mem, cgraph_int_t ch,
                            const cgraph_size_t n);
/**
 * @brief Release a block allocated by cgraph_calloc or cgraph_realloc and
 *        decrement the live allocation count
 */
extern void cgraph_free(void *mem);

/**
 * @brief Return the significant bit length of a big-endian byte buffer
 */
extern cgraph_size_t cgraph_abitlen(const void *mem, const cgraph_size_t n);
/**
 * @brief Count elements from
 */
extern cgraph_size_t cgraph_adatlen(const void *mem, const cgraph_size_t n,
                                    const cgraph_size_t datsize,
                                    cgraph_bool_t (*func)(const void *data));
/**
 * @brief Compare
 */
extern cgraph_bool_t
cgraph_datcmp(const void *dest, const void *src, const cgraph_size_t n,
              const cgraph_size_t datsize,
              cgraph_bool_t (*func)(const void *x, const void *y));

/*
 * c-type string management functions:
 * 1) is packaged with standard library functions
 * 2) with error information added
 */
extern cgraph_size_t cgraph_strlen(const cgraph_char_t *str);
/**
 * @brief Return a pointer to the last character before the terminating NUL
 */
extern cgraph_char_t *cgraph_strend(const cgraph_char_t *str);
/**
 * @brief Return a pointer to the end character of
 */
extern cgraph_char_t *cgraph_strnend(const cgraph_char_t *str,
                                     const cgraph_size_t n);
/**
 * @brief Copy a NUL-terminated string from
 */
extern cgraph_char_t *cgraph_strcpy(cgraph_char_t *dest,
                                    const cgraph_char_t *src);
/**
 * @brief Copy at most
 */
extern cgraph_char_t *cgraph_strncpy(cgraph_char_t *dest,
                                     const cgraph_char_t *src,
                                     const cgraph_size_t n);
/**
 * @brief Bounded NUL-terminating string copy
 */
extern cgraph_char_t *cgraph_strscpy(cgraph_char_t *dest,
                                     const cgraph_char_t *src,
                                     const cgraph_size_t n);
/**
 * @brief Append a NUL-terminated string
 */
extern cgraph_char_t *cgraph_strcat(cgraph_char_t *dest,
                                    const cgraph_char_t *src);
/**
 * @brief Append at most
 */
extern cgraph_char_t *cgraph_strncat(cgraph_char_t *dest,
                                     const cgraph_char_t *src,
                                     const cgraph_size_t n);
/**
 * @brief Bounded string concatenation with NUL termination
 */
extern cgraph_char_t *cgraph_strscat(cgraph_char_t *dest,
                                     const cgraph_char_t *src,
                                     const cgraph_size_t n);
/**
 * @brief Compare two strings for equality
 */
extern cgraph_bool_t cgraph_strcmp(const cgraph_char_t *str1,
                                   const cgraph_char_t *str2);
/**
 * @brief Compare two strings for equality ignoring character case
 */
extern cgraph_bool_t cgraph_strcasecmp(const cgraph_char_t *str1,
                                       const cgraph_char_t *str2);
/**
 * @brief Compare at most
 */
extern cgraph_bool_t cgraph_strncmp(const cgraph_char_t *str1,
                                    const cgraph_char_t *str2,
                                    const cgraph_size_t n);
/**
 * @brief Compare at most
 */
extern cgraph_bool_t cgraph_strncasecmp(const cgraph_char_t *str1,
                                        const cgraph_char_t *str2,
                                        const cgraph_size_t n);
/**
 * @brief Reverse a NUL-terminated string in place
 */
extern cgraph_char_t *cgraph_strrev(cgraph_char_t *str);
/**
 * @brief Reverse the first
 */
extern cgraph_char_t *cgraph_strnrev(cgraph_char_t *str, const cgraph_size_t n);
/**
 * @brief Split
 */
extern cgraph_char_t *cgraph_strtok(cgraph_char_t *str,
                                    const cgraph_char_t *sep);
/**
 * @brief Tokenize a string with each token limited to
 */
extern cgraph_char_t *cgraph_strntok(cgraph_char_t *str,
                                     const cgraph_char_t *sep,
                                     const cgraph_size_t n);
/**
 * @brief Reentrant tokenizer storing continuation state in
 */
extern cgraph_char_t *cgraph_strstok(cgraph_char_t *str,
                                     const cgraph_char_t *sep,
                                     cgraph_char_t **cbuf);
/**
 * @brief Find the first occurrence of
 */
extern cgraph_char_t *cgraph_strchr(const cgraph_char_t *str, cgraph_int_t ch);
/**
 * @brief Find the first occurrence of
 */
extern cgraph_char_t *cgraph_strnchr(const cgraph_char_t *str, cgraph_int_t ch,
                                     const cgraph_size_t n);
/**
 * @brief Find the
 */
extern cgraph_char_t *cgraph_strchrn(const cgraph_char_t *str, cgraph_int_t ch,
                                     const cgraph_size_t n);
/**
 * @brief Find the last occurrence of
 */
extern cgraph_char_t *cgraph_strrchr(const cgraph_char_t *str, cgraph_int_t ch);
/**
 * @brief Find the last occurrence of
 */
extern cgraph_char_t *cgraph_strnrchr(const cgraph_char_t *str, cgraph_int_t ch,
                                      const cgraph_size_t n);
/**
 * @brief Find the
 */
extern cgraph_char_t *cgraph_strrchrn(const cgraph_char_t *str, cgraph_int_t ch,
                                      const cgraph_size_t n);
/**
 * @brief Find the first occurrence of substring
 */
extern cgraph_char_t *cgraph_strstr(const cgraph_char_t *src,
                                    cgraph_char_t *dest);
/**
 * @brief Find
 */
extern cgraph_char_t *cgraph_strnstr(const cgraph_char_t *src,
                                     cgraph_char_t *dest,
                                     const cgraph_size_t n);
/**
 * @brief Find the
 */
extern cgraph_char_t *cgraph_strstrn(const cgraph_char_t *src,
                                     cgraph_char_t *dest,
                                     const cgraph_size_t n);

/**
 * @brief Scan
 */
extern cgraph_char_t *cgraph_bufend(const cgraph_char_t *buf,
                                    const cgraph_char_t ch,
                                    const cgraph_size_t size,
                                    cgraph_size_t *pos);
/**
 * @brief Scan backward from
 */
extern cgraph_char_t *cgraph_bufendswith(const cgraph_char_t *buf,
                                         const cgraph_char_t ch,
                                         const cgraph_size_t pos,
                                         cgraph_size_t *npos);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_MEMORY_H__ */
