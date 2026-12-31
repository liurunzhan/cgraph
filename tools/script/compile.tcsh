#!/usr/bin/env -S tcsh -f

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# project
set PRO="cgraph"

# directory tree
set INC="include"
set SRC="src"
set SRC_TYPE="${SRC}/type"
set TST="tests"
set LIB="lib"

# compiler configuration
if ( $?CC ) then
  if ( "$CC" == "" ) then
    set CC="cc"
  endif
else
  set CC="cc"
endif
if ( $?AR ) then
  if ( "$AR" == "" ) then
    set AR="ar"
  endif
else
  set AR="ar"
endif
if ( $?MODE ) then
  if ( "$MODE" == "" ) then
    set MODE="debug"
  endif
else
  set MODE="debug"
endif
if ( $?CSFLAGS ) then
  if ( "$CSFLAGS" == "" ) then
    set CSFLAGS="-shared"
  endif
else
  set CSFLAGS="-shared"
endif
if ( $?ARFLAGS ) then
  if ( "$ARFLAGS" == "" ) then
    set ARFLAGS="-rcs"
  endif
else
  set ARFLAGS="-rcs"
endif
if ( ! $?CFLAGS ) then
  set CFLAGS=""
endif
set CFLAGS="-std=c99 -Wall -pedantic -fPIC -fgnu89-inline ${CFLAGS}"

if ( "$CC" != "tcc" ) then
  set CFLAGS="${CFLAGS} -pedantic-errors"
endif

# debug or release mode
if ( "$MODE" == "debug" ) then
  set CFLAGS="${CFLAGS} -g -DDEBUG -O0"
else if ( "$MODE" == "release" ) then
  set CFLAGS="${CFLAGS} -O2"
endif

# build and clean commands
set MKDIR=mkdir
set MKDIRFLAGS="-p"
set RM=rm
set RMFLAGS="-f"
set RMDIR=rm
set RMDIRFLAGS="-rf"

# target files
set LIBSHARED="${LIB}/lib${PRO}.so"
set LIBSTATIC="${LIB}/lib${PRO}.a"

# source files
set CFILES=(`find ${SRC} -type f -name '*.c' -not -name '.*' | sort`)
set TSTFILES=(`find ${TST} -type f -name '*.c' -not -name '.*' | sort`)

set DISTCLEAN=0
if ( $#argv == 0 ) then
  set TARGET="all"
else
  set TARGET="${argv[1]}"
endif

if ( "$TARGET" == "all" ) then
  set NEED_BUILD=1
  set NEED_TEST=0
else if ( "$TARGET" == "test" ) then
  set NEED_BUILD=1
  set NEED_TEST=1
else if ( "$TARGET" == "clean" ) then
  goto clean_files
else if ( "$TARGET" == "distclean" ) then
  set DISTCLEAN=1
  goto clean_files
else if ( "$TARGET" == "help" || "$TARGET" == "--help" || "$TARGET" == "-h" ) then
  goto show_help
else
  echo "${TARGET} is an unsupported command"
  echo use \"$0 help\" to know all supported commands
  exit 1
endif

# build library
${MKDIR} ${MKDIRFLAGS} ${LIB}
if ( $status != 0 ) then
  exit 1
endif
set OFILES=""
foreach file ($CFILES)
  set obj=`echo ${file} | sed 's/\.c$/.o/'`
  set dep=`echo ${file} | sed 's/\.c$/.d/'`
  set OFILES="${OFILES} ${obj}"
  echo "compile ${file} to ${obj}"
  ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -c ${file} -o ${obj} -MD -MF ${dep}
  if ( $status != 0 ) then
    exit 1
  endif
end
echo "compile ${LIBSHARED}"
${CC} ${CSFLAGS} -o ${LIBSHARED} ${OFILES} -lm
if ( $status != 0 ) then
  exit 1
endif
echo "compile ${LIBSTATIC}"
${RM} ${RMFLAGS} ${LIBSTATIC}
${AR} ${ARFLAGS} ${LIBSTATIC} ${OFILES}
if ( $status != 0 ) then
  exit 1
endif

if ( ${NEED_TEST} == 1 ) then
  set TEST_FAILED=0
  set TEST_TARGETS=""
  foreach file ($TSTFILES)
    set target=`echo ${file} | sed 's/\.c$//'`
    echo "compile ${file} to ${target}"
    set IS_TCC=0
    switch ("${CC}")
      case *tcc*:
        set IS_TCC=1
      breaksw
      default:
        set IS_TCC=0
      breaksw
    endsw
    if ( ${IS_TCC} == 1 ) then
      ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -o ${target} ${file} ${LIBSTATIC} -lm
      set RC=$status
    else
      ${CC} ${CFLAGS} -I${INC} -I${SRC_TYPE} -o ${target} ${file} -L${LIB} -static -l${PRO} -lm
      set RC=$status
    endif
    if ( ${RC} != 0 ) then
      set TEST_FAILED=1
    else
      set TEST_TARGETS="${TEST_TARGETS} ${target}"
    endif
  end
  if ( "$TEST_TARGETS" != "" ) then
    foreach target (${TEST_TARGETS})
      set name=`echo ${target} | sed 's#^.*/##'`
      echo "test ${target}"
      ( cd ${TST} && ./${name} )
      if ( $status != 0 ) then
        set TEST_FAILED=1
      endif
    end
  endif
  if ( ${TEST_FAILED} != 0 ) then
    exit 1
  endif
endif
exit 0

clean_files:
foreach file ($CFILES)
  set obj=`echo ${file} | sed 's/\.c$/.o/'`
  set dep=`echo ${file} | sed 's/\.c$/.d/'`
  echo "clean ${obj}"
  ${RM} ${RMFLAGS} ${obj}
  echo "clean ${dep}"
  ${RM} ${RMFLAGS} ${dep}
end
echo "clean ${LIBSHARED}"
${RM} ${RMFLAGS} ${LIBSHARED}
echo "clean ${LIBSTATIC}"
${RM} ${RMFLAGS} ${LIBSTATIC}
foreach file ($TSTFILES)
  set target=`echo ${file} | sed 's/\.c$//'`
  echo "clean ${target}"
  ${RM} ${RMFLAGS} ${target}
end
if ( ${DISTCLEAN} == 1 ) then
  echo "clean ${LIB}"
  ${RMDIR} ${RMDIRFLAGS} ${LIB}
endif
exit 0

show_help:
echo "$0 <target>"
echo "<target>: "
echo "                    compile cgraph"
echo "          all       compile cgraph"
echo "          test      test cgraph"
echo "          clean     clean all the generated files"
echo "          distclean clean all the generated files and directories"
echo "          help      commands to this program"
exit 0
