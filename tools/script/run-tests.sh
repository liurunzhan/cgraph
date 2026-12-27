#!/usr/bin/env bash

# Compile the library and run every test program from a clean checkout.
# This intentionally uses the C sources directly so it does not depend on
# generated autotools files (configure, Makefile, config.h).

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
CC="${CC:-gcc}"
CFLAGS="${CFLAGS:--O2 -g}"
read -r -a CFLAGS_ARRAY <<< "$CFLAGS"
BUILD_DIR="$(mktemp -d "${TMPDIR:-/tmp}/cgraph-tests.XXXXXX")"
trap 'rm -rf "${BUILD_DIR:-}"' EXIT

mkdir -p "$BUILD_DIR/obj" "$BUILD_DIR/bin"

mapfile -t library_sources < <(
  find "$ROOT_DIR/src" -type f -name '*.c' | sort
)
if [ "${#library_sources[@]}" -eq 0 ]; then
  echo "no library source files found" >&2
  exit 1
fi

objects=()
for source in "${library_sources[@]}"; do
  relative="${source#"$ROOT_DIR/"}"
  object="$BUILD_DIR/obj/${relative//\//_}.o"
  "$CC" -std=gnu99 "${CFLAGS_ARRAY[@]}" -w \
    -I"$ROOT_DIR/include" -I"$ROOT_DIR/src/type" -I"$ROOT_DIR" \
    -c "$source" -o "$object"
  objects+=("$object")
done

test_sources=("$ROOT_DIR"/tests/*.c)
if [ "${#test_sources[@]}" -eq 0 ]; then
  echo "no test programs found" >&2
  exit 1
fi

for source in "${test_sources[@]}"; do
  name="$(basename "$source" .c)"
  "$CC" -std=gnu99 "${CFLAGS_ARRAY[@]}" -w \
    -I"$ROOT_DIR/include" -I"$ROOT_DIR/src/type" -I"$ROOT_DIR" \
    "$source" "${objects[@]}" -o "$BUILD_DIR/bin/$name" -lm
done

failures=0
for source in "${test_sources[@]}"; do
  name="$(basename "$source" .c)"
  output="$BUILD_DIR/$name.out"
  if (cd "$ROOT_DIR/tests" && "$BUILD_DIR/bin/$name") >"$output" 2>&1; then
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
