#!/usr/bin/nim

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src
# NimScript exec() only accepts a command string; directory changes use
# withDir and compiled Nim runs processes with startProcess/argument arrays.

import std/[os, strutils, strformat, algorithm]

when not defined(nimscript):
  import std/osproc

const
  PRO = "cgraph"
  INC = "include"
  SRC = "src"
  SRC_TYPE = "src/type"
  TST = "tests"
  LIB = "lib"

var
  CC: string
  AR: string
  CFLAGS: seq[string]
  CSFLAGS: seq[string]
  ARFLAGS: seq[string]
  MODE: string
  isTcc: bool
  LIBSHARED: string
  LIBSTATIC: string
  testExt: string

proc envOr(name, default: string): string =
  let value = getEnv(name, default)
  if value.len == 0: default else: value

proc makeDir(path: string) =
  when defined(nimscript):
    if not dirExists(path):
      mkDir(path)
  else:
    if not dirExists(path):
      createDir(path)

proc removeFileIfExists(path: string) =
  when defined(nimscript):
    if fileExists(path):
      rmFile(path)
  else:
    if fileExists(path):
      removeFile(path)

proc removeDirPath(path: string) =
  when defined(nimscript):
    if dirExists(path):
      rmDir(path)
  else:
    if dirExists(path):
      removeDir(path)

proc initConfig() =
  CC = envOr("CC", "cc")
  AR = envOr("AR", "ar")
  MODE = envOr("MODE", "debug")
  CSFLAGS = envOr("CSFLAGS", "-shared").splitWhitespace()
  ARFLAGS = envOr("ARFLAGS", "-rcs").splitWhitespace()
  var flags = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
  let extra = envOr("CFLAGS", "")
  if extra.len > 0:
    flags.add(" " & extra)
  isTcc = extractFilename(CC).toLowerAscii.contains("tcc")
  if not isTcc:
    flags.add(" -pedantic-errors")
  if MODE == "debug":
    flags.add(" -g -DDEBUG -O0")
  elif MODE == "release":
    flags.add(" -O2")
  CFLAGS = flags.splitWhitespace()
  when defined(windows):
    LIBSHARED = joinPath(LIB, "lib" & PRO & ".dll")
    LIBSTATIC = joinPath(LIB, "lib" & PRO & ".lib")
    testExt = ".exe"
  else:
    LIBSHARED = joinPath(LIB, "lib" & PRO & ".so")
    LIBSTATIC = joinPath(LIB, "lib" & PRO & ".a")
    testExt = ""

proc collectC(dir: string, files: var seq[string]) =
  for kind, path in walkDir(dir):
    let name = extractFilename(path)
    if name.startsWith("."):
      continue
    if kind == pcDir:
      collectC(path, files)
    elif kind == pcFile and name.endsWith(".c"):
      files.add(path)

proc findC(root: string): seq[string] =
  var files: seq[string] = @[]
  collectC(root, files)
  files.sort()
  files

when defined(nimscript):
  proc runCommand(program: string, args: seq[string], dir = ""): bool =
    var command = quoteShell(program)
    for arg in args:
      command.add(" ")
      command.add(quoteShell(arg))
    try:
      if dir.len > 0:
        withDir(dir):
          exec(command)
      else:
        exec(command)
      result = true
    except OSError:
      result = false
else:
  proc runCommand(program: string, args: seq[string], dir = ""): bool =
    try:
      let p = startProcess(program, workingDir = dir, args = args,
                           options = {poUsePath, poParentStreams})
      let code = p.waitForExit()
      p.close()
      result = code == 0
    except OSError as err:
      stderr.writeLine(err.msg)
      result = false

proc testTarget(file: string): string =
  file[0 ..< file.len - 2] & testExt

proc buildLibrary(): bool =
  makeDir(LIB)
  let files = findC(SRC)
  var objects: seq[string] = @[]
  for file in files:
    let obj = file[0 ..< file.len - 2] & ".o"
    let dep = file[0 ..< file.len - 2] & ".d"
    echo(fmt"compile {file} to {obj}")
    var args = CFLAGS
    args.add("-I" & INC)
    args.add("-I" & SRC_TYPE)
    args.add("-c")
    args.add(file)
    args.add("-o")
    args.add(obj)
    args.add("-MD")
    args.add("-MF")
    args.add(dep)
    if not runCommand(CC, args):
      return false
    objects.add(obj)
  echo(fmt"compile {LIBSHARED}")
  var sharedArgs = CSFLAGS
  sharedArgs.add("-o")
  sharedArgs.add(LIBSHARED)
  sharedArgs.add(objects)
  sharedArgs.add("-lm")
  if not runCommand(CC, sharedArgs):
    return false
  echo(fmt"compile {LIBSTATIC}")
  removeFileIfExists(LIBSTATIC)
  var staticArgs = ARFLAGS
  staticArgs.add(LIBSTATIC)
  staticArgs.add(objects)
  result = runCommand(AR, staticArgs)

proc runTests(): bool =
  let files = findC(TST)
  var failed = false
  var compiled: seq[string] = @[]
  for file in files:
    let target = testTarget(file)
    echo(fmt"compile {file} to {target}")
    var args = CFLAGS
    args.add("-I" & INC)
    args.add("-I" & SRC_TYPE)
    args.add("-o")
    args.add(target)
    args.add(file)
    if isTcc:
      args.add(LIBSTATIC)
    else:
      args.add("-L" & LIB)
      args.add("-static")
      args.add("-l" & PRO)
    args.add("-lm")
    if runCommand(CC, args):
      compiled.add(target)
    else:
      failed = true
  for target in compiled:
    echo(fmt"test {target}")
    let name = extractFilename(target)
    let command = when defined(windows): name else: "./" & name
    if not runCommand(command, @[], TST):
      failed = true
  result = not failed

proc cleanFiles() =
  for file in findC(SRC):
    let obj = file[0 ..< file.len - 2] & ".o"
    let dep = file[0 ..< file.len - 2] & ".d"
    echo(fmt"clean {obj}")
    removeFileIfExists(obj)
    echo(fmt"clean {dep}")
    removeFileIfExists(dep)
  echo(fmt"clean {LIBSHARED}")
  removeFileIfExists(LIBSHARED)
  echo(fmt"clean {LIBSTATIC}")
  removeFileIfExists(LIBSTATIC)
  for file in findC(TST):
    let target = testTarget(file)
    echo(fmt"clean {target}")
    removeFileIfExists(target)

proc printHelp(program: string) =
  echo(fmt"{program} <target>")
  echo("<target>: ")
  echo("                    compile cgraph")
  echo("          all       compile cgraph")
  echo("          test      test cgraph")
  echo("          clean     clean all the generated files")
  echo("          distclean clean all the generated files and directories")
  echo("          help      commands to this program")

proc main() =
  initConfig()
  var program = paramStr(0)
  var target = "all"
  var scriptIndex = -1
  for i in 0 .. paramCount():
    if paramStr(i).toLowerAscii.endsWith(".nims"):
      scriptIndex = i
  if scriptIndex >= 0:
    program = paramStr(scriptIndex)
    if scriptIndex + 1 <= paramCount():
      target = paramStr(scriptIndex + 1)
  elif paramCount() >= 1:
    target = paramStr(1)
  if target == "all":
    if not buildLibrary():
      quit(1)
  elif target == "test":
    if not buildLibrary():
      quit(1)
    if not runTests():
      quit(1)
  elif target == "clean":
    cleanFiles()
  elif target == "distclean":
    cleanFiles()
    echo(fmt"clean {LIB}")
    removeDirPath(LIB)
  elif target == "help" or target == "--help" or target == "-h":
    printHelp(program)
  else:
    echo(fmt"{target} is an unsupported command")
    echo("use \"" & program & " help\" to know all supported commands")
    quit(1)

main()
