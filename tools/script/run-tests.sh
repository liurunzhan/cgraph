#!/usr/bin/env bash

# Compile the library and run every test program from a clean checkout.
# This intentionally uses the C sources directly so it does not depend on
# generated autotools files (configure, Makefile, config.h).
#
# Usage: run-tests.sh [all|test|clean|distclean|help]
# With no argument (or with "all"/"test") the library is built in a temporary
# directory and every test under tests/ is compiled and run. CC, MODE
# (debug/release), CFLAGS and ARFLAGS are honored in the same way as compile.sh.
# "clean"/"distclean" remove generated files from the source tree.

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT_DIR"

PRO=cgraph

case "$(uname -s 2>/dev/null || printf 'unknown')" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    EXEEXT=".exe"
    LIBSHARED_SUFFIX=".dll"
    LIBSTATIC_SUFFIX=".lib"
    ;;
  *)
    EXEEXT=""
    LIBSHARED_SUFFIX=".so"
    LIBSTATIC_SUFFIX=".a"
    ;;
esac

CC="${CC:-cc}"
AR="${AR:-ar}"
MODE="${MODE:-debug}"
ARFLAGS_VALUE="${ARFLAGS:--rcs}"
read -r -a ARFLAGS_ARRAY <<< "$ARFLAGS_VALUE"

CFLAGS_EXTRA=()
if [ -n "${CFLAGS:-}" ]; then
  read -r -a CFLAGS_EXTRA <<< "$CFLAGS"
fi

COMMON_FLAGS=(-std=c99 -Wall -pedantic -fPIC -fgnu89-inline)
if [ "${#CFLAGS_EXTRA[@]}" -gt 0 ]; then
  COMMON_FLAGS+=("${CFLAGS_EXTRA[@]}")
fi
case "$CC" in
  *tcc*) ;;
  *) COMMON_FLAGS+=(-pedantic-errors) ;;
esac
case "$MODE" in
  debug) COMMON_FLAGS+=(-g -DDEBUG -O0) ;;
  release) COMMON_FLAGS+=(-O2) ;;
esac

BUILD_DIR=""
trap 'if [ -n "${BUILD_DIR:-}" ]; then rm -rf -- "$BUILD_DIR"; fi' EXIT

print_help() {
  printf '%s <target>\n' "$0"
  printf '<target>: \n'
  printf '                    compile cgraph\n'
  printf '          all       compile cgraph\n'
  printf '          test      test cgraph\n'
  printf '          clean     clean all the generated files\n'
  printf '          distclean clean all the generated files and directories\n'
  printf '          help      commands to this program\n'
}

clean_files() {
  local source target
  if [ -d src ]; then
    while IFS= read -r source; do
      printf 'clean %s\n' "${source%.c}.o"
      rm -f -- "${source%.c}.o"
      printf 'clean %s\n' "${source%.c}.d"
      rm -f -- "${source%.c}.d"
    done < <(find src -type f -name '*.c' -not -name '.*' -not -path '*/.*' | sort)
  fi
  printf 'clean %s\n' "lib/lib${PRO}${LIBSHARED_SUFFIX}"
  rm -f -- "lib/lib${PRO}${LIBSHARED_SUFFIX}"
  printf 'clean %s\n' "lib/lib${PRO}${LIBSTATIC_SUFFIX}"
  rm -f -- "lib/lib${PRO}${LIBSTATIC_SUFFIX}"
  if [ -d tests ]; then
    while IFS= read -r source; do
      target="${source%.c}${EXEEXT}"
      printf 'clean %s\n' "$target"
      rm -f -- "$target"
    done < <(find tests -maxdepth 1 -type f -name '*.c' -not -name '.*' | sort)
  fi
}

build_and_test() {
  local source relative object name output status static_lib
  local -a library_sources objects compiled test_sources test_link
  local failures

  BUILD_DIR="$(mktemp -d "${TMPDIR:-/tmp}/cgraph-tests.XXXXXX")"
  mkdir -p "$BUILD_DIR/obj" "$BUILD_DIR/bin"

  mapfile -t library_sources < <(
    find "$ROOT_DIR/src" -type f -name '*.c' -not -name '.*' -not -path '*/.*' | sort
  )
  if [ "${#library_sources[@]}" -eq 0 ]; then
    printf 'no library source files found\n' >&2
    exit 1
  fi

  objects=()
  for source in "${library_sources[@]}"; do
    relative="${source#"$ROOT_DIR/"}"
    object="$BUILD_DIR/obj/${relative//\//_}.o"
    "$CC" "${COMMON_FLAGS[@]}" \
      -I"$ROOT_DIR/include" -I"$ROOT_DIR/src/type" -I"$ROOT_DIR" \
      -c "$source" -o "$object"
    objects+=("$object")
  done

  static_lib="$BUILD_DIR/lib${PRO}.a"
  rm -f -- "$static_lib"
  "$AR" "${ARFLAGS_ARRAY[@]}" "$static_lib" "${objects[@]}"

  shopt -s nullglob
  test_sources=("$ROOT_DIR"/tests/*.c)
  shopt -u nullglob
  if [ "${#test_sources[@]}" -eq 0 ]; then
    printf 'no test programs found\n' >&2
    exit 1
  fi

  compiled=()
  failures=0
  case "$CC" in
    *tcc*) test_link=("$static_lib" -lm) ;;
    *) test_link=(-L"$BUILD_DIR" -static -l"$PRO" -lm) ;;
  esac
  for source in "${test_sources[@]}"; do
    name="$(basename "$source" .c)"
    if "$CC" "${COMMON_FLAGS[@]}" \
      -I"$ROOT_DIR/include" -I"$ROOT_DIR/src/type" -I"$ROOT_DIR" \
      "$source" -o "$BUILD_DIR/bin/$name$EXEEXT" "${test_link[@]}"; then
      compiled+=("$name")
    else
      printf '%s: failed to compile\n' "$name" >&2
      failures=$((failures + 1))
    fi
  done

  for name in "${compiled[@]}"; do
    output="$BUILD_DIR/$name.out"
    if (cd "$ROOT_DIR/tests" && "$BUILD_DIR/bin/$name$EXEEXT") >"$output" 2>&1; then
      if grep -q 'passed' "$output"; then
        printf '%s: passed\n' "$name"
      else
        printf '%s: failed (no pass summary)\n' "$name"
        failures=$((failures + 1))
      fi
    else
      status=$?
      printf '%s: failed (exit %d)\n' "$name" "$status"
      cat "$output"
      failures=$((failures + 1))
    fi
  done

  if [ "$failures" -ne 0 ]; then
    printf '\n%d of %d tests failed\n' "$failures" "${#test_sources[@]}" >&2
    exit 1
  fi

  printf '\nAll %d tests passed\n' "${#test_sources[@]}"
}

TARGET="${1:-test}"
case "$TARGET" in
  all|test)
    build_and_test
    ;;
  clean)
    clean_files
    ;;
  distclean)
    clean_files
    printf 'clean lib\n'
    rm -rf -- lib
    ;;
  help|--help|-h)
    print_help
    ;;
  *)
    printf '%s is an unsupported command\n' "$TARGET"
    printf 'use "%s help" to know all supported commands\n' "$0"
    exit 1
    ;;
esac
