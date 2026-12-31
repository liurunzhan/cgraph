#!/usr/bin/env groovy

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

import java.io.File

// project
def PRO = "cgraph"

// directory tree
def DIR = "."
def INC = DIR + File.separator + "include"
def SRC = DIR + File.separator + "src"
def SRC_TYPE = SRC + File.separator + "type"
def TST = DIR + File.separator + "tests"
def LIB = DIR + File.separator + "lib"

def getenv = { String name, String fallback ->
  def value = System.getenv(name)
  return (value == null || value.isEmpty()) ? fallback : value
}

// compiler configuration
def CC = getenv("CC", "cc")
def AR = getenv("AR", "ar")
def MODE = getenv("MODE", "debug")
def CSFLAGS = getenv("CSFLAGS", "-shared")
def ARFLAGS = getenv("ARFLAGS", "-rcs")
def EXTRA_CFLAGS = getenv("CFLAGS", "")

def CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if (EXTRA_CFLAGS.length() > 0) {
  CFLAGS = CFLAGS + " " + EXTRA_CFLAGS
}
if (!CC.contains("tcc")) {
  CFLAGS = CFLAGS + " -pedantic-errors"
}
if (MODE == "debug") {
  CFLAGS = CFLAGS + " -g -DDEBUG -O0"
} else if (MODE == "release") {
  CFLAGS = CFLAGS + " -O2"
}

// target files
def OS = System.getProperty("os.name")
def IS_WINDOWS = OS.matches("^[Ww]in.*")
def LIBSHARED = LIB + File.separator + "lib" + PRO + (IS_WINDOWS ? ".dll" : ".so")
def LIBSTATIC = LIB + File.separator + "lib" + PRO + (IS_WINDOWS ? ".lib" : ".a")
def TSTSUFFIX = IS_WINDOWS ? ".exe" : ""

def splitArgs = { String text ->
  def trimmed = text.trim()
  return trimmed.isEmpty() ? [] : trimmed.split(/\s+/).toList()
}

def replaceSuffix = { String path, String suffix ->
  return path.substring(0, path.length() - 2) + suffix
}

def run = { List command, File directory ->
  try {
    def builder = new ProcessBuilder(command)
    builder.inheritIO()
    if (directory != null) {
      builder.directory(directory)
    }
    def process = builder.start()
    return process.waitFor() == 0
  } catch (Exception e) {
    println("ERROR: " + e.getMessage())
    return false
  }
}

def collectFiles
collectFiles = { File directory, String suffix, List found ->
  def items = directory.listFiles()
  if (items != null) {
    items.sort { a, b -> a.name <=> b.name }
    for (File item in items) {
      if (!item.name.startsWith(".")) {
        if (item.isDirectory()) {
          collectFiles(item, suffix, found)
        } else if (item.isFile() && item.name.endsWith(suffix)) {
          found.add(item)
        }
      }
    }
  }
}

def findFiles = { String root, String suffix ->
  def found = []
  collectFiles(new File(root), suffix, found)
  found.sort { a, b -> a.path <=> b.path }
  return found
}

// source files
def CFILES = findFiles(SRC, ".c")
def TSTFILES = findFiles(TST, ".c")

def buildLibrary = {
  new File(LIB).mkdirs()
  def ofiles = []
  for (File file in CFILES) {
    def path = file.getPath()
    def obj = replaceSuffix(path, ".o")
    def dep = replaceSuffix(path, ".d")
    println("compile " + path + " to " + obj)
    def command = splitArgs(CC) + splitArgs(CFLAGS) +
      ["-I" + INC, "-I" + SRC_TYPE, "-c", path, "-o", obj, "-MD", "-MF", dep]
    if (!run(command, null)) {
      return false
    }
    ofiles.add(obj)
  }
  println("compile " + LIBSHARED)
  def shared = splitArgs(CC) + splitArgs(CSFLAGS) + ["-o", LIBSHARED] + ofiles + ["-lm"]
  if (!run(shared, null)) {
    return false
  }
  println("compile " + LIBSTATIC)
  new File(LIBSTATIC).delete()
  def archive = splitArgs(AR) + splitArgs(ARFLAGS) + [LIBSTATIC] + ofiles
  if (!run(archive, null)) {
    return false
  }
  return true
}

def runTests = {
  def status = true
  for (File file in TSTFILES) {
    def path = file.getPath()
    def target = replaceSuffix(path, TSTSUFFIX)
    println("compile " + path + " to " + target)
    def command = splitArgs(CC) + splitArgs(CFLAGS) +
      ["-I" + INC, "-I" + SRC_TYPE, "-o", target, path]
    if (CC.contains("tcc")) {
      command = command + [LIBSTATIC, "-lm"]
    } else {
      command = command + ["-L" + LIB, "-static", "-l" + PRO, "-lm"]
    }
    if (!run(command, null)) {
      status = false
      continue
    }
    def prefix = TST + File.separator
    def relative = target.startsWith(prefix) ? target.substring(prefix.length()) : target
    println("test " + target)
    if (!run(["." + File.separator + relative], new File(TST))) {
      status = false
    }
  }
  return status
}

def cleanFiles = {
  for (File file in CFILES) {
    def path = file.getPath()
    def obj = replaceSuffix(path, ".o")
    def dep = replaceSuffix(path, ".d")
    println("clean " + obj)
    new File(obj).delete()
    println("clean " + dep)
    new File(dep).delete()
  }
  println("clean " + LIBSHARED)
  new File(LIBSHARED).delete()
  println("clean " + LIBSTATIC)
  new File(LIBSTATIC).delete()
  for (File file in TSTFILES) {
    def target = replaceSuffix(file.getPath(), TSTSUFFIX)
    println("clean " + target)
    new File(target).delete()
  }
}

def printHelp = { String name ->
  println(name + " <target>")
  println("<target>: ")
  println("                    compile cgraph")
  println("          all       compile cgraph")
  println("          test      test cgraph")
  println("          clean     clean all the generated files")
  println("          distclean clean all the generated files and directories")
  println("          help      commands to this program")
}

def SCRIPT_NAME = "compile.groovy"
def argv = this.args
def command = (argv != null && argv.length > 0) ? argv[0] : "all"
def ok = true
if (command == "all") {
  ok = buildLibrary()
} else if (command == "test") {
  ok = buildLibrary() && runTests()
} else if (command == "clean") {
  cleanFiles()
} else if (command == "distclean") {
  cleanFiles()
  println("clean " + LIB)
  new File(LIB).deleteDir()
} else if (command == "help" || command == "--help" || command == "-h") {
  printHelp(SCRIPT_NAME)
} else {
  println(command + " is an unsupported command")
  println("use \"" + SCRIPT_NAME + " help\" to know all supported commands")
  ok = false
}
if (!ok) {
  System.exit(1)
}
