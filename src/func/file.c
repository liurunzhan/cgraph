/**
 * SECTION: file
 * @short_description: file handle functions
 * @title: file
 */

#include "cgraph_error.h"
#include "cgraph_math.h"
#include "cgraph_memory.h"

#include "cgraph_file.h"

#include <stdlib.h>

#if (__PLAT_ENDL_TYPE == __PLAT_ENDL_UNIX) ||                                   \
    (__PLAT_ENDL_TYPE == __PLAT_ENDL_MACOS)
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#define access access
#elif (__PLAT_ENDL_TYPE == __PLAT_ENDL_WIN)
#include <io.h>
#include <sys/stat.h>
#include <windows.h>
#define access _access
#endif

#ifndef F_OK
#define F_OK 0
#endif

/**
 * @brief Check whether a string is a valid path
 */
cgraph_bool_t cgraph_file_ispath(const cgraph_char_t *path) {
  cgraph_bool_t res = CGRAPH_FALSE;
#ifdef access
  if (CGRAPH_ISNSTR(path)) {
    return res;
  }
  res = CGRAPH_TEST(0 == access(path, F_OK));
#endif

  return res;
}

/**
 * @brief Check whether a path refers to an existing regular file
 */
cgraph_bool_t cgraph_file_isfile(const cgraph_char_t *path) {
  cgraph_bool_t res = CGRAPH_FALSE;
#ifdef access
  struct stat st;
  if (CGRAPH_ISNSTR(path)) {
    return res;
  }
  res = CGRAPH_TEST((0 == stat(path, &st)) && S_ISREG(st.st_mode));
#endif

  return res;
}

/**
 * @brief Check whether a path refers to a readable file
 */
cgraph_bool_t cgraph_file_isrfile(const cgraph_char_t *path) {
  cgraph_bool_t res = CGRAPH_FALSE;
  FILE *fp = NULL;
  if (CGRAPH_ISNSTR(path)) {
    return res;
  }
  fp = fopen(path, "r");
  if (!CGRAPH_ISFILE(fp)) {
    return res;
  }
  res = CGRAPH_TRUE;
  fclose(fp);

  return res;
}

/**
 * @brief Check whether a path refers to a directory
 */
cgraph_bool_t cgraph_file_isdir(const cgraph_char_t *path) {
  cgraph_bool_t res = CGRAPH_FALSE;
#ifdef access
  struct stat st;
  if (CGRAPH_ISNSTR(path)) {
    return res;
  }
  res = CGRAPH_TEST((0 == stat(path, &st)) && S_ISDIR(st.st_mode));
#endif

  return res;
}

/**
 * @brief Check whether a path ends with the given suffix
 */
cgraph_bool_t cgraph_file_issuffix(const cgraph_char_t *path,
                                   const cgraph_char_t *suffix) {
  cgraph_bool_t res = CGRAPH_FALSE;
  cgraph_size_t path_len = 0, suffix_len = 0, i;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNSTR(suffix)) {
    return res;
  }
  while ('\0' != path[path_len]) {
    path_len++;
  }
  while ('\0' != suffix[suffix_len]) {
    suffix_len++;
  }
  if ((0 >= suffix_len) || (suffix_len > path_len)) {
    return res;
  }
  for (res = CGRAPH_TRUE, i = 0; i < suffix_len; i++) {
    if (path[path_len - suffix_len + i] != suffix[i]) {
      res = CGRAPH_FALSE;
      break;
    }
  }
  if ((CGRAPH_TRUE != res) || ('.' == suffix[0]) ||
      (suffix_len >= path_len) ||
      ('.' == path[path_len - suffix_len - 1])) {
    return res;
  }
  res = CGRAPH_FALSE;

  return res;
}

/**
 * @brief Check whether a path starts with the given prefix
 */
cgraph_bool_t cgraph_file_startswith(const cgraph_char_t *path,
                                     const cgraph_char_t *prefix) {
  cgraph_bool_t res = CGRAPH_FALSE;
  cgraph_char_t *ppath = (cgraph_char_t *)path,
                *pprefix = (cgraph_char_t *)prefix;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNSTR(prefix)) {
    return res;
  }
  for (res = CGRAPH_TRUE; ('\0' != *ppath) && ('\0' != *pprefix);
       ppath++, pprefix++) {
    if (*ppath != *pprefix) {
      res = CGRAPH_FALSE;
      break;
    }
  }
  if (!((CGRAPH_TRUE == res) && ('\0' == *ppath))) {
    return res;
  }
  res = CGRAPH_FALSE;

  return res;
}

/**
 * @brief Check whether a path ends with the given suffix
 */
cgraph_bool_t cgraph_file_endswith(const cgraph_char_t *path,
                                   const cgraph_char_t *suffix) {
  cgraph_bool_t res = CGRAPH_FALSE;
  cgraph_char_t *ppath = (cgraph_char_t *)path,
                *psuffix = (cgraph_char_t *)suffix;
  cgraph_size_t path_len = 0, suffix_len = 0;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNSTR(suffix)) {
    return res;
  }
  for (; '\0' != ppath[path_len]; path_len++) {
  }
  for (; '\0' != psuffix[suffix_len]; suffix_len++) {
  }
  if (path_len < suffix_len) {
    return res;
  }
  ppath += (path_len - suffix_len);
  for (res = CGRAPH_TRUE, path_len = 0; path_len < suffix_len; path_len++) {
    if (ppath[path_len] != psuffix[path_len]) {
      res = CGRAPH_FALSE;
      break;
    }
  }

  return res;
}

/**
 * @brief Extract the directory prefix of a path
 */
cgraph_char_t *cgraph_file_path(cgraph_char_t *buffer, const cgraph_size_t size,
                                const cgraph_char_t *path) {
  cgraph_size_t _size = size - 1;
  cgraph_size_t i = 0, split_pos = -1;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNBUF(buffer, _size)) {
    return buffer;
  }
  for (; '\0' != path[i]; i++) {
    if (('/' == path[i]) || ('\\' == path[i]) || (__PLAT_PSEP_C == path[i])) {
      split_pos = i;
    }
  }
  if (0 <= split_pos) {
    cgraph_size_t len = (0 < split_pos) ? split_pos : 1;
    for (i = 0; (i < len) && (i < _size); i++) {
      buffer[i] = path[i];
    }
    buffer[i] = '\0';
  } else {
    for (i = 0; ('\0' != path[i]) && (i < _size); i++) {
      buffer[i] = path[i];
    }
    buffer[i] = '\0';
  }

  return buffer;
}

/**
 * @brief Extract the file name component of a path
 */
cgraph_char_t *cgraph_file_name(cgraph_char_t *buffer, const cgraph_size_t size,
                                const cgraph_char_t *path) {
  cgraph_size_t _size = size - 1;
  cgraph_size_t i = 0, start = 0;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNBUF(buffer, _size)) {
    return buffer;
  }
  for (; '\0' != path[i]; i++) {
    if (('/' == path[i]) || ('\\' == path[i]) || (__PLAT_PSEP_C == path[i])) {
      start = i + 1;
    }
  }
  for (i = 0; ('\0' != path[start + i]) && (i < _size); i++) {
    buffer[i] = path[start + i];
  }
  if ('\0' == path[start + i]) {
    buffer[i] = '\0';
  } else {
    buffer[0] = '\0';
  }

  return buffer;
}

/**
 * @brief Extract the suffix, including the last dot, from a path
 */
cgraph_char_t *cgraph_file_suffix(cgraph_char_t *buffer,
                                  const cgraph_size_t size,
                                  const cgraph_char_t *path) {
  cgraph_size_t _size = size - 1;
  cgraph_size_t i = 0, split_pos = -1;
  if (CGRAPH_ISNSTR(path) || CGRAPH_ISNBUF(buffer, _size)) {
    return buffer;
  }
  for (; '\0' != path[i]; i++) {
    if (('/' == path[i]) || ('\\' == path[i]) || (__PLAT_PSEP_C == path[i])) {
      split_pos = -1;
    } else if ('.' == path[i]) {
      split_pos = i;
    }
  }
  if (0 <= split_pos) {
    cgraph_char_t *ppath = (cgraph_char_t *)&(path[split_pos]);
    for (i = 0; ('\0' != ppath[i]) && (i < _size); i++) {
      buffer[i] = ppath[i];
    }
    if ('\0' == ppath[i]) {
      buffer[i] = '\0';
    } else {
      buffer[0] = '\0';
    }
  } else {
    buffer[0] = '\0';
  }

  return buffer;
}

/**
 * @brief Join variadic path components into one buffer
 */
cgraph_char_t *cgraph_file_joinpath(cgraph_char_t *root,
                                    const cgraph_size_t size, ...) {
  va_list args;
  const cgraph_size_t size_1 = size - 1;
  cgraph_size_t i = 0;
  cgraph_char_t *path = NULL;
  if ((NULL == root) || (0 >= size_1)) {
    goto CERROR;
  }
  while (('\0' != root[i]) && (i < size_1)) {
    i++;
  }
  while ((0 < i) && (('/' == root[i - 1]) || ('\\' == root[i - 1]) ||
                     (__PLAT_PSEP_C == root[i - 1]))) {
    i--;
  }
  va_start(args, size);
  while ((NULL != (path = va_arg(args, cgraph_char_t *))) && ('\0' != *path)) {
    if ((0 < i) && (i < size_1)) {
      root[i++] = __PLAT_PSEP_C;
    }
    for (; ('\0' != *path) && (i < size_1); path++, i++) {
      root[i] = *path;
    }
  }
  va_end(args);
  root[i] = '\0';

  return root;
CERROR:

  return root;
}

/**
 * @brief List the entries of a directory
 */
cgraph_char_t **cgraph_file_walk(const cgraph_char_t *path) {
  cgraph_char_t **ext = NULL;
#ifdef access
#if __PLAT_ENDL_TYPE == __PLAT_ENDL_UNIX
  DIR *dptr;
  struct dirent *eptr;
  cgraph_size_t cnt = 0, idx = 0;
  if (NULL == (dptr = opendir(path))) {
    fprintf(stderr, "read directory %s error!\n", path);
    exit(-1);
  }
  while (NULL != (eptr = readdir(dptr))) {
    cnt += 1;
  }
  rewinddir(dptr);
  ext = (cgraph_char_t **)cgraph_calloc(sizeof(cgraph_char_t *) * (cnt + 1));
  while ((NULL != ext) && (NULL != (eptr = readdir(dptr)))) {
    ext[idx] = (cgraph_char_t *)cgraph_calloc(
        (cgraph_size_t)(cgraph_strlen(eptr->d_name) + 1));
    if (NULL != ext[idx]) {
      cgraph_strcpy(ext[idx], eptr->d_name);
      idx += 1;
    }
  }
  closedir(dptr);
#else
  DWORD dwSize = MAX_PATH;
  char szLogicalDrives[MAX_PATH] = {'\0'};
  DWORD dwResult;
  char *szSingleDrive;
  if ((0 != strcmp(path, "/")) && (0 != strcmp(path, "\\"))) {
    return ext;
  }
  dwResult = GetLogicalDriveStringsA(dwSize, szLogicalDrives);
  if ((dwResult <= 0) || (dwResult > MAX_PATH)) {
    return ext;
  }
  szSingleDrive = szLogicalDrives;
  while (*szSingleDrive) {
    szSingleDrive += strlen(szSingleDrive) + 1;
  }
#endif
#endif

  return ext;
}

#ifdef __NO_VSNPRINTF
#undef __NO_VSNPRINTF
#endif

#if defined(fprintf)
#undef fprintf
#endif

#if defined(vfprintf)
#undef vfprintf
#endif

#if defined(vsprintf)
#undef vsprintf
#endif

#if defined(vsnprintf)
#undef vsnprintf
#endif

/** vsnprintf function or macro function */
#if __STDC_VERSION__ >= 199901L
#define fprintf fprintf
#define vfprintf vfprintf
#define vsprintf vsprintf
#define vsnprintf vsnprintf
#else
#define __NO_VSNPRINTF
#if defined(__GNUC_MTSTDC)
#define fprintf __EXTENSION__ fprintf
#define vfprintf __EXTENSION__ vfprintf
#define vsprintf __EXTENSION__ vsprintf
#define vsnprintf __EXTENSION__ vsprintf
#elif defined(_MSC_VER)
#undef __NO_VSNPRINTF
#define fprintf fprintf
#define vfprintf vfprintf
#define vsprintf _vsprintf
#define vsnprintf _vsnprintf
#else
#define fprintf fprintf
#define vfprintf vfprintf
#define vsprintf vsprintf
#define vsnprintf vsprintf
#endif
#endif

/** output functions */
cgraph_size_t cgraph_file_fputs(const cgraph_char_t *cbuf,
                                const cgraph_size_t size, FILE *fp) {
  if (CGRAPH_ISNFILE(fp) || (NULL == cbuf)) {
    goto CERROR;
  }

  return (0 < size) ? (cgraph_size_t)fwrite(cbuf, 1, size, fp)
                    : (cgraph_size_t)fputs(cbuf, fp);
CERROR:
#ifdef DEBUG
  if (NULL == cbuf) {
  }
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
#endif

  return 0;
}

/**
 * @brief Write a buffer to a file stream in reverse order
 */
cgraph_size_t cgraph_file_frputs(const cgraph_char_t *cbuf,
                                 const cgraph_size_t size, FILE *fp) {
  cgraph_char_t *data = NULL;
  if (CGRAPH_ISNBUF(cbuf, size)) {
    goto CERROR;
  }
  for (data = (cgraph_char_t *)CGRAPH_VARADDR(cbuf[size - 1]); cbuf <= data;
       data--) {
    fputc(*data, fp);
  }

  return size;
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
#endif

  return 0;
}

/**
 * @brief Append a platform line ending to a buffer at position pos
 */
__INLINE__ cgraph_size_t cgraph_file_sprintln(cgraph_char_t *cbuf,
                                              const cgraph_size_t size,
                                              const cgraph_size_t pos) {
  if ((NULL == cbuf) || ((pos + __PLAT_ENDL_SIZE) >= size)) {
    return __PLAT_ENDL_SIZE;
  }
  cbuf += pos;
#if __PLAT_ENDL_TYPE == __PLAT_ENDL_WIN
  *(cbuf++) = __PLAT_ENDL_C0;
  *(cbuf++) = __PLAT_ENDL_C1;
#else
  *(cbuf++) = __PLAT_ENDL_C;
#endif

  return __PLAT_ENDL_SIZE;
}

/**
 * @brief Write the platform line ending to a file stream
 */
__INLINE__ cgraph_size_t cgraph_file_fprintln(FILE *fp) {
  return fputs(__PLAT_ENDL, fp);
}

/**
 * @brief Write the platform line ending to standard output
 */
cgraph_size_t cgraph_file_println(void) { return cgraph_file_fprintln(stdout); }

/**
 * @brief Format a variadic argument list to a file stream
 */
cgraph_size_t cgraph_file_vfprintf(FILE *fp, const cgraph_char_t *format,
                                   va_list args) {
  return vfprintf(fp, format, args);
}

/**
 * @brief Format variadic arguments to a file stream
 */
cgraph_size_t cgraph_file_fprintf(FILE *fp, const cgraph_char_t *format, ...) {
  cgraph_size_t _size = 0;
  va_list args;
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  va_start(args, format);
  _size = vfprintf(fp, format, args);
  va_end(args);

  return _size;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif

  return 0;
}

/**
 * @brief Format variadic arguments to standard output
 */
cgraph_size_t cgraph_file_printf(const cgraph_char_t *format, ...) {
  cgraph_size_t _size = 0;
  va_list args;
  va_start(args, format);
  _size = vfprintf(stdout, format, args);
  va_end(args);

  return _size;
}

/**
 * @brief Format a message and write it with a newline to a file stream
 */
cgraph_size_t cgraph_file_fprintfln(FILE *fp, const cgraph_char_t *format,
                                    ...) {
  cgraph_size_t _size = 0;
  va_list args;
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  va_start(args, format);
  _size = vfprintf(fp, format, args);
  va_end(args);
  _size += cgraph_file_fprintln(fp);

  return _size;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif

  return 0;
}

/**
 * @brief Format a message and write it with a newline to standard output
 */
cgraph_size_t cgraph_file_printfln(const cgraph_char_t *format, ...) {
  cgraph_size_t _size = 0;
  va_list args;
  va_start(args, format);
  _size = vfprintf(stdout, format, args);
  va_end(args);
  _size += cgraph_file_fprintln(stdout);

  return _size;
}

/**
 * @brief Format a variadic argument list into a bounded buffer
 */
cgraph_size_t cgraph_file_vsnprintf(cgraph_char_t *cbuf,
                                    const cgraph_size_t size,
                                    const cgraph_char_t *format, va_list args) {
  if (CGRAPH_ISNBUF(cbuf, size) || (NULL == format)) {
    goto CERROR;
  }

#ifndef __NO_VSNPRINTF
  return (cgraph_size_t)vsnprintf(cbuf, size, format, args);
#else
  if (BUFSIZ >= size) {
    goto CERROR;
  }
  return (cgraph_size_t)vsprintf(cbuf, format, args);
#endif
CERROR:
#if defined(DEBUG) && defined(__NO_VSNPRINTF)
  fprintf(stderr,
          "cbuf size %ld is bigger than default size %d for vsnprintf "
          "undefined!\n",
          size, BUFSIZ);
#endif

  return 0;
}

/**
 * @brief Format variadic arguments into a bounded buffer
 */
cgraph_size_t cgraph_file_snprintf(cgraph_char_t *cbuf,
                                   const cgraph_size_t size,
                                   const cgraph_char_t *format, ...) {
  cgraph_size_t _size = 0;
  va_list args;
  if (CGRAPH_ISNBUF(cbuf, size)) {
    goto CERROR;
  }
  va_start(args, format);
  _size = cgraph_file_vsnprintf(cbuf, size, format, args);
  va_end(args);

  return _size;
CERROR:
#ifdef DEBUG
  if ((NULL == cbuf) || (0 >= size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
#endif

  return 0;
}

/**
 * @brief Format into a bounded buffer and write the result to a file stream
 */
extern cgraph_size_t cgraph_file_fsnprintf(FILE *fp, cgraph_char_t *cbuf,
                                           const cgraph_size_t size,
                                           const cgraph_char_t *format, ...) {
  cgraph_size_t _size = 0;
  cgraph_size_t _wsize = 0;
  va_list args;
  if (CGRAPH_ISNBUF(cbuf, size)) {
    goto CERROR;
  }
  va_start(args, format);
  _size = cgraph_file_vsnprintf(cbuf, size, format, args);
  va_end(args);
  _wsize = ((_size < size) ? _size : (size - 1));
  _wsize = (0 < _wsize) ? _wsize : 0;
  cgraph_file_fputs(cbuf, _wsize, fp);

  return _size;
CERROR:
#ifdef DEBUG
  if ((NULL == cbuf) || (0 >= size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
  if (0 >= size) {
  }
#endif

  return 0;
}

/**
 * @brief Flush buffered data of a file stream
 */
cgraph_size_t cgraph_file_fflush(FILE *fp) {
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }

  return fflush(fp);
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif

  return 0;
}

/**
 * @brief Open a file with the given mode
 */
FILE *cgraph_file_fopen(cgraph_char_t *file, cgraph_char_t *mode) {
  FILE *fp = fopen(file, mode);
  if (NULL == fp) {
    goto CERROR;
  }

  return fp;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "%s in style %s is opened error", file, mode);
#endif

  return NULL;
}

/**
 * @brief Close a file stream
 */
cgraph_bool_t cgraph_file_fclose(FILE *fp) {
  if (NULL == fp) {
    goto CERROR;
  }

  return CGRAPH_TEST(0 == fclose(fp));
CERROR:
  if (NULL != fp) {
    clearerr(fp);
  }
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error before closed");
#endif

  return CGRAPH_FALSE;
}

/**
 * @brief Read one line from a file stream into a buffer
 */
cgraph_size_t cgraph_file_fgets(cgraph_char_t *cbuf, const cgraph_size_t size,
                                FILE *fp) {
  cgraph_size_t len = 0, _size = size - 1;
  int ch;
  if (CGRAPH_ISNBUF(cbuf, _size) || CGRAPH_ISNFILE(fp)) {
    return len;
  }
  while (len < _size) {
    ch = fgetc(fp);
    if (EOF == ch) {
      break;
    }
    if ('\r' == ch) {
      ch = fgetc(fp);
      if ((EOF != ch) && ('\n' != ch)) {
        ungetc(ch, fp);
      }
      break;
    }
    if ('\n' == ch) {
      break;
    }
    cbuf[len++] = (cgraph_char_t)ch;
  }
  cbuf[len] = '\0';

  return len;
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
  if (CGRAPH_ISNBUF(cbuf, size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
#endif

  return 0;
}

/**
 * @brief Read text from a file stream into a buffer
 */
cgraph_size_t cgraph_file_fread(cgraph_char_t *cbuf, const cgraph_size_t size,
                                FILE *fp) {
  cgraph_size_t len = 0;
  if (CGRAPH_ISNBUF(cbuf, size) || CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  len = (cgraph_size_t)fread(cbuf, 1, size - 1, fp);
  cbuf[len] = '\0';

  return len;
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
  if (CGRAPH_ISNBUF(cbuf, size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
#endif

  return 0;
}

/**
 * @brief Read the first line of a file without changing its position
 */
cgraph_size_t cgraph_file_header(cgraph_char_t *cbuf, const cgraph_size_t size,
                                 FILE *fp) {
  cgraph_size_t len = 0;
  fpos_t fp_init;
  if (CGRAPH_ISNBUF(cbuf, size)) {
    goto CERROR;
  }
  fgetpos(fp, &fp_init);
  rewind(fp);
  len = cgraph_file_fgets(cbuf, size, fp);
  fsetpos(fp, &fp_init);

  return len;
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
  if (CGRAPH_ISNBUF(cbuf, size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
#endif
  return 0;
}

/**
 * @brief Read the specified row from a file stream
 */
cgraph_size_t cgraph_file_row(cgraph_char_t *cbuf, const cgraph_size_t size,
                              const cgraph_size_t row, FILE *fp) {
  cgraph_size_t len = 0;
  if (CGRAPH_ISNFILE(fp) || CGRAPH_ISNBUF(cbuf, size) || (0 >= row)) {
    goto CERROR;
  }
  CGRAPH_LOOP(i, 0, row)
  len = cgraph_file_fgets(cbuf, size, fp);
  if (len <= 0) {
    break;
  }
  CGRAPH_LOOP_END

  return len;
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
  if (CGRAPH_ISNBUF(cbuf, size)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file cbuf is empty");
  }
  if (0 >= row) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "row number %ld is smaller than or equal to zero",
                          row);
  }
#endif

  return 0;
}

/**
 * @brief Count the lines of a file stream without changing its position
 */
cgraph_size_t cgraph_file_rows(FILE *fp) {
  cgraph_size_t rows = 0;
  fpos_t fp_init;
  int ch, next;
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  fgetpos(fp, &fp_init);
  while (EOF != (ch = fgetc(fp))) {
    if ('\n' == ch) {
      rows += 1;
    } else if ('\r' == ch) {
      next = fgetc(fp);
      if ((EOF != next) && ('\n' != next)) {
        ungetc(next, fp);
      }
      rows += 1;
    }
  }
  fsetpos(fp, &fp_init);

  return rows;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif

  return 0;
}

/**
 * @brief Count the columns of the first row using the given separators
 */
cgraph_size_t cgraph_file_columns(cgraph_char_t *cbuf, const cgraph_size_t size,
                                  cgraph_char_t *sep, FILE *fp) {
  cgraph_size_t columns = 0;
  char *cstr = NULL;
  if (CGRAPH_ISNSTR(sep)) {
    goto CERROR;
  }
  cgraph_file_header(cbuf, size, fp);
  cstr = cgraph_strtok(cbuf, sep);
  while (NULL != cstr) {
    columns += 1;
    cstr = cgraph_strtok(NULL, sep);
  }

  return columns;
CERROR:
#ifdef DEBUG
  if (CGRAPH_ISNFILE(fp)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "file handle is error");
  }
  if (CGRAPH_ISNSTR(sep)) {
    cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                          "line seperator is error");
  }
#endif

  return 0;
}

/**
 * @brief Return the file size in bytes as a 32-bit integer
 */
cgraph_int32_t cgraph_file_size32(FILE *fp) {
  cgraph_int32_t len = 0;
  fpos_t pos_init;
  long end = 0;
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  fgetpos(fp, &pos_init);
  fseek(fp, 0, SEEK_END);
  end = ftell(fp);
  fsetpos(fp, &pos_init);
  len = (end < 0) ? 0 : (cgraph_int32_t)end;

  return len;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif

  return 0;
}

/**
 * @brief Return the file size in bytes as a 64-bit integer
 */
cgraph_int64_t cgraph_file_size64(FILE *fp) {
  cgraph_int64_t len = 0;
  fpos_t pos_init;
  if (CGRAPH_ISNFILE(fp)) {
    goto CERROR;
  }
  fgetpos(fp, &pos_init);
  fseek(fp, 0, SEEK_END);
#if defined(_WIN32) || defined(_WIN64)
  len = (cgraph_int64_t)_ftelli64(fp);
#else
  len = (cgraph_int64_t)ftell(fp);
#endif
  fsetpos(fp, &pos_init);
  len = (0 > len) ? 0 : len;

  return len;
CERROR:
#ifdef DEBUG
  cgraph_error_printfln(CGRAPH_ERROR_FUNCTION_STYLE_ENTRY, CGRAPH_LEVEL_ERROR,
                        "file handle is error");
#endif
  return 0;
}

static const cgraph_char_t *_platform = __PLAT_NAME;
static const cgraph_char_t *_path_split = __PLAT_PSEP;
static const cgraph_char_t *_line_end = __PLAT_ENDL;

/** judge platform information */
#if __PLAT_ENDIAN == __PLAT_ENDIAN_UE
static const union cgraph_endian_t {
  cgraph_uint32_t num;
  cgraph_uint8_t byte[4];
} cgraph_file_endian = {0x01};
#endif

/**
 * @brief Query the platform name, path separator, line ending, and endianness
 */
void cgraph_file_os(cgraph_char_t **os, cgraph_char_t **path_sep,
                    cgraph_char_t **line_end, cgraph_bool_t *cpu_isle) {
  if (NULL != os) {
    *os = (cgraph_char_t *)_platform;
  }
  if (NULL != path_sep) {
    *path_sep = (cgraph_char_t *)_path_split;
  }
  if (NULL != line_end) {
    *line_end = (cgraph_char_t *)_line_end;
  }
  if (NULL != cpu_isle) {
#if __PLAT_ENDIAN == __PLAT_ENDIAN_LE
    *cpu_isle = CGRAPH_FALSE;
#elif __PLAT_ENDIAN == __PLAT_ENDIAN_BE
    *cpu_isle = CGRAPH_TRUE;
#else
    *cpu_isle = cgraph_file_cpu_isle();
#endif
  }
}

/**
 * @brief Check whether the platform is Windows
 */
__INLINE__ cgraph_bool_t cgraph_file_iswin(void) {
  return CGRAPH_TEST(__PLAT_TYPE == CGRAPH_PLAT_WINDOWS);
}

/**
 * @brief Check whether the platform is Cygwin
 */
__INLINE__ cgraph_bool_t cgraph_file_iscygwin(void) {
  return CGRAPH_TEST(__PLAT_TYPE == CGRAPH_PLAT_CYGWIN);
}

/**
 * @brief Check whether the platform is Unix-like
 */
__INLINE__ cgraph_bool_t cgraph_file_isunix(void) {
  return CGRAPH_TEST(__PLAT_TYPE == CGRAPH_PLAT_UNIX);
}

/**
 * @brief Return the platform path separator string
 */
__INLINE__ const cgraph_char_t *cgraph_file_psplit(void) { return _path_split; }

/**
 * @brief Return the platform line-ending string
 */
__INLINE__ const cgraph_char_t *cgraph_file_lend(void) { return _line_end; }

/**
 * @brief Check whether the CPU uses little-endian byte order
 */
__INLINE__ cgraph_bool_t cgraph_file_cpu_isle(void) {
  return (cgraph_file_endian.byte[0] ? CGRAPH_TRUE : CGRAPH_FALSE);
}

#ifdef __NO_VSNPRINTF
#undef __NO_VSNPRINTF
#endif

#ifdef fprintf
#undef fprintf
#endif

#ifdef vfprintf
#undef vfprintf
#endif

#ifdef vsprintf
#undef vsprintf
#endif

#ifdef vsnprintf
#undef vsnprintf
#endif
