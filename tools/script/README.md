# Introduction

This directory contains the build scripts and build-system descriptions for
library cgraph.  They compile the library on Unix-like systems, Windows
(MSYS/MinGW/Cygwin) and through the native tool of each supported language.

## Unified command-line interface

All `compile.*` command-line scripts (including `compile.mk`,
`compile.c`, `compile.cpp` and the shell/language scripts) support the same
targets:

| target | description |
| --- | --- |
| no argument, `all` | compile every `src/**/*.c` into object files and build `lib/libcgraph.so` and `lib/libcgraph.a` (or the Windows equivalents) |
| `test` | build the library, compile every discovered test under `tests/` into `tests/<name>`, run all test programs and fail if any compilation or test fails |
| `clean` | remove all generated object/dependency files, both library files and all generated test executables; keep the `lib` directory |
| `distclean` | `clean` plus remove `lib/` recursively |
| `help`, `--help`, `-h` | print usage information |

An unsupported target prints a short error and exits with a non-zero status.
Every script discovers all C sources under `src` recursively, including the
top-level `src/version.c` and `src/type/data.c`, ignoring hidden files and
directories.  Tests are run from the directory containing each test binary
(`tests/` for the current flat layout).

Default compiler options are:

    -std=c99 -Wall -pedantic -fPIC -fgnu89-inline

`-pedantic-errors` is appended when the compiler is not tcc.  Debug mode
(default) appends `-g -DDEBUG -O0`; release mode appends `-O2`.
Tests are linked against the static library (`-Llib -static -lcgraph -lm`,
or the explicit static archive for tcc) and the shared and static libraries
are both produced by default.

### Environment variables

The command-line scripts honour the following environment variables whenever
the host language makes this practical:

- `CC` - C compiler (default `cc`)
- `AR` - archiver (default `ar`)
- `CFLAGS` - extra compiler flags appended to the defaults
- `CSFLAGS` - shared-library link flags (default `-shared`)
- `ARFLAGS` - archiver flags (default `-rcs`)
- `MODE` - `debug` (default) or `release`

## Running a script

Run scripts from the repository root, for example:

    sh tools/script/compile.sh
    sh tools/script/compile.sh test
    python3 tools/script/compile.py clean
    perl tools/script/compile.pl help
    make -f tools/script/compile.mk test

The source-code scripts whose native tool requires a compilation step are
handled by the corresponding language wrapper, for example:

    go run tools/script/compile.go test
    java --source 11 tools/script/compile.java test
    rustc tools/script/compile.rs -o /tmp/compile_rs && /tmp/compile_rs test
    swiftc tools/script/compile.swift -o /tmp/compile_swift && /tmp/compile_swift test
    gfortran tools/script/compile.f -o /tmp/compile_f && /tmp/compile_f test
    fpc -o/tmp/compile_fpc tools/script/compile.fpc && /tmp/compile_fpc test

## Meta build systems

- `CMakeLists.txt` - CMake 3.16+; builds `libcgraph.so`/`libcgraph.a` and
  all test executables, registers them with CTest and provides a
  `distclean` target.
- `meson.build` - Meson project with static/shared libraries and all tests
  registered with `meson test`.
- `compile.ninja` - Ninja build file with `all`, `test`, `clean`,
  `distclean` and `help` targets.
- `compile.mk` - standalone GNU make implementation of the unified target
  interface.
- `xmake.lua`, `premake.lua` - Xmake and Premake build descriptions for the
  same libraries and tests.

The CMake, Meson, Ninja, Premake, Xmake and GNU make build descriptions
discover C sources and tests dynamically instead of keeping a fixed file list.
CMake uses `CONFIGURE_DEPENDS` globs, Meson uses a configure-time scan
(re-run `meson setup` or `--reconfigure` after adding files), Premake/Xmake
scan at generate/build time, and the Ninja file delegates to `compile.py`.

These files are intended to be placed in the repository root (or copied there
by `Makefile.sub`).  They can also be selected through the repository's
`Makefile.mk`, for example:

    make -f Makefile.mk cmake CMD=test
    make -f Makefile.mk meson CMD=all
    make -f Makefile.mk ninja CMD=test
    make -f Makefile.mk make CMD=help

## Cross-platform operations

Wherever the host language provides them, the command-line scripts use native
file APIs and argument-vector process APIs instead of shell command strings:

- File discovery, directory creation/removal and deletion use the language's
  own filesystem functions (for example Python `os.walk`/`shutil`, Perl
  `File::Find`, PHP `opendir`/`unlink`, C/C++ directory APIs, Swift
  `FileManager`, and Java/Kotlin/Scala/Groovy `java.nio`/`java.io`).
- Compiler, archiver and test processes are launched directly from argument
  arrays in C/C++ (`fork`/`execvp`, `_spawnvp`), Perl, Ruby, PHP (`proc_open`
  array form), Python, R (`system2`), OCaml (`Unix.create_process`), Swift
  (`Process` with PATH lookup), Raku (`run`), V (`os.system_args`), and the
  JVM/Go/Rust/D/Zig/Odin/Crystal/Haxe/Julia/Tcl/Pike/FPC/Erlang/Elixir
  scripts, so paths containing spaces are not re-parsed by a shell.
- `compile.mk` uses GNU make recursive wildcards and make-native rules/loops;
  `compile.ninja` delegates discovery and execution to `compile.py`; CMake,
  Meson, Premake and Xmake use their native glob/scan APIs.
- `compile.html` detects the platform and generates either a POSIX shell or
  Windows PowerShell command that invokes the cross-platform `compile.py`.
- `compile.ninja` uses a configurable `python` variable at the top (default
  `python3`; set it to `python` or `py -3` on Windows installations that use
  those launcher names).

Some runtimes only expose string-based process launching.  Lua,
MATLAB/Octave, Scilab, Io, Rebol/Red and NimScript still launch compiler and
test commands through those APIs (their file discovery, directory handling and
test working directories use native APIs).  Standard Fortran has no directory
listing/creation/removal intrinsic, so `compile.f` still uses the host shell for
discovery, `mkdir`/`rmdir` and changing into the test directory, while file
deletion uses native Fortran I/O.  Shell
scripts (`compile.sh`, `compile.zsh`, ...) inherently depend on their shell;
`compile.bat`/`compile.ps1` are native Windows scripts.  `compile.vsh`
requires a V version with `os.system_args` (V 0.5.3 or newer).

## Notes

- `compile.html` is a self-contained browser/JavaScript build-plan helper
  (its generated plans invoke `compile.py`), `compile.bkl` is a
  Bakefile template and `compile.wa` is a Wa template; these formats do not
  provide a native process execution API and therefore expose their purpose
  and usage instead of silently succeeding.  Bakefile 1.x itself has no
  recursive wildcard source support, so `compile.bkl` keeps an explicit
  generated list; use the command-line scripts when files change frequently.
- `run-tests.sh` is the lightweight CI entry point.  It builds all sources
  directly in a temporary directory and runs every test without depending on
  generated autotools files.
