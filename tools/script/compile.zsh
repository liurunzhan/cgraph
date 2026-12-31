#!/bin/zsh

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# program name
PROG=$0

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
CFLAGS_USER=${CFLAGS:-}
CFLAGS=(-std=c99 -Wall -pedantic -fPIC -fgnu89-inline ${=CFLAGS_USER})
CSFLAGS=(${=CSFLAGS})
ARFLAGS=(${=ARFLAGS})
unset CFLAGS_USER

if [[ ${CC} != "tcc" ]] {
  CFLAGS+=(-pedantic-errors)
}

# debug or release mode
if [[ ${MODE} == "debug" ]] {
  CFLAGS+=(-g -DDEBUG -O0)
} elif [[ ${MODE} == "release" ]] {
  CFLAGS+=(-O2)
}

# build and clean commands
MKDIR=mkdir
MKDIRFLAGS=(-p)
RM=rm
RMFLAGS=(-f)
RMDIR=rm
RMDIRFLAGS=(-rf)

# target files
LIBSHARED=${LIB}/lib${PRO}.so
LIBSTATIC=${LIB}/lib${PRO}.a

# source files
CFILES=(${(f)"$(find ${SRC} -type f -name '*.c' -not -name '.*' | sort)"})
TSTFILES=(${(f)"$(find ${TST} -type f -name '*.c' -not -name '.*' | sort)"})
TEST_TARGETS=()

build_library() {
  local file obj dep
  local -a ofiles
  $MKDIR $MKDIRFLAGS ${LIB} || return 1
  ofiles=()
  for file in ${CFILES}; do
    obj=${file%.c}.o
    dep=${file%.c}.d
    ofiles+=(${obj})
    echo "compile ${file} to ${obj}"
    $CC $CFLAGS -I${INC} -I${SRC_TYPE} -c ${file} -o ${obj} -MD -MF ${dep} || return 1
  done
  echo "compile ${LIBSHARED}"
  $CC $CSFLAGS -o ${LIBSHARED} ${ofiles} -lm || return 1
  echo "compile ${LIBSTATIC}"
  $RM $RMFLAGS ${LIBSTATIC}
  $AR $ARFLAGS ${LIBSTATIC} ${ofiles} || return 1
  return 0
}

build_tests() {
  local file target
  TEST_TARGETS=()
  TEST_COMPILE_FAILED=0
  for file in ${TSTFILES}; do
    target=${file%.c}
    echo "compile ${file} to ${target}"
    case ${CC} in
      *tcc*)
        $CC $CFLAGS -I${INC} -I${SRC_TYPE} -o ${target} ${file} ${LIBSTATIC} -lm
        ;;
      *)
        $CC $CFLAGS -I${INC} -I${SRC_TYPE} -o ${target} ${file} -L${LIB} -static -l${PRO} -lm
        ;;
    esac
    if (( $? != 0 )); then
      TEST_COMPILE_FAILED=1
    else
      TEST_TARGETS+=(${target})
    fi
  done
  return ${TEST_COMPILE_FAILED}
}

run_tests() {
  local target name rc=0
  for target in ${TEST_TARGETS}; do
    name=${target##*/}
    echo "test ${target}"
    if ! ( cd ${TST} && ./${name} ); then
      rc=1
    fi
  done
  return ${rc}
}

clean_files() {
  local file obj dep target
  for file in ${CFILES}; do
    obj=${file%.c}.o
    dep=${file%.c}.d
    echo "clean ${obj}"
    $RM $RMFLAGS ${obj}
    echo "clean ${dep}"
    $RM $RMFLAGS ${dep}
  done
  echo "clean ${LIBSHARED}"
  $RM $RMFLAGS ${LIBSHARED}
  echo "clean ${LIBSTATIC}"
  $RM $RMFLAGS ${LIBSTATIC}
  for file in ${TSTFILES}; do
    target=${file%.c}
    echo "clean ${target}"
    $RM $RMFLAGS ${target}
  done
}

print_help() {
  echo "${PROG} <target>"
  echo "<target>: "
  echo "                    compile cgraph"
  echo "          all       compile cgraph"
  echo "          test      test cgraph"
  echo "          clean     clean all the generated files"
  echo "          distclean clean all the generated files and directories"
  echo "          help      commands to this program"
}

if (( $# == 0 )); then
  set -- all
fi

case "$1" in
  all)
    build_library || exit 1
    ;;
  test)
    build_library || exit 1
    build_tests
    build_status=$?
    run_tests
    run_status=$?
    if (( build_status != 0 || run_status != 0 )); then
      exit 1
    fi
    ;;
  clean)
    clean_files
    ;;
  distclean)
    clean_files
    echo "clean ${LIB}"
    $RMDIR $RMDIRFLAGS ${LIB}
    ;;
  help|--help|-h)
    print_help
    ;;
  *)
    echo "$1 is an unsupported command"
    echo "use \"${PROG} help\" to know all supported commands"
    exit 1
    ;;
esac
