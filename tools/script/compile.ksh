#!/usr/bin/ksh

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# project
PRO=cgraph

# directory tree
INC=include
SRC=src
SRC_TYPE=${SRC}/type
TST=tests
LIB=lib

# compiler configuration
CC=${CC:-cc}
AR=${AR:-ar}
MODE=${MODE:-debug}
CSFLAGS=${CSFLAGS:--shared}
ARFLAGS=${ARFLAGS:--rcs}
CFLAGS=${CFLAGS:-}
CFLAGS="-std=c99 -Wall -pedantic -fPIC -fgnu89-inline ${CFLAGS}"
if [ "${CC}" != "tcc" ]; then
  CFLAGS="${CFLAGS} -pedantic-errors"
fi

# debug or release mode
if [ "${MODE}" = "debug" ]; then
  CFLAGS="${CFLAGS} -g -DDEBUG -O0"
elif [ "${MODE}" = "release" ]; then
  CFLAGS="${CFLAGS} -O2"
fi

# build and clean commands
MKDIR=mkdir
MKDIRFLAGS="-p"
RM=rm
RMFLAGS="-f"
RMDIR=rm
RMDIRFLAGS="-rf"

# target files
LIBSHARED=${LIB}/lib${PRO}.so
LIBSTATIC=${LIB}/lib${PRO}.a

# source files
CFILES=$(find "${SRC}" -type f -name '*.c' -not -name '.*' | sort)
TSTFILES=$(find "${TST}" -type f -name '*.c' -not -name '.*' | sort)

build_library() {
  ${MKDIR} ${MKDIRFLAGS} "${LIB}" || return 1
  OFILES=""
  for file in ${CFILES}; do
    obj=${file%.c}.o
    dep=${file%.c}.d
    OFILES="${OFILES} ${obj}"
    echo "compile ${file} to ${obj}"
    ${CC} ${CFLAGS} -I"${INC}" -I"${SRC_TYPE}" -c "${file}" -o "${obj}" -MD -MF "${dep}" || return 1
  done
  echo "compile ${LIBSHARED}"
  ${CC} ${CSFLAGS} -o "${LIBSHARED}" ${OFILES} -lm || return 1
  echo "compile ${LIBSTATIC}"
  ${RM} ${RMFLAGS} "${LIBSTATIC}"
  ${AR} ${ARFLAGS} "${LIBSTATIC}" ${OFILES} || return 1
  return 0
}

build_tests() {
  TEST_FAILED=0
  TEST_TARGETS=""
  for file in ${TSTFILES}; do
    target=${file%.c}
    echo "compile ${file} to ${target}"
    case "${CC}" in
      *tcc*)
        ${CC} ${CFLAGS} -I"${INC}" -I"${SRC_TYPE}" -o "${target}" "${file}" "${LIBSTATIC}" -lm
        ;;
      *)
        ${CC} ${CFLAGS} -I"${INC}" -I"${SRC_TYPE}" -o "${target}" "${file}" -L"${LIB}" -static -l"${PRO}" -lm
        ;;
    esac
    if [ $? -ne 0 ]; then
      TEST_FAILED=1
    else
      TEST_TARGETS="${TEST_TARGETS} ${target}"
    fi
  done
  return ${TEST_FAILED}
}

run_tests() {
  status=0
  for target in ${TEST_TARGETS}; do
    name=${target##*/}
    echo "test ${target}"
    ( cd "${TST}" && "./${name}" ) || status=1
  done
  return ${status}
}

clean_files() {
  for file in ${CFILES}; do
    obj=${file%.c}.o
    dep=${file%.c}.d
    echo "clean ${obj}"
    ${RM} ${RMFLAGS} "${obj}"
    echo "clean ${dep}"
    ${RM} ${RMFLAGS} "${dep}"
  done
  echo "clean ${LIBSHARED}"
  ${RM} ${RMFLAGS} "${LIBSHARED}"
  echo "clean ${LIBSTATIC}"
  ${RM} ${RMFLAGS} "${LIBSTATIC}"
  for file in ${TSTFILES}; do
    target=${file%.c}
    echo "clean ${target}"
    ${RM} ${RMFLAGS} "${target}"
  done
}

print_help() {
  echo "$0 <target>"
  echo "<target>: "
  echo "                    compile cgraph"
  echo "          all       compile cgraph"
  echo "          test      test cgraph"
  echo "          clean     clean all the generated files"
  echo "          distclean clean all the generated files and directories"
  echo "          help      commands to this program"
}

if [ $# -eq 0 ] || [ "$1" = "all" ]; then
  build_library || exit 1
elif [ "$1" = "test" ]; then
  build_library || exit 1
  TEST_PASSED=1
  build_tests
  if [ $? -ne 0 ]; then
    TEST_PASSED=0
  fi
  run_tests
  if [ $? -ne 0 ]; then
    TEST_PASSED=0
  fi
  [ ${TEST_PASSED} -eq 1 ] || exit 1
elif [ "$1" = "clean" ]; then
  clean_files
elif [ "$1" = "distclean" ]; then
  clean_files
  echo "clean ${LIB}"
  ${RMDIR} ${RMDIRFLAGS} "${LIB}"
elif [ "$1" = "help" ] || [ "$1" = "--help" ] || [ "$1" = "-h" ]; then
  print_help
else
  echo "$1 is an unsupported command"
  echo "use \"$0 help\" to know all supported commands"
  exit 1
fi
