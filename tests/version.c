#include <string.h>
#include <stdio.h>

#include "cgraph.h"
#include "cgraph_assert.h"

/**
 * @brief Test program entry point
 */
int main(int argc, char *argv[]) {
  CGRAPH_ASSERT_BEGIN("version");
  cgraph_char_t *version = NULL;
  cgraph_char_t buf[512];
  const cgraph_char_t **types;
  FILE *fp;
  cgraph_int_t major = -1, minor = -1, subminor = -1, patch = -1;
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(0 < cgraph_version_println(), "println");
  CGRAPH_ASSERT(0 < cgraph_version_fprintln(stdout), "fprintln");
  CGRAPH_ASSERT(0 < cgraph_version_fprint(stdout), "fprint");
  CGRAPH_ASSERT(NULL != cgraph_version_types(), "types");
  types = cgraph_version_types();
  CGRAPH_ASSERT(NULL != cgraph_version_tname(CGRAPH_MIN_T), "tname min");
  CGRAPH_ASSERT(NULL != cgraph_version_tname(CGRAPH_BOOL_T), "tname bool");
  CGRAPH_ASSERT(0 == strcmp(cgraph_version_tname(CGRAPH_BOOL_T),
                            "CGRAPH_BOOL_T"),
                "tname bool name");
  CGRAPH_ASSERT(0 == strcmp(cgraph_version_tname(CGRAPH_LOGIC_T),
                            types[CGRAPH_LOGIC_T]),
                "tname matches table");
  CGRAPH_ASSERT(NULL == cgraph_version_tname(CGRAPH_MAX_T), "tname max");
  fp = tmpfile();
  CGRAPH_ASSERT(NULL != fp, "tmpfile");
  if (NULL != fp) {
    CGRAPH_ASSERT(0 < cgraph_version_fprint(fp), "fprint file");
    rewind(fp);
    CGRAPH_ASSERT((NULL != fgets(buf, sizeof(buf), fp)) &&
                      (NULL != strstr(buf, PACKAGE_VERSION)),
                  "fprint content");
    rewind(fp);
    CGRAPH_ASSERT(0 < cgraph_version_tfprintln(fp, " "), "tfprintln");
    rewind(fp);
    CGRAPH_ASSERT((NULL != fgets(buf, sizeof(buf), fp)) &&
                      (NULL != strstr(buf, cgraph_version_tname(CGRAPH_MIN_T))),
                  "tfprintln content");
    fclose(fp);
  }
  cgraph_version_parse(&version, &major, &minor, &subminor, &patch);
  CGRAPH_ASSERT((NULL != version) && ('\0' != *version) &&
                (0 == strcmp(version, PACKAGE_VERSION)),
                "parsed version matches PACKAGE_VERSION");
  CGRAPH_ASSERT((0 <= major) && (0 <= minor) && (0 <= subminor) &&
                (0 <= patch),
                "numeric version parts");
  if ((NULL != version) && ('\0' != *version)) {
    cgraph_file_fprintfln(stdout,
                          "CGRAPH : %s" __PLAT_ENDL
                          "Major version : %d" __PLAT_ENDL
                          "Minor version : %d" __PLAT_ENDL
                          "Subminor version : %d" __PLAT_ENDL
                          "Patch version : %d",
                          version, major, minor, subminor, patch);
  }

  return CGRAPH_ASSERT_SUMMARY();
}
