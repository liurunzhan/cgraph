#!/usr/bin/lua

-- Date : 2022-07-01
-- A script to compile Library cgraph in Unix-like and Windows Platforms
-- gets source files iteratively from Directory src
-- Standard Lua only provides string-based os.execute for processes; file and
-- directory operations use native Lua/LuaFileSystem APIs.

require("package")
require('string')
require('os')
require('table')

-- Needs a third party library---luafilesystem, installed by "luarocks install luafilesystem"
require('lfs')

PSEP = string.sub(package.config, 1, 1)

PRO = "cgraph"
DIR = "."
INC = DIR .. PSEP .. "include"
SRC = DIR .. PSEP .. "src"
SRC_TYPE = SRC .. PSEP .. "type"
TST = DIR .. PSEP .. "tests"
LIB = DIR .. PSEP .. "lib"

function env_or(name, default)
  local value = os.getenv(name)
  if value == nil or value == "" then
    return default
  end
  return value
end

CC = env_or("CC", "cc")
AR = env_or("AR", "ar")
MODE = env_or("MODE", "debug")
CSFLAGS = env_or("CSFLAGS", "-shared")
ARFLAGS = env_or("ARFLAGS", "-rcs")
EXTRA_CFLAGS = env_or("CFLAGS", "")

CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if EXTRA_CFLAGS ~= "" then
  CFLAGS = CFLAGS .. " " .. EXTRA_CFLAGS
end
if CC ~= "tcc" then
  CFLAGS = CFLAGS .. " -pedantic-errors"
end
if MODE == "debug" then
  CFLAGS = CFLAGS .. " -g -DDEBUG -O0"
elseif MODE == "release" then
  CFLAGS = CFLAGS .. " -O2"
end

if PSEP == "\\" then
  LIBSHARED = LIB .. PSEP .. "lib" .. PRO .. ".dll"
  LIBSTATIC = LIB .. PSEP .. "lib" .. PRO .. ".lib"
  TSTSUFFIX = ".exe"
  EXEPREFIX = ""
else
  LIBSHARED = LIB .. PSEP .. "lib" .. PRO .. ".so"
  LIBSTATIC = LIB .. PSEP .. "lib" .. PRO .. ".a"
  TSTSUFFIX = ""
  EXEPREFIX = "./"
end

-- source files
function find_cfiles(base, files)
  for item in lfs.dir(base) do
    if item ~= "." and item ~= ".." and string.sub(item, 1, 1) ~= "." then
      local subpath = base .. PSEP .. item
      local attr = lfs.attributes(subpath)
      if attr ~= nil and attr.mode == "directory" then
        find_cfiles(subpath, files)
      elseif attr ~= nil and attr.mode == "file" and string.match(item, "%.c$") then
        table.insert(files, subpath)
      end
    end
  end
  return files
end

CFILES = find_cfiles(SRC, {})
table.sort(CFILES)
TSTFILES = find_cfiles(TST, {})
table.sort(TSTFILES)

function command_succeeded(result)
  if result == true then
    return true
  end
  return result == 0
end

function run_command(cmd)
  return command_succeeded(os.execute(cmd))
end

function remove_file(path)
  os.remove(path)
end

function remove_tree(path)
  local mode = lfs.attributes(path, "mode")
  if mode == nil then
    return
  end
  if mode == "directory" then
    for item in lfs.dir(path) do
      if item ~= "." and item ~= ".." then
        remove_tree(path .. PSEP .. item)
      end
    end
    lfs.rmdir(path)
  else
    os.remove(path)
  end
end

function build_library()
  if lfs.attributes(LIB, "mode") ~= "directory" then
    lfs.mkdir(LIB)
  end
  local ofiles = {}
  for _, file in ipairs(CFILES) do
    local obj = string.gsub(file, "%.c$", ".o")
    local dep = string.gsub(file, "%.c$", ".d")
    print(string.format("compile %s to %s", file, obj))
    local cmd = string.format("%s %s -I%s -I%s -c %s -o %s -MD -MF %s", CC, CFLAGS, INC, SRC_TYPE, file, obj, dep)
    if not run_command(cmd) then
      return false
    end
    table.insert(ofiles, obj)
  end
  print(string.format("compile %s", LIBSHARED))
  local cmd = string.format("%s %s -o %s %s -lm", CC, CSFLAGS, LIBSHARED, table.concat(ofiles, " "))
  if not run_command(cmd) then
    return false
  end
  print(string.format("compile %s", LIBSTATIC))
  remove_file(LIBSTATIC)
  cmd = string.format("%s %s %s %s", AR, ARFLAGS, LIBSTATIC, table.concat(ofiles, " "))
  if not run_command(cmd) then
    return false
  end
  return true
end

function build_tests()
  local failed = false
  local built = {}
  for _, file in ipairs(TSTFILES) do
    local target = string.gsub(file, "%.c$", TSTSUFFIX)
    print(string.format("compile %s to %s", file, target))
    local link
    if string.find(CC, "tcc", 1, true) then
      link = LIBSTATIC .. " -lm"
    else
      link = "-L" .. LIB .. " -static -l" .. PRO .. " -lm"
    end
    local cmd = string.format("%s %s -I%s -I%s -o %s %s %s", CC, CFLAGS, INC, SRC_TYPE, target, file, link)
    if run_command(cmd) then
      table.insert(built, target)
    else
      failed = true
    end
  end
  local olddir = lfs.currentdir()
  for _, target in ipairs(built) do
    local dir, name = string.match(target, "^(.*)[/\\]([^/\\]+)$")
    if dir == nil then
      dir = "."
      name = target
    end
    print(string.format("test %s", target))
    if lfs.chdir(dir) then
      if not run_command(EXEPREFIX .. name) then
        failed = true
      end
      lfs.chdir(olddir)
    else
      failed = true
    end
  end
  return not failed
end

function clean_files()
  for _, file in ipairs(CFILES) do
    local obj = string.gsub(file, "%.c$", ".o")
    local dep = string.gsub(file, "%.c$", ".d")
    print(string.format("clean %s", obj))
    remove_file(obj)
    print(string.format("clean %s", dep))
    remove_file(dep)
  end
  print(string.format("clean %s", LIBSHARED))
  remove_file(LIBSHARED)
  print(string.format("clean %s", LIBSTATIC))
  remove_file(LIBSTATIC)
  for _, file in ipairs(TSTFILES) do
    local target = string.gsub(file, "%.c$", TSTSUFFIX)
    print(string.format("clean %s", target))
    remove_file(target)
  end
end

function print_help(program)
  print(program .. " <target>")
  print("<target>: ")
  print("                    compile cgraph")
  print("          all       compile cgraph")
  print("          test      test cgraph")
  print("          clean     clean all the generated files")
  print("          distclean clean all the generated files and directories")
  print("          help      commands to this program")
end

local target = arg[1] or "all"
if target == "all" then
  if not build_library() then os.exit(1) end
elseif target == "test" then
  if not build_library() then os.exit(1) end
  if not build_tests() then os.exit(1) end
elseif target == "clean" then
  clean_files()
elseif target == "distclean" then
  clean_files()
  print(string.format("clean %s", LIB))
  remove_tree(LIB)
elseif target == "help" or target == "--help" or target == "-h" then
  print_help(arg[0])
else
  print(target .. " is an unsupported command")
  print("use \"" .. arg[0] .. " help\" to know all supported commands")
  os.exit(1)
end
