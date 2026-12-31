/**
 * @file cgraph_hobject.h
 * @brief the apis of DATA TYPE cgraph_hobject_t
 * @author liurunzhan
 * @email liurunzhan@sina.com
 * @package cgraph
 * @version 0.0.0
 * @date 2021-03-31
 * @lisence GPL-3.0
 * @url https://github.com/liurunzhan/cgraph
 */

#ifndef __CGRAPH_HOBJECT_H__
#define __CGRAPH_HOBJECT_H__

#ifdef __cplusplus
extern "C" {
#endif

#if !(defined(__CGRAPH_H__) || defined(__CGRAPH_STRUCT_H__)) && defined(OBJECT)
#error <cgraph_hobject.h> cannot be included in the same file together with \
<cgraph_object.h>, \
<cgraph_gobject.h>, \
<cgraph_mobject.h> or \
<cgraph_m3object.h>, \
except in <cgraph.h> and <cgraph_struct.h>
#endif

#include "cgraph_config.h"

/** @brief vtable lookup table for hobject types */
extern cgraph_vtable_t *CGRAPH_OBJECTS_NAME(hobject)[];
#define CGRAPH_HOBJECT(type, opt) ((CGRAPH_OBJECTS_NAME(hobject)[type])->opt)

#include "cgraph_template_off.h"
#define TYPE_HOBJECT
#include "cgraph_template.h"

#define TYPE_WITH_DATA
#define DATA_TYPE cgraph_stl_t

#define NAME hobject
#define TYPE TYPE_T(NAME)
#define ID ID_T(HOBJECT)
#define OUT_FMT CGRAPH_VARADDR_OUT_FMT
#define ZERO NULL

#define OBJECT(type, opt) CGRAPH_HOBJECT(type, opt)

/**
 * @struct cgraph_hobject_t
 * @brief the object of hash object
 */
typedef struct {
  CGRAPH_OBJECT_BASE
  cgraph_size_t hash, index;
  union {
    cgraph_size_t id;
    DATA_TYPE *value;
  } __TYPE_END(ext);
  CGRAPH_OBJECT_ROOT
} cgraph_hobject_t;

/** template module */
#include "cgraph_template_object.ht"

#define HOBJECT_EXT(x) __TYPE_ELEMENT((x), ext)
#define HOBJECT_INDEX(x) (HOBJECT_EXT(x).index)
#define HOBJECT_VALUE(x) (HOBJECT_EXT(x).value)

/**
 * @brief Return the key type
 */
extern cgraph_type_t FUNCTION(NAME, ktype)(const TYPE *cthis);
/**
 * @brief Check the key access flag
 */
extern cgraph_bool_t FUNCTION(NAME, iskaccess)(const TYPE *cthis);
/**
 * @brief Check whether the key is constant
 */
extern cgraph_bool_t FUNCTION(NAME, iskconst)(const TYPE *cthis);
/**
 * @brief Check whether key hashing is enabled
 */
extern cgraph_bool_t FUNCTION(NAME, iskhash)(const TYPE *cthis);

/**
 * @brief Enable key access
 */
extern TYPE *FUNCTION(NAME, setkaccess)(TYPE *cthis);
/**
 * @brief Disable key access
 */
extern TYPE *FUNCTION(NAME, unsetkaccess)(TYPE *cthis);
/**
 * @brief Mark the key as constant
 */
extern TYPE *FUNCTION(NAME, setkconst)(TYPE *cthis);
/**
 * @brief Clear the key constant flag
 */
extern TYPE *FUNCTION(NAME, unsetkconst)(TYPE *cthis);
/**
 * @brief Enable key hashing
 */
extern TYPE *FUNCTION(NAME, setkhash)(TYPE *cthis);
/**
 * @brief Disable key hashing
 */
extern TYPE *FUNCTION(NAME, unsetkhash)(TYPE *cthis);

/**
 * @brief Return the value type
 */
extern cgraph_type_t FUNCTION(NAME, vtype)(const TYPE *cthis);
/**
 * @brief Check the value access flag
 */
extern cgraph_bool_t FUNCTION(NAME, isvaccess)(const TYPE *cthis);
/**
 * @brief Check whether the value is constant
 */
extern cgraph_bool_t FUNCTION(NAME, isvconst)(const TYPE *cthis);
/**
 * @brief Check whether value hashing is enabled
 */
extern cgraph_bool_t FUNCTION(NAME, isvhash)(const TYPE *cthis);

/**
 * @brief Enable value access
 */
extern TYPE *FUNCTION(NAME, setvaccess)(TYPE *cthis);
/**
 * @brief Disable value access
 */
extern TYPE *FUNCTION(NAME, unsetvaccess)(TYPE *cthis);
/**
 * @brief Mark the value as constant
 */
extern TYPE *FUNCTION(NAME, setvconst)(TYPE *cthis);
/**
 * @brief Clear the value constant flag
 */
extern TYPE *FUNCTION(NAME, unsetvconst)(TYPE *cthis);
/**
 * @brief Enable value hashing
 */
extern TYPE *FUNCTION(NAME, setvhash)(TYPE *cthis);
/**
 * @brief Disable value hashing
 */
extern TYPE *FUNCTION(NAME, unsetvhash)(TYPE *cthis);

/** used to clear common-defined macro variables, except included only */
#if defined(__CGRAPH_H__)
#include "cgraph_template_off.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /** __CGRAPH_HOBJECT_H__ */
