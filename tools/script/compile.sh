#!/bin/sh

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# project
PRO=cgraph

# directory tree
DIR=.
INC=${DIR}/include
SRC=${DIR}/src
SRC_TYPE=${SRC}/type
TST=${DIR}/tests
LIB=${DIR}/lib

# compiler configuration
CC=${CC:-cc}
AR=${AR:-ar}
MODE=${MODE:-debug}
CSFLAGS=${CSFLAGS:--shared}
ARFLAGS=${ARFLAGS:--rcs}
CFLAGS=${CFLAGS:-}
CFLAGS="-std=c99 -Wall -pedantic -fPIC -fgnu89-inline ${CFLAGS}"
case "${CC}" in
  *tcc*)
    ;;
  *)
    CFLAGS="${CFLAGS} -pedantic-errors"
    ;;
esac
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
CFILES=$(find ${SRC} -type f -name '*.c' -not -name '.*' | sort)
TSTFILES=$(find ${TST} -type f -name '*.c' -not -name '.*' | sort)

build_library() {
  ${MKDIR} ${MKDIRFLAGS} ${LIB}
  OFILES=""
  for file in ${CFILES}; do
    obj=${file%.c}.o
    dep=${file%.c}.d
    OFILES="${OFILES} ${obj}"
    echo "compile ${file} to ${obj}"
    if ! ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -c "${file}" -o "${obj}" -MD -MF "${dep}"; then
      return 1
    fi
  done
  echo "compile ${LIBSHARED}"
  if ! ${CC} ${CSFLAGS} -o "${LIBSHARED}" ${OFILES} -lm; then
    return 1
  fi
  echo "compile ${LIBSTATIC}"
  ${RM} ${RMFLAGS} "${LIBSTATIC}"
  if ! ${AR} ${ARFLAGS} "${LIBSTATIC}" ${OFILES}; then
    return 1
  fi
  return 0
}

build_tests() {
  for file in ${TSTFILES}; do
    target=${file%.c}
    echo "compile ${file} to ${target}"
    case "${CC}" in
      *tcc*)
        if ! ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -o "${target}" "${file}" "${LIBSTATIC}" -lm; then
          return 1
        fi
        ;;
      *)
        if ! ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -o "${target}" "${file}" -L${LIB} -static -l${PRO} -lm; then
          return 1
        fi
        ;;
    esac
  done
  return 0
}

run_tests() {
  status=0
  for file in ${TSTFILES}; do
    target=${file%.c}
    name=${target##*/}
    echo "test ${target}"
    if ! (cd "${TST}" && "./${name}"); then
      status=1
    fi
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

if [ $# -eq 0 ] || [ "$1" = "all" ]; then
  build_library || exit 1
elif [ "$1" = "test" ]; then
  build_library || exit 1
  build_tests || exit 1
  run_tests || exit 1
elif [ "$1" = "clean" ]; then
  clean_files
elif [ "$1" = "distclean" ]; then
  clean_files
  echo "clean ${LIB}"
  ${RMDIR} ${RMDIRFLAGS} ${LIB}
elif [ "$1" = "help" ] || [ "$1" = "--help" ] || [ "$1" = "-h" ]; then
  echo "$0 <target>"
  echo "<target>: "
  echo "                    compile cgraph"
  echo "          all       compile cgraph"
  echo "          test      test cgraph"
  echo "          clean     clean all the generated files"
  echo "          distclean clean all the generated files and directories"
  echo "          help      commands to this program"
else
  echo "$1 is an unsupported command"
  echo "use \"$0 help\" to know all supported commands"
  exit 1
fi
