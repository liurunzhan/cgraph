#!/usr/bin/ruby -w

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

require 'fileutils'
require 'rbconfig'

def env_or(name, default)
  value = ENV[name]
  (value.nil? || value.empty?) ? default : value
end

def split_args(value)
  args = []
  token = ""
  has_value = false
  quote = ""
  i = 0
  while i < value.length
    ch = value[i]
    if quote != ""
      if ch == quote
        quote = ""
      elsif ch == "\\" && quote == '"' && i + 1 < value.length &&
            (value[i + 1] == '"' || value[i + 1] == "\\")
        i += 1
        token << value[i]
      else
        token << ch
      end
    elsif ch == '"' || ch == "'"
      quote = ch
      has_value = true
    elsif ch =~ /\s/
      if has_value
        args << token
        token = ""
        has_value = false
      end
    else
      token << ch
      has_value = true
    end
    i += 1
  end
  args << token if has_value
  args
end

$PRO = "cgraph"
$DIR = "."
$INC = File.join($DIR, "include")
$SRC = File.join($DIR, "src")
$SRC_TYPE = File.join($SRC, "type")
$TST = File.join($DIR, "tests")
$LIB = File.join($DIR, "lib")

$CC = env_or("CC", "cc")
$AR = env_or("AR", "ar")
$MODE = env_or("MODE", "debug")
$CSFLAGS = env_or("CSFLAGS", "-shared")
$ARFLAGS = env_or("ARFLAGS", "-rcs")
$EXTRA_CFLAGS = env_or("CFLAGS", "")

$CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
$CFLAGS += " #{$EXTRA_CFLAGS}" unless $EXTRA_CFLAGS.empty?
$CFLAGS += " -pedantic-errors" unless $CC == "tcc"
if $MODE == "debug" then
  $CFLAGS += " -g -DDEBUG -O0"
elsif $MODE == "release" then
  $CFLAGS += " -O2"
end

$CC_ARGS = split_args($CC)
$AR_ARGS = split_args($AR)
$CFLAG_ARGS = split_args($CFLAGS)
$CSFLAG_ARGS = split_args($CSFLAGS)
$ARFLAG_ARGS = split_args($ARFLAGS)

# source files
def find_cfiles(base)
  Dir.glob(File.join(base, "**", "*.c")).select do |path|
    path.split(File::SEPARATOR).none? { |part| part.start_with?(".") && part != "." && part != ".." }
  end.sort
end

$CFILES = find_cfiles($SRC)
$TSTFILES = find_cfiles($TST)

if RbConfig::CONFIG["host_os"] == "mswin" || RbConfig::CONFIG["host_os"] == "mingw"
  # target files
  $LIBSHARED = File.join($LIB, "lib#{$PRO}.dll")
  $LIBSTATIC = File.join($LIB, "lib#{$PRO}.lib")
  # test files
  $TSTSUFFIX = ".exe"
else
  # target files
  $LIBSHARED = File.join($LIB, "lib#{$PRO}.so")
  $LIBSTATIC = File.join($LIB, "lib#{$PRO}.a")
  # test files
  $TSTSUFFIX = ""
end

def run_command(argv)
  system(*argv)
  !$?.nil? && $?.success?
end

def remove_file(path)
  File.delete(path) if File.exist?(path) || File.symlink?(path)
end

def build_library
  FileUtils.mkdir_p($LIB)
  ofiles = []
  $CFILES.each do |file|
    obj = file.sub(/\.c$/, ".o")
    dep = file.sub(/\.c$/, ".d")
    puts("compile #{file} to #{obj}")
    cmd = $CC_ARGS + $CFLAG_ARGS + [
      "-I#{$INC}", "-I#{$SRC_TYPE}", "-c", file, "-o", obj, "-MD", "-MF", dep
    ]
    return false unless run_command(cmd)
    ofiles << obj
  end
  puts("compile #{$LIBSHARED}")
  return false unless run_command($CC_ARGS + $CSFLAG_ARGS + ["-o", $LIBSHARED] + ofiles + ["-lm"])
  puts("compile #{$LIBSTATIC}")
  remove_file($LIBSTATIC)
  return run_command($AR_ARGS + $ARFLAG_ARGS + [$LIBSTATIC] + ofiles)
end

def build_tests
  failed = false
  built = []
  $TSTFILES.each do |file|
    target = file.sub(/\.c$/, $TSTSUFFIX)
    puts("compile #{file} to #{target}")
    link = $CC.include?("tcc") ? [$LIBSTATIC, "-lm"] : ["-L#{$LIB}", "-static", "-l#{$PRO}", "-lm"]
    cmd = $CC_ARGS + $CFLAG_ARGS + [
      "-I#{$INC}", "-I#{$SRC_TYPE}", "-o", target, file
    ] + link
    if run_command(cmd)
      built << target
    else
      failed = true
    end
  end
  built.each do |target|
    name = File.basename(target)
    puts("test #{target}")
    ok = Dir.chdir(File.dirname(target)) do
      exe = File.expand_path(name)
      system([exe, exe])
    end
    failed = true unless ok
  end
  !failed
end

def clean_files
  $CFILES.each do |file|
    obj = file.sub(/\.c$/, ".o")
    dep = file.sub(/\.c$/, ".d")
    puts("clean #{obj}")
    remove_file(obj)
    puts("clean #{dep}")
    remove_file(dep)
  end
  puts("clean #{$LIBSHARED}")
  remove_file($LIBSHARED)
  puts("clean #{$LIBSTATIC}")
  remove_file($LIBSTATIC)
  $TSTFILES.each do |file|
    target = file.sub(/\.c$/, $TSTSUFFIX)
    puts("clean #{target}")
    remove_file(target)
  end
end

args = ARGV
if args.size == 0 || args[0] == "all"
  exit(build_library ? 0 : 1)
elsif args[0] == "test"
  exit 1 unless build_library
  exit 1 unless build_tests
  exit 0
elsif args[0] == "clean"
  clean_files
elsif args[0] == "distclean"
  clean_files
  puts("clean #{$LIB}")
  FileUtils.rm_rf($LIB)
elsif args[0] == "help" || args[0] == "--help" || args[0] == "-h"
  puts("#{$0} <target>")
  puts("<target>: ")
  puts("                    compile cgraph")
  puts("          all       compile cgraph")
  puts("          test      test cgraph")
  puts("          clean     clean all the generated files")
  puts("          distclean clean all the generated files and directories")
  puts("          help      commands to this program")
else
  puts("#{args[0]} is an unsupported command")
  puts("use \"#{$0} help\" to know all supported commands")
  exit 1
end
