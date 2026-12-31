#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "cgraph_error.h"
#include "cgraph_math.h"
#include "cgraph_memory.h"

/** number of live allocations made through cgraph_calloc; cgraph_realloc
 *  keeps it unchanged (the old block is released when the new one appears),
 *  cgraph_free decrements it */
static cgraph_size_t __cgraph_alloc_cnt__ = 0;

/**
 * @brief Return the number of live allocations tracked by cgraph_calloc and
 *        cgraph_realloc.
 */
cgraph_size_t cgraph_memory_count(void) { return __cgraph_alloc_cnt__; }

/**
 * @brief Allocate a zero-initialized block of @p size bytes and track it.
 * @return A pointer to the allocated block, or NULL if @p size is not positive
 *         or allocation fails.
 */
void *cgraph_calloc(const cgraph_size_t size) {
  void *res = NULL;
  if ((0 >= size) || (NULL == (res = calloc((size_t)size, 1)))) {
    goto CERROR;
  }
  __cgraph_alloc_cnt__ += 1;

  return res;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_TIME_FUNCTION_STYLE_ENTRY,
                        CGRAPH_LEVEL_FATAL,
                        "memory size %ld is an unsupported value", size);
#endif

  return NULL;
}

/**
 * @brief Resize a tracked allocation from @p size1 to @p size2 bytes.
 * @details A NULL @p mem behaves like cgraph_calloc; newly added bytes are
 *          zero-filled. Equal sizes keep the block unchanged. On failure the
 *          original block is preserved and @p error is set to CGRAPH_TRUE.
 */
void *cgraph_realloc(void *mem, const cgraph_size_t size1,
                     const cgraph_size_t size2, cgraph_bool_t *error) {
  void *mem2 = mem;
  cgraph_size_t dsize = size2 - size1;
  if (NULL != error) {
    *error = CGRAPH_FALSE;
  }
  if (NULL == mem) {
    if (0 >= size2) {
      goto CERROR;
    }
    mem2 = calloc((size_t)size2, 1);
    if (NULL == mem2) {
      goto CERROR;
    }
    __cgraph_alloc_cnt__ += 1;
    return mem2;
  }
  if (0 == dsize) {
    /** the requested size equals the current one: keep the block */
    return mem;
  }
  if (0 >= size2) {
    goto CERROR;
  }
  mem2 = realloc(mem, (size_t)size2);
  if (NULL == mem2) {
    goto CERROR;
  }
  if (0 < dsize) {
    memset(CGRAPH_PTRADDR2V(mem2, size1), 0, (size_t)dsize);
  }

  if (NULL != error) {
    *error = CGRAPH_FALSE;
  }
#ifdef DEBUG
  if (mem != mem2) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_INFO,
        "old address " CGRAPH_VARADDR_OUT_FMT
        " is not equal to the new one " CGRAPH_VARADDR_OUT_FMT __PLAT_ENDL,
        mem, mem2);
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_INFO,
                          "realloc a new memory and notice to use the new "
                          "address " CGRAPH_VARADDR_OUT_FMT __PLAT_ENDL,
                          mem2);
  }
#endif

  return mem2;
  /* errors output for debugging */
CERROR:
  if (NULL != error) {
    *error = CGRAPH_TRUE;
  }
#ifdef DEBUG
  if (0 == dsize) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "reallocated memory size %ld is equal to the previous", size2);
  }
  if (0 >= size2) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "reallocated memory size %ld is an unsupported value, "
        "keep it as default address",
        size2);
  }
  if (NULL == mem2) {
  }
#endif

  return mem;
}

/**
 * @brief Fill @p n bytes starting at @p mem with @p ch.
 * @details A negative @p n writes @p |n| bytes in decreasing address order.
 * @return @p mem.
 */
void *cgraph_memset(void *mem, cgraph_uint_t ch, cgraph_size_t n) {
  if ((NULL == mem) || (0 == n)) {
    goto CERROR;
  }
  if (0 < n) {
    memset(mem, ch, n);
  } else {
    cgraph_addr_t pmem = (cgraph_addr_t)mem;
    CGRAPH_RLOOP(i, 0, n)
    *(pmem--) = ch;
    CGRAPH_LOOP_END
  }

  return mem;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == mem) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source memory is empty");
  }
  if (0 == n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "copied memory size %ld is an unsupported value", n);
  }
#endif

  return mem;
}

/**
 * @brief Copy @p n bytes from @p src to @p dest.
 * @details A negative @p n copies @p |n| bytes in decreasing address order.
 * @return @p dest.
 */
void *cgraph_memcpy(void *dest, const void *src, const cgraph_size_t n) {
  if ((NULL == dest) || (NULL == src) || (0 == n)) {
    goto CERROR;
  }
  if (dest == src) {
    return dest;
  }
  if (0 < n) {
    memcpy(dest, src, n);
  } else {
    cgraph_addr_t pdest = (cgraph_addr_t)dest, psrc = (cgraph_addr_t)src;
    CGRAPH_RLOOP(i, 0, n)
    *(pdest--) = *(psrc--);
    CGRAPH_LOOP_END
  }

  return dest;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == dest) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination memory is empty");
  }
  if (NULL == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source memory is empty");
  }
  if (0 == n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "copied memory size %ld is an unsupported value", n);
  }
#endif

  return dest;
}

/**
 * @brief Copy at most @p dn bytes from @p src into @p dest.
 * @details For positive @p sn the copied length is min(dn, sn); for negative
 *          @p sn the copy proceeds in decreasing address order with length
 *          min(dn, -sn).
 * @return @p dest.
 */
void *cgraph_memscpy(void *dest, const void *src, const cgraph_size_t dn,
                     const cgraph_size_t sn) {
  if ((NULL == dest) || (NULL == src) || (0 >= dn) || (0 == sn)) {
    goto CERROR;
  }
  if (dest == src) {
    return dest;
  }
  {
    cgraph_addr_t pdest = (cgraph_addr_t)dest, psrc = (cgraph_addr_t)src;
    if (0 < sn) {
      cgraph_size_t n = CGRAPH_MIN(dn, sn);
      memcpy(dest, src, (size_t)n);
    } else {
      cgraph_size_t n = CGRAPH_MIN(dn, -sn), i;
      for (i = 0; i < n; i++) {
        *(pdest--) = *(psrc--);
      }
    }
  }

  return dest;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == dest) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination memory pointer is empty");
  }
  if (NULL == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source memory pointer is empty");
  }
  if (0 >= dn) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination memory size %ld is an unsupported value",
                          dn);
  }
  if (0 == sn) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "copied memory size %ld is an unsupported value", sn);
  }
#endif

  return dest;
}

/**
 * @brief Count bytes before the first byte equal to @p end.
 * @return The number of bytes scanned, or 0 when @p mem is NULL.
 */
cgraph_size_t cgraph_memlen(const void *mem, const cgraph_uint_t end) {
  cgraph_size_t n = 0;
  const cgraph_uint8_t target = (cgraph_uint8_t)end;
  const cgraph_addr_t pmem = (cgraph_addr_t)mem;
  if (NULL == mem) {
    return n;
  }
  while (target != pmem[n]) {
    n++;
  }

  return n;
}

/**
 * @brief Find the first byte equal to @p end in @p mem.
 * @return A pointer to the matching byte, or @p mem when it is NULL.
 */
void *cgraph_memend(const void *mem, const cgraph_uint_t end) {
  cgraph_addr_t pmem = (cgraph_addr_t)mem;
  const cgraph_uint8_t target = (cgraph_uint8_t)end;
  if (NULL == pmem) {
    return pmem;
  }
  while (target != *pmem) {
    pmem++;
  }

  return pmem;
}

/**
 * @brief Compare two byte blocks of @p n bytes.
 * @details Negative @p n compares in decreasing address order.
 * @return CGRAPH_TRUE when the blocks are equal, otherwise CGRAPH_FALSE.
 */
cgraph_bool_t cgraph_memcmp(const void *mem1, const void *mem2,
                            const cgraph_size_t n) {
  cgraph_addr_t pmem1, pmem2;
  cgraph_size_t len;
  if ((mem1 == mem2) || (0 == n)) {
    return CGRAPH_TRUE;
  }
  if ((NULL == mem1) || (NULL == mem2)) {
    return CGRAPH_FALSE;
  }
  if (0 < n) {
    return CGRAPH_TEST(0 == memcmp(mem1, mem2, (size_t)n));
  }
  pmem1 = (cgraph_addr_t)mem1;
  pmem2 = (cgraph_addr_t)mem2;
  len = n;
  while (0 > len) {
    if (*pmem1 != *pmem2) {
      return CGRAPH_FALSE;
    }
    pmem1--;
    pmem2--;
    len++;
  }
  return CGRAPH_TRUE;
}

/**
 * @brief Reverse @p |n| bytes starting at @p mem.
 * @details Positive @p n reverses bytes in forward order; negative @p n
 *          reverses the corresponding range in decreasing address order.
 * @return @p mem.
 */
void *cgraph_memrev(void *mem, cgraph_size_t n) {
  cgraph_addr_t _start, _end;
  if ((NULL == mem) || (0 == n)) {
    goto CERROR;
  }
  if (0 < n) {
    _start = (cgraph_addr_t)mem;
    _end = _start + n - 1;
  } else {
    _start = ((cgraph_addr_t)mem) + n + 1;
    _end = (cgraph_addr_t)mem;
  }
  for (; _start < _end; _start++, _end--) {
    const cgraph_uint8_t data = *_start;
    *_start = *_end;
    *_end = data;
  }

  return mem;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == mem) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "memory pointer is empty");
  }
  if (0 == n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "mem length %ld is equal to zero error", n);
  }
#endif

  return mem;
}

/**
 * @brief Search for byte @p ch in @p mem.
 * @details Positive @p n searches forward over @p n bytes; negative @p n
 *          searches backward over @p |n| bytes.
 * @return A pointer to the first match, or NULL when not found or @p n is zero.
 */
void *cgraph_memchr(const void *mem, cgraph_int_t ch, const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_addr_t pmem;
  cgraph_size_t len;
  if ((NULL == mem) || (0 == n)) {
    goto CERROR;
  }
  if (0 < n) {
    return (void *)memchr(mem, target, (size_t)n);
  }
  pmem = (cgraph_addr_t)mem;
  len = n;
  while (0 > len) {
    if (target == *pmem) {
      return (void *)pmem;
    }
    pmem--;
    len++;
  }
  return NULL;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == mem) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "memory pointer is empty");
  }
  if (0 == n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "memory length %ld is equal to zero error", n);
  }
#endif

  return NULL;
}

/**
 * @brief Search for byte @p ch from the opposite end of the block.
 * @details Positive @p n scans @p mem[n-1..0]; negative @p n scans the
 *          negative-direction block from its far end toward @p mem.
 * @return A pointer to the match, or NULL when not found or @p n is zero.
 */
void *cgraph_memrchr(const void *mem, cgraph_int_t ch, const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_size_t i = 0;
  if ((NULL == mem) || (0 == n)) {
    goto CERROR;
  }
  if (0 < n) {
    cgraph_addr_t pmem = ((cgraph_addr_t)mem) + n - 1;
    for (; i < n; i++, pmem--) {
      if (target == *pmem) {
        return (void *)pmem;
      }
    }
  } else {
    cgraph_addr_t pmem = ((cgraph_addr_t)mem) + n + 1;
    const cgraph_size_t count = -n;
    for (; i < count; i++, pmem++) {
      if (target == *pmem) {
        return (void *)pmem;
      }
    }
  }

  return NULL;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == mem) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "memory pointer is empty");
  }
  if (0 == n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "mem length %ld is equal to zero error", n);
  }
#endif

  return NULL;
}

/**
 * @brief Release a block allocated by cgraph_calloc or cgraph_realloc and
 *        decrement the live allocation count.
 */
void cgraph_free(void *mem) {
  if (NULL == mem) {
    return;
  }
  if (0 < __cgraph_alloc_cnt__) {
    __cgraph_alloc_cnt__ -= 1;
  }
  free(mem);
}

/**
 * @brief Return the significant bit length of a big-endian byte buffer.
 * @details Leading zero bytes are skipped; an all-zero buffer has length 0.
 */
cgraph_size_t cgraph_abitlen(const void *mem, const cgraph_size_t n) {
  cgraph_addr_t pmem;
  cgraph_size_t i;
  if ((NULL == mem) || (0 >= n)) {
    return 0;
  }
  pmem = (cgraph_addr_t)mem;
  i = 0;
  for (; (i < n) && (0 == pmem[i]); i++) {
  }
  if (i < n) {
    return ((n - i - 1) << 3) + cgraph_math_abitlen(pmem[i]);
  }
  return 0;
}

/**
 * @brief Count elements from @p mem that satisfy @p func.
 * @return The number of consecutive elements (of stride @p datsize) for which
 *         @p func returns CGRAPH_TRUE; at most @p n elements are inspected.
 */
cgraph_size_t cgraph_adatlen(const void *mem, const cgraph_size_t n,
                             const cgraph_size_t datsize,
                             cgraph_bool_t (*func)(const void *data)) {
  cgraph_size_t datlen = n;
  cgraph_addr_t pmem;
  if (!((NULL != mem) && (0 < n) && (NULL != func))) {
    return datlen;
  }
  pmem = (cgraph_addr_t)mem;
  for (; (0 < datlen) && (CGRAPH_TRUE == func(pmem));
       pmem += datsize, datlen--) {
  }

  return datlen;
}

/**
 * @brief Compare @p n elements of size @p datsize using @p func.
 * @return CGRAPH_TRUE when every element pair compares equal.
 */
cgraph_bool_t cgraph_datcmp(const void *dest, const void *src,
                            const cgraph_size_t n, const cgraph_size_t datsize,
                            cgraph_bool_t (*func)(const void *x,
                                                  const void *y)) {
  cgraph_bool_t res = CGRAPH_FALSE;
  cgraph_addr_t pdest = (cgraph_addr_t)dest, psrc = (cgraph_addr_t)src;
  if ((NULL == dest) || (NULL == src) || (0 >= n)) {
    return res;
  }
  res = CGRAPH_TRUE;
  CGRAPH_LOOP(i, 0, n)
  if (CGRAPH_FALSE == func(pdest, psrc)) {
    res = CGRAPH_FALSE;
    break;
  }
  pdest += datsize;
  psrc += datsize;
  CGRAPH_LOOP_END

  return res;
}

/** @brief Return the length of a C string, or 0 for NULL. */
cgraph_size_t cgraph_strlen(const cgraph_char_t *str) {
  return (NULL != str) ? strlen(str) : 0;
}

/**
 * @brief Return a pointer to the last character before the terminating NUL.
 * @details For an empty string the pointer to the NUL terminator is returned;
 *          for NULL the NULL pointer is returned.
 */
cgraph_char_t *cgraph_strend(const cgraph_char_t *str) {
  cgraph_size_t len;
  if (NULL == str) {
    return (cgraph_char_t *)str;
  }
  len = strlen(str);

  return (cgraph_char_t *)str + ((0 < len) ? (len - 1) : 0);
}

/**
 * @brief Return a pointer to the end character of @p str within @p n bytes.
 * @return The last character before NUL or within the first @p n bytes.
 */
cgraph_char_t *cgraph_strnend(const cgraph_char_t *str, const cgraph_size_t n) {
  return CGRAPH_ISSTR(str) ? cgraph_bufend(str, '\0', n, NULL)
                           : (cgraph_char_t *)str;
}

/**
 * @brief Copy a NUL-terminated string from @p src to @p dest.
 * @return @p dest; invalid or empty inputs leave @p dest unchanged.
 */
cgraph_char_t *cgraph_strcpy(cgraph_char_t *dest, const cgraph_char_t *src) {
  if (CGRAPH_ISNSTR2V(dest, src)) {
    goto CERROR;
  }

  return strcpy(dest, src);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "source string pointer is equal to destination string pointer");
  }
#endif

  return dest;
}

/**
 * @brief Copy at most @p n characters from @p src to @p dest.
 * @return @p dest.
 */
cgraph_char_t *cgraph_strncpy(cgraph_char_t *dest, const cgraph_char_t *src,
                              const cgraph_size_t n) {
  if ((NULL == dest) || (NULL == src) || (dest == src) || (0 >= n)) {
    goto CERROR;
  }
  return strncpy(dest, src, n);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "source string pointer is equal to destination string pointer");
  }
  if (0 >= n) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "string size %ld is smaller than or equal to zero error", n);
  }
#endif

  return dest;
}

/**
 * @brief Bounded NUL-terminating string copy.
 * @details Copies at most @p n - 1 characters and always writes a terminator.
 * @return @p dest.
 */
cgraph_char_t *cgraph_strscpy(cgraph_char_t *dest, const cgraph_char_t *src,
                              const cgraph_size_t n) {
  cgraph_size_t size;
  cgraph_char_t *pdest = dest, *psrc = (cgraph_char_t *)src;
  if ((NULL == dest) || (NULL == src) || (dest == src) || (0 >= n)) {
    goto CERROR;
  }
  size = n - 1;
  for (; (0 < size) && ('\0' != *psrc); size--) {
    *(pdest++) = *(psrc++);
  }
  *pdest = '\0';

  return dest;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (NULL == dest) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string pointer is empty");
  }
  if (0 >= n) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "buffer n %ld is smaller than or equal to zero error",
                          n);
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "source string pointer is equal to destination string pointer");
  }
#endif

  return dest;
}

/**
 * @brief Append a NUL-terminated string @p src to @p dest.
 * @return @p dest.
 */
cgraph_char_t *cgraph_strcat(cgraph_char_t *dest, const cgraph_char_t *src) {
  if (CGRAPH_ISNSTR2V(dest, src)) {
    goto CERROR;
  }

  return strcat(dest, src);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source pointer is equal to destination pointer");
  }
#endif

  return dest;
}

/**
 * @brief Append at most @p n characters of @p src to @p dest.
 * @return @p dest.
 */
cgraph_char_t *cgraph_strncat(cgraph_char_t *dest, const cgraph_char_t *src,
                              const cgraph_size_t n) {
  if (CGRAPH_ISNSTR2V(dest, src) || (0 >= n)) {
    goto CERROR;
  }

  return strncat(dest, src, n);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source pointer is equal to destination pointer");
  }
  if (0 >= n) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "string length %ld is smaller than or equal to zero error", n);
  }
#endif

  return dest;
}

/**
 * @brief Bounded string concatenation with NUL termination.
 * @details Appends at most the remaining space below @p n characters.
 * @return @p dest.
 */
cgraph_char_t *cgraph_strscat(cgraph_char_t *dest, const cgraph_char_t *src,
                              const cgraph_size_t n) {
  cgraph_size_t size;
  cgraph_char_t *pdest = dest, *psrc = (cgraph_char_t *)src;
  if ((NULL == dest) || (NULL == src) || (dest == src) || (0 >= n)) {
    goto CERROR;
  }
  size = n - 1;
  for (; (0 < size) && ('\0' != *pdest); size--, pdest++) {
  }
  for (; (0 < size) && ('\0' != *psrc); size--) {
    *(pdest++) = *(psrc++);
  }
  *pdest = '\0';

  return dest;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source pointer is equal to destination pointer");
  }
  if (0 >= n) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "string length %ld is smaller than or equal to zero error", n);
  }
#endif

  return dest;
}

/**
 * @brief Compare two strings for equality.
 * @return CGRAPH_TRUE when both strings have identical contents.
 */
cgraph_bool_t cgraph_strcmp(const cgraph_char_t *str1,
                            const cgraph_char_t *str2) {
  if (str1 == str2) {
    return CGRAPH_TRUE;
  }
  if ((NULL == str1) || (NULL == str2)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(0 == strcmp(str1, str2));
}

/**
 * @brief Compare two strings for equality ignoring character case.
 * @return CGRAPH_TRUE when the strings match case-insensitively.
 */
cgraph_bool_t cgraph_strcasecmp(const cgraph_char_t *str1,
                                const cgraph_char_t *str2) {
  cgraph_bool_t flag = CGRAPH_FALSE;
  if (str1 == str2) {
    flag = CGRAPH_TRUE;
  } else if ((NULL != str1) && (NULL != str2)) {
    const cgraph_char_t *_str1 = str1, *_str2 = str2;
    while (('\0' != *_str1) && ('\0' != *_str2) &&
           (tolower((unsigned char)*_str1) ==
            tolower((unsigned char)*_str2))) {
      _str1++;
      _str2++;
    }
    flag = CGRAPH_TEST(tolower((unsigned char)*_str1) ==
                       tolower((unsigned char)*_str2));
  }

  return flag;
}

/**
 * @brief Compare at most @p n characters of two strings for equality.
 * @return CGRAPH_TRUE when the compared prefixes match; a zero length is equal.
 */
cgraph_bool_t cgraph_strncmp(const cgraph_char_t *str1,
                             const cgraph_char_t *str2, const cgraph_size_t n) {
  if (str1 == str2) {
    return CGRAPH_TRUE;
  }
  if ((NULL == str1) || (NULL == str2) || (0 > n)) {
    return CGRAPH_FALSE;
  }

  return CGRAPH_TEST(0 == strncmp(str1, str2, (size_t)n));
}

/**
 * @brief Compare at most @p n characters case-insensitively.
 * @return CGRAPH_TRUE when the prefixes match ignoring case.
 */
cgraph_bool_t cgraph_strncasecmp(const cgraph_char_t *str1,
                                 const cgraph_char_t *str2,
                                 const cgraph_size_t n) {
  if (str1 == str2) {
    return CGRAPH_TRUE;
  }
  if ((NULL == str1) || (NULL == str2) || (0 > n)) {
    return CGRAPH_FALSE;
  }
  {
    cgraph_size_t len = n;
    while (0 < len) {
      const int c1 = tolower((unsigned char)*str1);
      const int c2 = tolower((unsigned char)*str2);
      if (c1 != c2) {
        return CGRAPH_FALSE;
      }
      if ('\0' == c1) {
        return CGRAPH_TRUE;
      }
      str1++;
      str2++;
      len--;
    }
  }

  return CGRAPH_TRUE;
}

/**
 * @brief Reverse a NUL-terminated string in place.
 * @return @p str.
 */
cgraph_char_t *cgraph_strrev(cgraph_char_t *str) {
  cgraph_char_t *_start = str, *_end = cgraph_strend(str);
  if (CGRAPH_ISNSTR(str)) {
    goto CERROR;
  }
  for (; _start < _end; _start++, _end--) {
    cgraph_char_t data = *_start;
    *_start = *_end;
    *_end = data;
  }

  return str;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "source string is empty");
#endif

  return str;
}

/**
 * @brief Reverse the first @p n characters of @p str in place.
 * @return @p str.
 */
cgraph_char_t *cgraph_strnrev(cgraph_char_t *str, const cgraph_size_t n) {
  cgraph_char_t *_start = str, *_end = str + n - 1;
  if (CGRAPH_ISNSTR(str) || (0 >= n)) {
    goto CERROR;
  }
  for (; _start < _end; _start++, _end--) {
    cgraph_char_t data = *_start;
    *_start = *_end;
    *_end = data;
  }

  return str;
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(str)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "seperator string is empty");
  }
  if (0 >= n) {
    cgraph_error_printfln(
        CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
        "string length %ld is smaller than or equal to zero error", n);
  }
#endif

  return str;
}

/**
 * @brief Split @p str into tokens delimited by @p sep using the standard
 *        strtok continuation state.
 * @return The next token, or @p str on invalid arguments.
 */
cgraph_char_t *cgraph_strtok(cgraph_char_t *str, const cgraph_char_t *sep) {
  if ((NULL == sep) || ('\0' == *sep) ||
      ((NULL != str) && (('\0' == *str) || (str == sep)))) {
    goto CERROR;
  }

  return strtok(str, sep);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(str)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (CGRAPH_ISNSTR(sep)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "seperator string is empty");
  }
  if (str == sep) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is equal to seperator string");
  }
#endif

  return str;
}

static cgraph_char_t *__cgraph_strntok_save__ = NULL;

/**
 * @brief Tokenize a string with each token limited to @p n characters.
 * @details Uses an internal continuation pointer when @p str is NULL.
 * @return The next token, or NULL when no token remains.
 */
cgraph_char_t *cgraph_strntok(cgraph_char_t *str, const cgraph_char_t *sep,
                              const cgraph_size_t n) {
  cgraph_char_t *s, *tok;
  cgraph_size_t len = 0;
  if ((NULL == sep) || ('\0' == *sep) || (0 >= n)) {
    return NULL;
  }
  s = (NULL != str) ? str : __cgraph_strntok_save__;
  if ((NULL == s) || ('\0' == *s)) {
    return NULL;
  }
  while (('\0' != *s) && (NULL != strchr(sep, *s))) {
    s++;
  }
  if ('\0' == *s) {
    __cgraph_strntok_save__ = s;
    return NULL;
  }
  tok = s;
  while ((len < n) && ('\0' != *s) && (NULL == strchr(sep, *s))) {
    s++;
    len++;
  }
  if ('\0' != *s) {
    *s = '\0';
    __cgraph_strntok_save__ = s + 1;
  } else {
    __cgraph_strntok_save__ = s;
  }

  return tok;
}

/**
 * @brief Reentrant tokenizer storing continuation state in @p cbuf.
 * @details Pass @p str on the first call and NULL on subsequent calls.
 * @return The next token, or NULL when no token remains.
 */
cgraph_char_t *cgraph_strstok(cgraph_char_t *str, const cgraph_char_t *sep,
                              cgraph_char_t **cbuf) {
  cgraph_char_t *s, *tok, *p;
  if ((NULL == sep) || ('\0' == *sep) || (NULL == cbuf)) {
    return NULL;
  }
  s = (NULL != str) ? str : *cbuf;
  if ((NULL == s) || ('\0' == *s)) {
    return NULL;
  }
  while (('\0' != *s) && (NULL != strchr(sep, *s))) {
    s++;
  }
  if ('\0' == *s) {
    *cbuf = s;
    return NULL;
  }
  tok = s;
  p = strpbrk(tok, sep);
  if (NULL != p) {
    *p = '\0';
    *cbuf = p + 1;
  } else {
    *cbuf = tok + strlen(tok);
  }

  return tok;
}

/**
 * @brief Find the first occurrence of @p ch in @p str.
 * @return A pointer to the match, or NULL when absent or @p str is empty.
 */
cgraph_char_t *cgraph_strchr(const cgraph_char_t *str, cgraph_int_t ch) {
  if (CGRAPH_ISNSTR(str)) {
    goto CERROR;
  }

  return (cgraph_char_t *)strchr(str, ch);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "source string is empty");
#endif

  return NULL;
}

/**
 * @brief Find the first occurrence of @p ch within the first @p n characters.
 * @return A pointer to the match, or NULL when not found in the prefix.
 */
cgraph_char_t *cgraph_strnchr(const cgraph_char_t *str, cgraph_int_t ch,
                              const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_char_t *pstr;
  if (CGRAPH_ISNSTR(str) || (0 >= n) || (0 == target)) {
    return NULL;
  }
  pstr = (cgraph_char_t *)strchr(str, target);
  if ((NULL != pstr) && ((cgraph_size_t)(pstr - str) < n)) {
    return pstr;
  }

  return NULL;
}

/**
 * @brief Find the @p n-th occurrence of @p ch in @p str.
 * @return A pointer to the occurrence, or NULL when fewer than @p n exist.
 */
cgraph_char_t *cgraph_strchrn(const cgraph_char_t *str, cgraph_int_t ch,
                              const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_char_t *pstr;
  cgraph_size_t cnt = n;
  if (CGRAPH_ISNSTR(str) || (0 >= n) || (0 == target)) {
    return NULL;
  }
  pstr = (cgraph_char_t *)strchr(str, target);
  while ((NULL != pstr) && (1 < cnt)) {
    pstr = (cgraph_char_t *)strchr(pstr + 1, target);
    cnt--;
  }

  return pstr;
}

/**
 * @brief Find the last occurrence of @p ch in @p str.
 * @return A pointer to the match, or NULL when absent or @p str is empty.
 */
cgraph_char_t *cgraph_strrchr(const cgraph_char_t *str, cgraph_int_t ch) {
  if (CGRAPH_ISNSTR(str)) {
    goto CERROR;
  }

  return (cgraph_char_t *)strrchr(str, ch);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "source string is empty");
#endif

  return NULL;
}

/**
 * @brief Find the last occurrence of @p ch within the first @p n characters.
 * @return A pointer to the match, or NULL when not found in the prefix.
 */
cgraph_char_t *cgraph_strnrchr(const cgraph_char_t *str, cgraph_int_t ch,
                               const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_size_t len = 0;
  if (CGRAPH_ISNSTR(str) || (0 >= n) || (0 == target)) {
    return NULL;
  }
  while ((len < n) && ('\0' != str[len])) {
    len++;
  }
  if (0 == len) {
    return NULL;
  }

  return (cgraph_char_t *)cgraph_memrchr(str, target, len);
}

/**
 * @brief Find the @p n-th occurrence of @p ch from the end of @p str.
 * @return A pointer to the occurrence, or NULL when fewer than @p n exist.
 */
cgraph_char_t *cgraph_strrchrn(const cgraph_char_t *str, cgraph_int_t ch,
                               const cgraph_size_t n) {
  const int target = (int)(cgraph_uint8_t)ch;
  cgraph_size_t len, i, cnt = 0;
  if (CGRAPH_ISNSTR(str) || (0 >= n) || (0 == target)) {
    return NULL;
  }
  len = strlen(str);
  for (i = len; 0 < i; i--) {
    if (target == (int)(cgraph_uint8_t)str[i - 1]) {
      cnt++;
      if (cnt == n) {
        return (cgraph_char_t *)(str + i - 1);
      }
    }
  }

  return NULL;
}

/**
 * @brief Find the first occurrence of substring @p dest in @p src.
 * @return A pointer to the substring, or NULL when absent.
 */
cgraph_char_t *cgraph_strstr(const cgraph_char_t *src, cgraph_char_t *dest) {
  if (CGRAPH_ISNSTR2V(src, dest)) {
    goto CERROR;
  }

  return (cgraph_char_t *)strstr(src, dest);
  /* errors output for debugging */
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNSTR(dest)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "destination string is empty");
  }
  if (CGRAPH_ISNSTR(src)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is empty");
  }
  if (dest == src) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "source string is equal to destination string");
  }
#endif

  return NULL;
}

/**
 * @brief Find @p dest in the first @p n bytes of @p src.
 * @return A pointer to the match ending within the first @p n bytes, or NULL.
 */
cgraph_char_t *cgraph_strnstr(const cgraph_char_t *src, cgraph_char_t *dest,
                              const cgraph_size_t n) {
  cgraph_size_t i, dlen;
  if (CGRAPH_ISNSTR2V(src, dest) || (0 >= n)) {
    return NULL;
  }
  dlen = strlen(dest);
  for (i = 0; (i < n) && ('\0' != src[i]); i++) {
    if ((i + dlen) > (cgraph_size_t)n) {
      break;
    }
    if (0 == strncmp(src + i, dest, (size_t)dlen)) {
      return (cgraph_char_t *)(src + i);
    }
  }

  return NULL;
}

/**
 * @brief Find the @p n-th occurrence of @p dest in @p src.
 * @return A pointer to the occurrence, or NULL when fewer than @p n exist.
 */
cgraph_char_t *cgraph_strstrn(const cgraph_char_t *src, cgraph_char_t *dest,
                              const cgraph_size_t n) {
  cgraph_char_t *p;
  cgraph_size_t i;
  if (CGRAPH_ISNSTR2V(src, dest) || (0 >= n)) {
    return NULL;
  }
  p = (cgraph_char_t *)src;
  for (i = 0; i < n; i++) {
    p = (cgraph_char_t *)strstr(p, dest);
    if (NULL == p) {
      return NULL;
    }
    if ((i + 1) < n) {
      p++;
    }
  }

  return p;
}

/**
 * @brief Scan @p buf up to @p size bytes for @p ch and return the preceding
 *        character position.
 * @param[out] pos Optional index of the returned character.
 * @return A pointer into @p buf; returns @p buf when @p size is not positive.
 */
cgraph_char_t *cgraph_bufend(const cgraph_char_t *buf, const cgraph_char_t ch,
                             const cgraph_size_t size, cgraph_size_t *pos) {
  cgraph_char_t *pbuf = (cgraph_char_t *)buf;
  cgraph_size_t i = 0, size_1;
  if (NULL == buf) {
    if (NULL != pos) {
      *pos = 0;
    }
    return pbuf;
  }
  if (0 >= size) {
    if (NULL != pos) {
      *pos = 0;
    }
    return pbuf;
  }
  size_1 = size - 1;
  for (; (i < size_1) && (ch != *pbuf); pbuf++, i++) {
  }
  if ((0 < i) && (ch == *pbuf)) {
    pbuf -= 1;
    i -= 1;
  }
  if (NULL == pos) {
    return pbuf;
  }
  *pos = i;

  return pbuf;
}

/**
 * @brief Scan backward from @p pos while bytes equal @p ch.
 * @param[out] npos Optional resulting position.
 * @return A pointer to the first non-matching position or @p buf.
 */
cgraph_char_t *cgraph_bufendswith(const cgraph_char_t *buf,
                                  const cgraph_char_t ch,
                                  const cgraph_size_t pos,
                                  cgraph_size_t *npos) {
  cgraph_char_t *pbuf = (cgraph_char_t *)buf + pos;
  cgraph_size_t cpos = pos;
  if ((NULL == buf) || (0 >= pos)) {
    if (NULL != npos) {
      *npos = 0;
    }
    return (cgraph_char_t *)buf;
  }
  while ((0 < cpos) && (ch == *pbuf)) {
    pbuf--;
    cpos--;
  }
  if (ch == *pbuf) {
    cpos = 0;
  }
  if (NULL == npos) {
    return pbuf;
  }
  *npos = cpos;

  return pbuf;
}
