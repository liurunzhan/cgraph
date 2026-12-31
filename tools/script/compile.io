#!/usr/bin/env io

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src
# Io's System.system only accepts a command string; file and directory
# operations use Io's native File/Directory APIs.

PRO := "cgraph"
INC := "include"
SRC := Directory clone setPath("src")
SRC_TYPE := "src/type"
TST := Directory clone setPath("tests")
LIB := "lib"

CC := System getEnvironmentVariable("CC")
if(CC == nil) then(CC := "cc")
if(CC == "") then(CC := "cc")

AR := System getEnvironmentVariable("AR")
if(AR == nil) then(AR := "ar")
if(AR == "") then(AR := "ar")

CSFLAGS := System getEnvironmentVariable("CSFLAGS")
if(CSFLAGS == nil) then(CSFLAGS := "-shared")
if(CSFLAGS == "") then(CSFLAGS := "-shared")

ARFLAGS := System getEnvironmentVariable("ARFLAGS")
if(ARFLAGS == nil) then(ARFLAGS := "-rcs")
if(ARFLAGS == "") then(ARFLAGS := "-rcs")

isTcc := CC containsSeq("tcc")

CFLAGS := "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
extraCFLAGS := System getEnvironmentVariable("CFLAGS")
if(extraCFLAGS == nil) then(extraCFLAGS := "")
if(extraCFLAGS != "") then(CFLAGS := CFLAGS .. " " .. extraCFLAGS)
if(isTcc == false) then(CFLAGS := CFLAGS .. " -pedantic-errors")

MODE := System getEnvironmentVariable("MODE")
if(MODE == nil) then(MODE := "debug")
if(MODE == "") then(MODE := "debug")
if(MODE == "debug") then(
  CFLAGS := CFLAGS .. " -g -DDEBUG -O0"
) elseif(MODE == "release") then(
  CFLAGS := CFLAGS .. " -O2"
)

isWindows := (System platform asLowercase == "windows")
LIBSHARED := "lib/lib#{PRO}.so" interpolate
LIBSTATIC := "lib/lib#{PRO}.a" interpolate
TESTEXT := ""
if(isWindows) then(
  LIBSHARED := "lib/lib#{PRO}.dll" interpolate
  LIBSTATIC := "lib/lib#{PRO}.lib" interpolate
  TESTEXT := ".exe"
)

# collect all C source files recursively, ignoring hidden files
rawCFiles := SRC recursiveFilesOfTypes(".c")
collectedCFiles := list()
rawCFiles foreach(file,
  filePath := file path
  if((file name beginsWithSeq(".")) == false) then(
    if((filePath containsSeq("/.")) == false) then(
      collectedCFiles append(filePath)
    )
  )
)
CFILES := collectedCFiles sort

rawTSTFiles := TST recursiveFilesOfTypes(".c")
collectedTSTFiles := list()
rawTSTFiles foreach(file,
  filePath := file path
  if((file name beginsWithSeq(".")) == false) then(
    if((filePath containsSeq("/.")) == false) then(
      collectedTSTFiles append(filePath)
    )
  )
)
TSTFILES := collectedTSTFiles sort

buildLibrary := method(cc, cflags, csflags, ar, arflags, inc, srcType, lib, libShared, libStatic, files,
  libDir := Directory clone setPath(lib)
  libDir create
  objects := list()
  failed := false
  files foreach(file,
    if(failed == false) then(
      obj := file asMutable replaceSeq(".c", ".o")
      dep := file asMutable replaceSeq(".c", ".d")
      "compile #{file} to #{obj}" interpolate println
      cmd := "#{cc} #{cflags} -I#{inc} -I#{srcType} -c #{file} -o #{obj} -MD -MF #{dep}" interpolate
      result := System system(cmd)
      if(result != 0) then(
        failed = true
      ) else(
        objects append(obj)
      )
    )
  )
  if(failed == false) then(
    "compile #{libShared}" interpolate println
    objectList := objects join(" ")
    cmd := "#{cc} #{csflags} -o #{libShared} #{objectList} -lm" interpolate
    result := System system(cmd)
    if(result != 0) then(failed = true)
  )
  if(failed == false) then(
    "compile #{libStatic}" interpolate println
    if(libStatic asFile exists) then(libStatic asFile remove)
    objectList := objects join(" ")
    cmd := "#{ar} #{arflags} #{libStatic} #{objectList}" interpolate
    result := System system(cmd)
    if(result != 0) then(failed = true)
  )
  if(failed) then(System exit(1))
)

runTests := method(cc, cflags, isTcc, inc, srcType, lib, pro, libStatic, testExt, tst, files,
  status := 0
  compiled := list()
  files foreach(file,
    target := file asMutable replaceSeq(".c", testExt)
    "compile #{file} to #{target}" interpolate println
    result := 0
    if(isTcc) then(
      result = System system("#{cc} #{cflags} -I#{inc} -I#{srcType} -o #{target} #{file} #{libStatic} -lm" interpolate)
    ) else(
      result = System system("#{cc} #{cflags} -I#{inc} -I#{srcType} -o #{target} #{file} -L#{lib} -static -l#{pro} -lm" interpolate)
    )
    if(result != 0) then(
      status = 1
    ) else(
      compiled append(target)
    )
  )
  oldDir := Directory currentWorkingDirectory
  Directory setCurrentWorkingDirectory(tst)
  prefix := "#{tst}/" interpolate
  runPrefix := "./"
  if(testExt == ".exe") then(runPrefix = "")
  compiled foreach(target,
    name := target asMutable replaceSeq(prefix, "")
    "test #{target}" interpolate println
    result := System system("#{runPrefix}#{name}" interpolate)
    if(result != 0) then(status = 1)
  )
  Directory setCurrentWorkingDirectory(oldDir)
  if(status != 0) then(System exit(1))
)

cleanFiles := method(libShared, libStatic, testExt, files, testFiles,
  files foreach(file,
    obj := file asMutable replaceSeq(".c", ".o")
    dep := file asMutable replaceSeq(".c", ".d")
    "clean #{obj}" interpolate println
    if(obj asFile exists) then(obj asFile remove)
    "clean #{dep}" interpolate println
    if(dep asFile exists) then(dep asFile remove)
  )
  "clean #{libShared}" interpolate println
  if(libShared asFile exists) then(libShared asFile remove)
  "clean #{libStatic}" interpolate println
  if(libStatic asFile exists) then(libStatic asFile remove)
  testFiles foreach(file,
    target := file asMutable replaceSeq(".c", testExt)
    "clean #{target}" interpolate println
    if(target asFile exists) then(target asFile remove)
  )
)

removeTree := method(path,
  dir := Directory clone setPath(path)
  if(dir exists) then(
    files := dir files
    files foreach(file, file remove)
    dirs := dir directories
    dirs foreach(sub, removeTree(sub path))
    dir remove
  )
)

printHelp := method(program,
  "#{program} <target>" interpolate println
  "<target>: " println
  "                    compile cgraph" println
  "          all       compile cgraph" println
  "          test      test cgraph" println
  "          clean     clean all the generated files" println
  "          distclean clean all the generated files and directories" println
  "          help      commands to this program" println
)

args := System args
target := "all"
if(args size > 1) then(target = args at(1))

if(target == "all") then(
  buildLibrary(CC, CFLAGS, CSFLAGS, AR, ARFLAGS, INC, SRC_TYPE, LIB, LIBSHARED, LIBSTATIC, CFILES)
) elseif(target == "test") then(
  buildLibrary(CC, CFLAGS, CSFLAGS, AR, ARFLAGS, INC, SRC_TYPE, LIB, LIBSHARED, LIBSTATIC, CFILES)
  runTests(CC, CFLAGS, isTcc, INC, SRC_TYPE, LIB, PRO, LIBSTATIC, TESTEXT, TST path, TSTFILES)
) elseif(target == "clean") then(
  cleanFiles(LIBSHARED, LIBSTATIC, TESTEXT, CFILES, TSTFILES)
) elseif(target == "distclean") then(
  cleanFiles(LIBSHARED, LIBSTATIC, TESTEXT, CFILES, TSTFILES)
  "clean #{LIB}" interpolate println
  removeTree(LIB)
) elseif(target == "help") then(
  printHelp(args at(0))
) elseif(target == "--help") then(
  printHelp(args at(0))
) elseif(target == "-h") then(
  printHelp(args at(0))
) else(
  "#{target} is an unsupported command" interpolate println
  "use \"#{args at(0)} help\" to know all supported commands" interpolate println
  System exit(1)
)
