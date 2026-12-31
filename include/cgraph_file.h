/**
 * @file cgraph_file.h
 * @brief the apis of file functions
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_FILE_H__
#define __CGRAPH_FILE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cgraph_config.h"

#define CGRAPH_FILE_CBUF_SIZE CGRAPH_CBUF_SIZE5

/**
 * @brief Check whether a string is a valid path
 */
extern cgraph_bool_t cgraph_file_ispath(const cgraph_char_t *path);
/**
 * @brief Check whether a path refers to an existing regular file
 */
extern cgraph_bool_t cgraph_file_isfile(const cgraph_char_t *path);
/**
 * @brief Check whether a path refers to a readable file
 */
extern cgraph_bool_t cgraph_file_isrfile(const cgraph_char_t *path);
/**
 * @brief Check whether a path refers to a directory
 */
extern cgraph_bool_t cgraph_file_isdir(const cgraph_char_t *path);
/**
 * @brief Check whether a path ends with the given suffix
 */
extern cgraph_bool_t cgraph_file_issuffix(const cgraph_char_t *path,
                                          const cgraph_char_t *suffix);
/**
 * @brief Check whether a path starts with the given prefix
 */
extern cgraph_bool_t cgraph_file_startswith(const cgraph_char_t *path,
                                            const cgraph_char_t *prefix);
/**
 * @brief Check whether a path ends with the given suffix
 */
extern cgraph_bool_t cgraph_file_endswith(const cgraph_char_t *path,
                                          const cgraph_char_t *suffix);

/**
 * @brief Extract the directory prefix of a path
 */
extern cgraph_char_t *cgraph_file_path(cgraph_char_t *buffer,
                                       const cgraph_size_t size,
                                       const cgraph_char_t *path);
/**
 * @brief Extract the file name component of a path
 */
extern cgraph_char_t *cgraph_file_name(cgraph_char_t *buffer,
                                       const cgraph_size_t size,
                                       const cgraph_char_t *path);
/**
 * @brief Extract the suffix, including the last dot, from a path
 */
extern cgraph_char_t *cgraph_file_suffix(cgraph_char_t *buffer,
                                         const cgraph_size_t size,
                                         const cgraph_char_t *path);

/** callers should end the arguments with an empty string "" or NULL */
extern cgraph_char_t *cgraph_file_joinpath(cgraph_char_t *root,
                                           const cgraph_size_t size, ...);

/**
 * @brief Write a string or buffer to a file stream
 */
extern cgraph_size_t cgraph_file_fputs(const cgraph_char_t *cbuf,
                                       const cgraph_size_t size, FILE *fp);
/**
 * @brief Write a buffer to a file stream in reverse order
 */
extern cgraph_size_t cgraph_file_frputs(const cgraph_char_t *cbuf,
                                        const cgraph_size_t size, FILE *fp);
/**
 * @brief Append a platform line ending to a buffer at position pos
 */
extern cgraph_size_t cgraph_file_sprintln(cgraph_char_t *cbuf,
                                          const cgraph_size_t size,
                                          const cgraph_size_t pos);
/**
 * @brief Write the platform line ending to a file stream
 */
extern cgraph_size_t cgraph_file_fprintln(FILE *fp);
/**
 * @brief Write the platform line ending to standard output
 */
extern cgraph_size_t cgraph_file_println(void);
/**
 * @brief Format a variadic argument list to a file stream
 */
extern cgraph_size_t cgraph_file_vfprintf(FILE *fp, const cgraph_char_t *format,
                                          va_list args);
/**
 * @brief Format variadic arguments to a file stream
 */
extern cgraph_size_t cgraph_file_fprintf(FILE *fp, const cgraph_char_t *format,
                                         ...);
/**
 * @brief Format variadic arguments to standard output
 */
extern cgraph_size_t cgraph_file_printf(const cgraph_char_t *format, ...);
/**
 * @brief Format a message and write it with a newline to a file stream
 */
extern cgraph_size_t cgraph_file_fprintfln(FILE *fp,
                                           const cgraph_char_t *format, ...);
/**
 * @brief Format a message and write it with a newline to standard output
 */
extern cgraph_size_t cgraph_file_printfln(const cgraph_char_t *format, ...);
/**
 * @brief Format a variadic argument list into a bounded buffer
 */
extern cgraph_size_t cgraph_file_vsnprintf(cgraph_char_t *cbuf,
                                           const cgraph_size_t size,
                                           const cgraph_char_t *format,
                                           va_list args);
/**
 * @brief Format variadic arguments into a bounded buffer
 */
extern cgraph_size_t cgraph_file_snprintf(cgraph_char_t *cbuf,
                                          const cgraph_size_t size,
                                          const cgraph_char_t *format, ...);
/**
 * @brief Format into a bounded buffer and write the result to a file stream
 */
extern cgraph_size_t cgraph_file_fsnprintf(FILE *fp, cgraph_char_t *cbuf,
                                           const cgraph_size_t size,
                                           const cgraph_char_t *format, ...);
/**
 * @brief Flush buffered data of a file stream
 */
extern cgraph_size_t cgraph_file_fflush(FILE *fp);

/**
 * @brief Open a file with the given mode
 */
extern FILE *cgraph_file_fopen(cgraph_char_t *file, cgraph_char_t *mode);
/**
 * @brief Close a file stream
 */
extern cgraph_bool_t cgraph_file_fclose(FILE *fp);
/**
 * @brief Read one line from a file stream into a buffer
 */
extern cgraph_size_t cgraph_file_fgets(cgraph_char_t *cbuf,
                                       const cgraph_size_t size, FILE *fp);
/**
 * @brief Read text from a file stream into a buffer
 */
extern cgraph_size_t cgraph_file_fread(cgraph_char_t *cbuf,
                                       const cgraph_size_t size, FILE *fp);
/**
 * @brief Read the first line of a file without changing its position
 */
extern cgraph_size_t cgraph_file_header(cgraph_char_t *cbuf,
                                        const cgraph_size_t size, FILE *fp);
/**
 * @brief Read the specified row from a file stream
 */
extern cgraph_size_t cgraph_file_row(cgraph_char_t *cbuf,
                                     const cgraph_size_t size,
                                     const cgraph_size_t line, FILE *fp);
/**
 * @brief Count the lines of a file stream without changing its position
 */
extern cgraph_size_t cgraph_file_rows(FILE *fp);
/**
 * @brief Count the columns of the first row using the given separators
 */
extern cgraph_size_t cgraph_file_columns(cgraph_char_t *cbuf,
                                         const cgraph_size_t size,
                                         cgraph_char_t *sep, FILE *fp);
/**
 * @brief Return the file size in bytes as a 32-bit integer
 */
extern cgraph_int32_t cgraph_file_size32(FILE *fp);
/**
 * @brief Return the file size in bytes as a 64-bit integer
 */
extern cgraph_int64_t cgraph_file_size64(FILE *fp);
#ifndef cgraph_file_size
/** for 64-bits cpu and os */
#if __WORDSIZE == 64
#define cgraph_file_size(fp) cgraph_file_size64(fp)
/** for 32-bits cpu and os */
#else
#define cgraph_file_size(fp) cgraph_file_size32(fp)
#endif
#endif

/**
 * @brief Query the platform name, path separator, line ending, and endianness
 */
extern void cgraph_file_os(cgraph_char_t **os, cgraph_char_t **path_sep,
                           cgraph_char_t **line_end,
                           cgraph_bool_t *isbigendian);
/**
 * @brief Check whether the platform is Windows
 */
extern cgraph_bool_t cgraph_file_iswin(void);
/**
 * @brief Check whether the platform is Cygwin
 */
extern cgraph_bool_t cgraph_file_iscygwin(void);
/**
 * @brief Check whether the platform is Unix-like
 */
extern cgraph_bool_t cgraph_file_isunix(void);
/**
 * @brief Return the platform path separator string
 */
extern const cgraph_char_t *cgraph_file_psplit(void);
/**
 * @brief Return the platform line-ending string
 */
extern const cgraph_char_t *cgraph_file_lend(void);
/**
 * @brief Check whether the CPU uses little-endian byte order
 */
extern cgraph_bool_t cgraph_file_cpu_isle(void);

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_FILE_H__ */
