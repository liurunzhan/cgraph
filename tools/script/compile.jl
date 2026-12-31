#!/usr/bin/julia

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

PRO = "cgraph"

# directory tree
INC = "include"
SRC = "src"
SRC_TYPE = joinpath(SRC, "type")
TST = "tests"
LIB = "lib"

# compiler configuration
function env_or(name, default)
  value = get(ENV, name, "")
  return isempty(value) ? default : value
end

function split_words(value)
  text = strip(value)
  return isempty(text) ? String[] : String.(split(text))
end

CC = env_or("CC", "cc")
AR = env_or("AR", "ar")
MODE = env_or("MODE", "debug")
CSFLAGS = env_or("CSFLAGS", "-shared")
ARFLAGS = env_or("ARFLAGS", "-rcs")

cc_words = split_words(CC)
ar_words = split_words(AR)
is_tcc = occursin("tcc", basename(cc_words[1]))

CFLAGS = String["-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline"]
append!(CFLAGS, split_words(env_or("CFLAGS", "")))
if !is_tcc
  push!(CFLAGS, "-pedantic-errors")
end
if MODE == "debug"
  append!(CFLAGS, ["-g", "-DDEBUG", "-O0"])
elseif MODE == "release"
  push!(CFLAGS, "-O2")
end

CSFLAGS = split_words(CSFLAGS)
ARFLAGS = split_words(ARFLAGS)

is_windows = Sys.iswindows()
if is_windows
  # target files
  LIBSHARED = joinpath(LIB, "lib$PRO.dll")
  LIBSTATIC = joinpath(LIB, "lib$PRO.lib")
  # test files
  TESTEXT = ".exe"
else
  # target files
  LIBSHARED = joinpath(LIB, "lib$PRO.so")
  LIBSTATIC = joinpath(LIB, "lib$PRO.a")
  # test files
  TESTEXT = ""
end

# get all C source files recursively, ignoring hidden files
function find_c_files(root)
  files = String[]
  if !isdir(root)
    return files
  end
  for (dir, dirs, names) in walkdir(root)
    filter!(d -> !startswith(d, "."), dirs)
    for name in names
      if !startswith(name, ".") && endswith(name, ".c")
        push!(files, joinpath(dir, name))
      end
    end
  end
  sort!(files)
  return files
end

CFILES = find_c_files(SRC)
TSTFILES = find_c_files(TST)

function run_ok(words, args)
  try
    process = run(ignorestatus(Cmd(vcat(words, args))))
    return success(process)
  catch err
    println(stderr, "failed to run command: ", err)
    return false
  end
end

function run_in_dir(words, args, dir)
  try
    process = run(ignorestatus(Cmd(Cmd(vcat(words, args)); dir=dir)))
    return success(process)
  catch err
    println(stderr, "failed to run command: ", err)
    return false
  end
end

function build_library()
  mkpath(LIB)
  ofiles = String[]
  for file in CFILES
    obj = replace(file, r"\.c$" => ".o")
    dep = replace(file, r"\.c$" => ".d")
    println("compile $file to $obj")
    args = vcat(CFLAGS, ["-I$INC", "-I$SRC_TYPE", "-c", file, "-o", obj, "-MD", "-MF", dep])
    if !run_ok(cc_words, args)
      return false
    end
    push!(ofiles, obj)
  end
  println("compile $LIBSHARED")
  if !run_ok(cc_words, vcat(CSFLAGS, ["-o", LIBSHARED], ofiles, ["-lm"]))
    return false
  end
  println("compile $LIBSTATIC")
  rm(LIBSTATIC, force=true)
  return run_ok(ar_words, vcat(ARFLAGS, [LIBSTATIC], ofiles))
end

function test_target(file)
  return replace(file, r"\.c$" => TESTEXT)
end

function build_test(file, target)
  println("compile $file to $target")
  args = vcat(CFLAGS, ["-I$INC", "-I$SRC_TYPE", "-o", target, file])
  if is_tcc
    args = vcat(args, [LIBSTATIC, "-lm"])
  else
    args = vcat(args, ["-L$LIB", "-static", "-l$PRO", "-lm"])
  end
  return run_ok(cc_words, args)
end

function run_tests()
  status = 0
  compiled = String[]
  for file in TSTFILES
    target = test_target(file)
    if build_test(file, target)
      push!(compiled, target)
    else
      status = 1
    end
  end
  for target in compiled
    println("test $target")
    if !run_in_dir([abspath(target)], String[], TST)
      status = 1
    end
  end
  return status == 0
end

function clean_files()
  for file in CFILES
    obj = replace(file, r"\.c$" => ".o")
    dep = replace(file, r"\.c$" => ".d")
    println("clean $obj")
    rm(obj, force=true)
    println("clean $dep")
    rm(dep, force=true)
  end
  println("clean $LIBSHARED")
  rm(LIBSHARED, force=true)
  println("clean $LIBSTATIC")
  rm(LIBSTATIC, force=true)
  for file in TSTFILES
    target = test_target(file)
    println("clean $target")
    rm(target, force=true)
  end
end

function print_help(program)
  println("$program <target>")
  println("<target>: ")
  println("                    compile cgraph")
  println("          all       compile cgraph")
  println("          test      test cgraph")
  println("          clean     clean all the generated files")
  println("          distclean clean all the generated files and directories")
  println("          help      commands to this program")
end

program = PROGRAM_FILE
target = length(ARGS) == 0 ? "all" : ARGS[1]

if target == "all"
  if !build_library()
    exit(1)
  end
elseif target == "test"
  if !build_library()
    exit(1)
  end
  if !run_tests()
    exit(1)
  end
elseif target == "clean"
  clean_files()
elseif target == "distclean"
  clean_files()
  println("clean $LIB")
  rm(LIB, recursive=true, force=true)
elseif target == "help" || target == "--help" || target == "-h"
  print_help(program)
else
  println("$target is an unsupported command")
  println("use \"$program help\" to know all supported commands")
  exit(1)
end
