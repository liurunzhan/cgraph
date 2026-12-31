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
  cgraph_int_t major = -1, minor = -1, subminor = -1, patch = -1;
  (void)argc;
  (void)argv;

  CGRAPH_ASSERT(0 < cgraph_version_println(), "println");
  CGRAPH_ASSERT(0 < cgraph_version_fprintln(stdout), "fprintln");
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
