/**
 * @file cgraph_m3object.h
 * @brief the apis of DATA TYPE cgraph_m3object_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_M3OBJECT_H__
#define __CGRAPH_M3OBJECT_H__

#ifdef __cplusplus
extern "C" {
#endif

#if !(defined(__CGRAPH_H__) || defined(__CGRAPH_STRUCT_H__)) && defined(OBJECT)
#error <cgraph_m3object.h> cannot be included in the same file together with \
<cgraph_object.h>, \
<cgraph_hobject.h>, \
<cgraph_gobject.h> or \
<cgraph_mobject.h>, \
except in <cgraph.h> and <cgraph_struct.h>
#endif

#include "cgraph_config.h"

/** @brief vtable lookup table for m3object types */
extern cgraph_vtable_t *CGRAPH_OBJECTS_NAME(m3object)[];
#define CGRAPH_M3OBJECT(type, opt) ((CGRAPH_OBJECTS_NAME(m3object)[type])->opt)

#include "cgraph_template_off.h"
#define TYPE_M3OBJECT
#include "cgraph_template.h"

#define TYPE_WITH_DATA
#define DATA_TYPE cgraph_stl_t

#define NAME m3object
#define TYPE TYPE_T(NAME)
#define ID ID_T(M3OBJECT)
#define OUT_FMT CGRAPH_VARADDR_OUT_FMT
#define ZERO NULL

#define OBJECT(type, opt) CGRAPH_M3OBJECT(type, opt)

/**
 * @struct cgraph_m3object_t
 * @brief the object used in 3-d matrix
 */
typedef struct {
  CGRAPH_OBJECT_BASE
  CGRAPH_MATRIX3D_INDEXES
  CGRAPH_OBJECT_ROOT
} cgraph_m3object_t;

/** template module */
#include "cgraph_template_object.ht"

/**
 * @brief Return the first matrix index
 */
extern cgraph_size_t FUNCTION(NAME, index_i)(const TYPE *cthis);
/**
 * @brief Return the second matrix index
 */
extern cgraph_size_t FUNCTION(NAME, index_j)(const TYPE *cthis);
/**
 * @brief Return the third matrix index
 */
extern cgraph_size_t FUNCTION(NAME, index_k)(const TYPE *cthis);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_H__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_M3OBJECT_H__ */
