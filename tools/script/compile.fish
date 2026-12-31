#!/usr/bin/fish

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# project
set -g PRO cgraph

# directory tree
set -g INC include
set -g SRC src
set -g SRC_TYPE "$SRC/type"
set -g TST tests
set -g LIB lib

# compiler configuration
if not set -q CC
  set -g CC cc
else if test -z "$CC"
  set -g CC cc
end
if not set -q AR
  set -g AR ar
else if test -z "$AR"
  set -g AR ar
end
if not set -q MODE
  set -g MODE debug
else if test -z "$MODE"
  set -g MODE debug
end
if not set -q CSFLAGS
  set -g CSFLAGS -shared
else if test -z "$CSFLAGS"
  set -g CSFLAGS -shared
end
if not set -q ARFLAGS
  set -g ARFLAGS -rcs
else if test -z "$ARFLAGS"
  set -g ARFLAGS -rcs
end
if not set -q CFLAGS
  set -g CFLAGS
end

set -g USER_CFLAGS $CFLAGS
set -g CFLAGS -std=c99 -Wall -pedantic -fPIC -fgnu89-inline
if test (count $USER_CFLAGS) -gt 0
  set -g CFLAGS $CFLAGS (string split -n ' ' -- $USER_CFLAGS)
end
set -e USER_CFLAGS
set -g CSFLAGS (string split -n ' ' -- $CSFLAGS)
set -g ARFLAGS (string split -n ' ' -- $ARFLAGS)

if test "$CC" != tcc
  set -g CFLAGS $CFLAGS -pedantic-errors
end

# debug or release mode
if test "$MODE" = debug
  set -g CFLAGS $CFLAGS -g -DDEBUG -O0
else if test "$MODE" = release
  set -g CFLAGS $CFLAGS -O2
end

# target files
set -g LIBSHARED "$LIB/lib$PRO.so"
set -g LIBSTATIC "$LIB/lib$PRO.a"

# source files
set -g CFILES (find $SRC -type f -name '*.c' -not -name '.*' | sort)
set -g TSTFILES (find $TST -type f -name '*.c' -not -name '.*' | sort)

function build_library
  mkdir -p $LIB
  if test $status -ne 0
    return 1
  end
  set -l ofiles
  for file in $CFILES
    set -l obj (string replace -r '\.c$' '.o' -- $file)
    set -l dep (string replace -r '\.c$' '.d' -- $file)
    echo "compile $file to $obj"
    $CC $CFLAGS "-I$INC" "-I$SRC_TYPE" -c $file -o $obj -MD -MF $dep
    if test $status -ne 0
      return 1
    end
    set ofiles $ofiles $obj
  end
  echo "compile $LIBSHARED"
  $CC $CSFLAGS -o $LIBSHARED $ofiles -lm
  if test $status -ne 0
    return 1
  end
  echo "compile $LIBSTATIC"
  rm -f $LIBSTATIC
  $AR $ARFLAGS $LIBSTATIC $ofiles
  if test $status -ne 0
    return 1
  end
  return 0
end

function build_tests
  set -g TEST_TARGETS
  set -l failed 0
  for file in $TSTFILES
    set -l target (string replace -r '\.c$' '' -- $file)
    echo "compile $file to $target"
    if string match -q '*tcc*' -- $CC
      $CC $CFLAGS "-I$INC" "-I$SRC_TYPE" -o $target $file $LIBSTATIC -lm
    else
      $CC $CFLAGS "-I$INC" "-I$SRC_TYPE" -o $target $file "-L$LIB" -static "-l$PRO" -lm
    end
    if test $status -ne 0
      set failed 1
    else
      set -g TEST_TARGETS $TEST_TARGETS $target
    end
  end
  return $failed
end

function run_tests
  set -l failed 0
  set -l origin $PWD
  for target in $TEST_TARGETS
    set -l name (string replace -r '^.*/' '' -- $target)
    echo "test $target"
    if not cd $TST
      set failed 1
      continue
    end
    ./$name
    set -l rc $status
    cd $origin
    if test $rc -ne 0
      set failed 1
    end
  end
  return $failed
end

function clean_files
  for file in $CFILES
    set -l obj (string replace -r '\.c$' '.o' -- $file)
    set -l dep (string replace -r '\.c$' '.d' -- $file)
    echo "clean $obj"
    rm -f $obj
    echo "clean $dep"
    rm -f $dep
  end
  echo "clean $LIBSHARED"
  rm -f $LIBSHARED
  echo "clean $LIBSTATIC"
  rm -f $LIBSTATIC
  for file in $TSTFILES
    set -l target (string replace -r '\.c$' '' -- $file)
    echo "clean $target"
    rm -f $target
  end
end

function print_help
  echo "$PROG <target>"
  echo "<target>: "
  echo "                    compile cgraph"
  echo "          all       compile cgraph"
  echo "          test      test cgraph"
  echo "          clean     clean all the generated files"
  echo "          distclean clean all the generated files and directories"
  echo "          help      commands to this program"
end

set -g PROG (status filename)
set -g TARGET all
if test (count $argv) -gt 0
  set -g TARGET $argv[1]
end

switch "$TARGET"
  case all
    build_library
    exit $status
  case test
    build_library
    if test $status -ne 0
      exit 1
    end
    build_tests
    set -l build_status $status
    run_tests
    set -l run_status $status
    if test $build_status -ne 0 -o $run_status -ne 0
      exit 1
    end
    exit 0
  case clean
    clean_files
    exit 0
  case distclean
    clean_files
    echo "clean $LIB"
    rm -rf $LIB
    exit 0
  case help --help -h
    print_help
    exit 0
  case '*'
    echo "$TARGET is an unsupported command"
    echo "use \"$PROG help\" to know all supported commands"
    exit 1
end
