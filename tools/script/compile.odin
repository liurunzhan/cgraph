#!/usr/bin/env -S odin run

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

package compile

import "core:fmt"
import "core:os"
import "core:slice"
import "core:strings"

PRO :: "cgraph"
INC :: "include"
SRC :: "src"
SRC_TYPE :: "src/type"
TST :: "tests"
LIB :: "lib"

when ODIN_OS == .Windows {
  LIBSHARED :: "lib/libcgraph.dll"
  LIBSTATIC :: "lib/libcgraph.lib"
} else {
  LIBSHARED :: "lib/libcgraph.so"
  LIBSTATIC :: "lib/libcgraph.a"
}

Config :: struct {
  cc: string,
  ar: string,
  cflags: []string,
  csflags: []string,
  arflags: []string,
  is_tcc: bool,
}

env_or :: proc(name, default: string) -> string {
  value := os.get_env(name, context.allocator)
  if len(value) == 0 {
    return default
  }
  return value
}

basename :: proc(path: string) -> string {
  start := 0
  for i in 0..<len(path) {
    if path[i] == '/' || path[i] == '\\' {
      start = i + 1
    }
  }
  return path[start:]
}

is_tcc :: proc(cc: string) -> bool {
  base := basename(cc)
  lower := strings.to_lower(base)
  return strings.contains(lower, "tcc")
}

init_config :: proc() -> Config {
  cfg: Config
  cfg.cc = env_or("CC", "cc")
  cfg.ar = env_or("AR", "ar")
  mode := env_or("MODE", "debug")
  cfg.is_tcc = is_tcc(cfg.cc)
  flags := "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
  extra := env_or("CFLAGS", "")
  if len(extra) > 0 {
    flags = fmt.aprintf("%s %s", flags, extra)
  }
  if !cfg.is_tcc {
    flags = fmt.aprintf("%s -pedantic-errors", flags)
  }
  if mode == "debug" {
    flags = fmt.aprintf("%s -g -DDEBUG -O0", flags)
  } else if mode == "release" {
    flags = fmt.aprintf("%s -O2", flags)
  }
  cfg.cflags = strings.fields(flags)
  cfg.csflags = strings.fields(env_or("CSFLAGS", "-shared"))
  cfg.arflags = strings.fields(env_or("ARFLAGS", "-rcs"))
  return cfg
}

run_command :: proc(args: []string, work_dir := "") -> bool {
  desc := os.Process_Desc{
    command = args,
    working_dir = work_dir,
    stdin = os.stdin,
    stdout = os.stdout,
    stderr = os.stderr,
  }
  process, err := os.process_start(desc)
  if err != nil {
    fmt.eprintfln("failed to run %s: %v", args[0], err)
    return false
  }
  state, wait_err := os.process_wait(process)
  if wait_err != nil {
    fmt.eprintfln("failed to wait for %s: %v", args[0], wait_err)
    return false
  }
  return state.exited && state.exit_code == 0
}

append_all :: proc(dst: ^[dynamic]string, items: []string) {
  for item in items {
    append(dst, item)
  }
}

collect_c :: proc(dir_path: string, files: ^[dynamic]string) -> os.Error {
  infos, err := os.read_all_directory_by_path(dir_path, context.allocator)
  if err != nil {
    return err
  }
  for info in infos {
    if len(info.name) == 0 || info.name[0] == '.' {
      continue
    }
    child := fmt.aprintf("%s/%s", dir_path, info.name)
    if info.type == .Directory {
      sub_err := collect_c(child, files)
      if sub_err != nil {
        return sub_err
      }
    } else if info.type == .Regular && strings.has_suffix(info.name, ".c") {
      append(files, child)
    }
  }
  return nil
}

string_less :: proc(a, b: string) -> bool {
  return strings.compare(a, b) < 0
}

find_c :: proc(root: string) -> ([]string, os.Error) {
  files := make([dynamic]string)
  err := collect_c(root, &files)
  if err != nil {
    return nil, err
  }
  slice.sort_by(files[:], string_less)
  return files[:], nil
}

test_target :: proc(file: string) -> string {
  stem := file[:len(file) - 2]
  when ODIN_OS == .Windows {
    return fmt.aprintf("%s.exe", stem)
  } else {
    return stem
  }
}

build_library :: proc(cfg: ^Config) -> bool {
  if err := os.mkdir_all(LIB); err != nil {
    fmt.eprintfln("failed to create %s: %v", LIB, err)
    return false
  }
  files, err := find_c(SRC)
  if err != nil {
    fmt.eprintfln("failed to read %s: %v", SRC, err)
    return false
  }
  objects := make([dynamic]string)
  for file in files {
    stem := file[:len(file) - 2]
    obj := fmt.aprintf("%s.o", stem)
    dep := fmt.aprintf("%s.d", stem)
    fmt.printf("compile %s to %s\n", file, obj)
    argv := make([dynamic]string)
    append(&argv, cfg.cc)
    append_all(&argv, cfg.cflags)
    append(&argv, "-Iinclude")
    append(&argv, "-Isrc/type")
    append(&argv, "-c")
    append(&argv, file)
    append(&argv, "-o")
    append(&argv, obj)
    append(&argv, "-MD")
    append(&argv, "-MF")
    append(&argv, dep)
    if !run_command(argv[:]) {
      return false
    }
    append(&objects, obj)
  }
  fmt.printf("compile %s\n", LIBSHARED)
  shared_argv := make([dynamic]string)
  append(&shared_argv, cfg.cc)
  append_all(&shared_argv, cfg.csflags)
  append(&shared_argv, "-o")
  append(&shared_argv, LIBSHARED)
  append_all(&shared_argv, objects[:])
  append(&shared_argv, "-lm")
  if !run_command(shared_argv[:]) {
    return false
  }
  fmt.printf("compile %s\n", LIBSTATIC)
  if os.exists(LIBSTATIC) {
    os.remove(LIBSTATIC)
  }
  static_argv := make([dynamic]string)
  append(&static_argv, cfg.ar)
  append_all(&static_argv, cfg.arflags)
  append(&static_argv, LIBSTATIC)
  append_all(&static_argv, objects[:])
  return run_command(static_argv[:])
}

run_tests :: proc(cfg: ^Config) -> bool {
  files, err := find_c(TST)
  if err != nil {
    fmt.eprintfln("failed to read %s: %v", TST, err)
    return false
  }
  failed := false
  compiled := make([dynamic]string)
  cwd, cwd_err := os.get_working_directory(context.allocator)
  for file in files {
    target := test_target(file)
    fmt.printf("compile %s to %s\n", file, target)
    argv := make([dynamic]string)
    append(&argv, cfg.cc)
    append_all(&argv, cfg.cflags)
    append(&argv, "-Iinclude")
    append(&argv, "-Isrc/type")
    append(&argv, "-o")
    append(&argv, target)
    append(&argv, file)
    if cfg.is_tcc {
      append(&argv, LIBSTATIC)
    } else {
      append(&argv, "-Llib")
      append(&argv, "-static")
      append(&argv, "-lcgraph")
    }
    append(&argv, "-lm")
    if run_command(argv[:]) {
      append(&compiled, target)
    } else {
      failed = true
    }
  }
  for target in compiled {
    fmt.printf("test %s\n", target)
    command := target
    if cwd_err == nil {
      command = fmt.aprintf("%s/%s", cwd, target)
    } else {
      when ODIN_OS != .Windows {
        command = fmt.aprintf("./%s", basename(target))
      }
    }
    run_argv := []string{command}
    if !run_command(run_argv, TST) {
      failed = true
    }
  }
  return !failed
}

clean_files :: proc() -> bool {
  files, err := find_c(SRC)
  if err != nil {
    fmt.eprintfln("failed to read %s: %v", SRC, err)
    return false
  }
  for file in files {
    stem := file[:len(file) - 2]
    obj := fmt.aprintf("%s.o", stem)
    dep := fmt.aprintf("%s.d", stem)
    fmt.printf("clean %s\n", obj)
    if os.exists(obj) {
      os.remove(obj)
    }
    fmt.printf("clean %s\n", dep)
    if os.exists(dep) {
      os.remove(dep)
    }
  }
  fmt.printf("clean %s\n", LIBSHARED)
  if os.exists(LIBSHARED) {
    os.remove(LIBSHARED)
  }
  fmt.printf("clean %s\n", LIBSTATIC)
  if os.exists(LIBSTATIC) {
    os.remove(LIBSTATIC)
  }
  test_files, test_err := find_c(TST)
  if test_err != nil {
    fmt.eprintfln("failed to read %s: %v", TST, test_err)
    return false
  }
  for file in test_files {
    target := test_target(file)
    fmt.printf("clean %s\n", target)
    if os.exists(target) {
      os.remove(target)
    }
  }
  return true
}

distclean :: proc() -> bool {
  if !clean_files() {
    return false
  }
  fmt.printf("clean %s\n", LIB)
  if os.exists(LIB) {
    os.remove_all(LIB)
  }
  return true
}

print_help :: proc(program: string) {
  fmt.printf("%s <target>\n", program)
  fmt.printf("<target>: \n")
  fmt.printf("                    compile cgraph\n")
  fmt.printf("          all       compile cgraph\n")
  fmt.printf("          test      test cgraph\n")
  fmt.printf("          clean     clean all the generated files\n")
  fmt.printf("          distclean clean all the generated files and directories\n")
  fmt.printf("          help      commands to this program\n")
}

main :: proc() {
  cfg := init_config()
  program := "compile.odin"
  target := "all"
  if len(os.args) > 0 {
    program = os.args[0]
  }
  if len(os.args) > 1 {
    target = os.args[1]
  }
  if target == "all" {
    if !build_library(&cfg) {
      os.exit(1)
    }
  } else if target == "test" {
    if !build_library(&cfg) {
      os.exit(1)
    }
    if !run_tests(&cfg) {
      os.exit(1)
    }
  } else if target == "clean" {
    if !clean_files() {
      os.exit(1)
    }
  } else if target == "distclean" {
    if !distclean() {
      os.exit(1)
    }
  } else if target == "help" || target == "--help" || target == "-h" {
    print_help(program)
  } else {
    fmt.printf("%s is an unsupported command\n", target)
    fmt.printf("use \"%s help\" to know all supported commands\n", program)
    os.exit(1)
  }
}
