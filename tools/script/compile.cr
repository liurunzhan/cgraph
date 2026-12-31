#!/usr/bin/crystal

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

require "fileutils"

PRO = "cgraph"
INC = "include"
SRC = "src"
SRC_TYPE = "src/type"
TST = "tests"
LIB = "lib"

def env_or(name : String, default : String) : String
  value = ENV[name]?
  if value.nil? || value.empty?
    default
  else
    value
  end
end

CC = env_or("CC", "cc")
AR = env_or("AR", "ar")
MODE = env_or("MODE", "debug")
CSFLAGS = env_or("CSFLAGS", "-shared").split
ARFLAGS = env_or("ARFLAGS", "-rcs").split

{% if flag?(:windows) %}
  LIBSHARED = File.join(LIB, "lib#{PRO}.dll")
  LIBSTATIC = File.join(LIB, "lib#{PRO}.lib")
  TEST_EXT = ".exe"
{% else %}
  LIBSHARED = File.join(LIB, "lib#{PRO}.so")
  LIBSTATIC = File.join(LIB, "lib#{PRO}.a")
  TEST_EXT = ""
{% end %}

CFLAGS = begin
  flags = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
  extra = env_or("CFLAGS", "")
  flags = "#{flags} #{extra}" unless extra.empty?
  flags = "#{flags} -pedantic-errors" unless File.basename(CC).downcase.includes?("tcc")
  if MODE == "debug"
    flags = "#{flags} -g -DDEBUG -O0"
  elsif MODE == "release"
    flags = "#{flags} -O2"
  end
  flags.split
end

def collect_c(dir : String, files : Array(String)) : Nil
  Dir.each_child(dir) do |entry|
    next if entry.starts_with?(".")
    path = File.join(dir, entry)
    if File.directory?(path)
      collect_c(path, files)
    elsif File.file?(path) && entry.ends_with?(".c")
      files << path
    end
  end
end

def find_c(root : String) : Array(String)
  files = [] of String
  collect_c(root, files)
  files.sort
end

def run_cmd(command : String, args : Array(String), dir : String? = nil) : Bool
  status = Process.run(
    command,
    args,
    input: Process::Redirect::Inherit,
    output: Process::Redirect::Inherit,
    error: Process::Redirect::Inherit,
    chdir: dir
  )
  status.success?
end

def test_target(file : String) : String
  file[0, file.size - 2] + TEST_EXT
end

def build_library : Bool
  FileUtils.mkdir_p(LIB)
  objects = [] of String
  find_c(SRC).each do |file|
    obj = file[0, file.size - 2] + ".o"
    dep = file[0, file.size - 2] + ".d"
    puts "compile #{file} to #{obj}"
    args = CFLAGS + ["-I#{INC}", "-I#{SRC_TYPE}", "-c", file, "-o", obj, "-MD", "-MF", dep]
    return false unless run_cmd(CC, args)
    objects << obj
  end
  puts "compile #{LIBSHARED}"
  return false unless run_cmd(CC, CSFLAGS + ["-o", LIBSHARED] + objects + ["-lm"])
  puts "compile #{LIBSTATIC}"
  File.delete(LIBSTATIC) if File.exists?(LIBSTATIC)
  run_cmd(AR, ARFLAGS + [LIBSTATIC] + objects)
end

def run_tests : Bool
  failed = false
  compiled = [] of String
  find_c(TST).each do |file|
    target = test_target(file)
    puts "compile #{file} to #{target}"
    args = CFLAGS + ["-I#{INC}", "-I#{SRC_TYPE}", "-o", target, file]
    if File.basename(CC).downcase.includes?("tcc")
      args << LIBSTATIC
    else
      args << "-L#{LIB}"
      args << "-static"
      args << "-l#{PRO}"
    end
    args << "-lm"
    if run_cmd(CC, args)
      compiled << target
    else
      failed = true
    end
  end
  compiled.each do |target|
    puts "test #{target}"
    executable = File.expand_path(File.basename(target), TST)
    failed = true unless run_cmd(executable, [] of String, TST)
  end
  !failed
end

def clean_files : Nil
  find_c(SRC).each do |file|
    obj = file[0, file.size - 2] + ".o"
    dep = file[0, file.size - 2] + ".d"
    puts "clean #{obj}"
    File.delete(obj) if File.exists?(obj)
    puts "clean #{dep}"
    File.delete(dep) if File.exists?(dep)
  end
  puts "clean #{LIBSHARED}"
  File.delete(LIBSHARED) if File.exists?(LIBSHARED)
  puts "clean #{LIBSTATIC}"
  File.delete(LIBSTATIC) if File.exists?(LIBSTATIC)
  find_c(TST).each do |file|
    target = test_target(file)
    puts "clean #{target}"
    File.delete(target) if File.exists?(target)
  end
end

def distclean : Nil
  clean_files
  puts "clean #{LIB}"
  FileUtils.rm_rf(LIB) if Dir.exists?(LIB)
end

def print_help(program : String) : Nil
  puts "#{program} <target>"
  puts "<target>: "
  puts "                    compile cgraph"
  puts "          all       compile cgraph"
  puts "          test      test cgraph"
  puts "          clean     clean all the generated files"
  puts "          distclean clean all the generated files and directories"
  puts "          help      commands to this program"
end

target = ARGV.size > 0 ? ARGV[0] : "all"
case target
when "all"
  exit 1 unless build_library
when "test"
  exit 1 unless build_library
  exit 1 unless run_tests
when "clean"
  clean_files
when "distclean"
  distclean
when "help", "--help", "-h"
  print_help(PROGRAM_NAME)
else
  puts "#{target} is an unsupported command"
  puts "use \"#{PROGRAM_NAME} help\" to know all supported commands"
  exit 1
end
