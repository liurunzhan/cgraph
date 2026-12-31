#!/usr/bin/env -S kotlinc -script

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

import java.io.File

// project
val PRO = "cgraph"

// directory tree
val DIR = "."
val INC = DIR + File.separator + "include"
val SRC = DIR + File.separator + "src"
val SRC_TYPE = SRC + File.separator + "type"
val TST = DIR + File.separator + "tests"
val LIB = DIR + File.separator + "lib"

fun getenv(name: String, fallback: String): String {
  val value = System.getenv(name)
  return if (value == null || value.isEmpty()) fallback else value
}

// compiler configuration
val CC = getenv("CC", "cc")
val AR = getenv("AR", "ar")
val MODE = getenv("MODE", "debug")
val CSFLAGS = getenv("CSFLAGS", "-shared")
val ARFLAGS = getenv("ARFLAGS", "-rcs")
val EXTRA_CFLAGS = getenv("CFLAGS", "")

var CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if (EXTRA_CFLAGS.isNotEmpty()) {
  CFLAGS += " " + EXTRA_CFLAGS
}
if (!CC.contains("tcc")) {
  CFLAGS += " -pedantic-errors"
}
if (MODE == "debug") {
  CFLAGS += " -g -DDEBUG -O0"
} else if (MODE == "release") {
  CFLAGS += " -O2"
}

// target files
val OS = System.getProperty("os.name") ?: ""
val IS_WINDOWS = OS.matches(Regex("^[Ww]in.*"))
val LIBSHARED = LIB + File.separator + "lib" + PRO + (if (IS_WINDOWS) ".dll" else ".so")
val LIBSTATIC = LIB + File.separator + "lib" + PRO + (if (IS_WINDOWS) ".lib" else ".a")
val TSTSUFFIX = if (IS_WINDOWS) ".exe" else ""

fun splitArgs(text: String): List<String> {
  val trimmed = text.trim()
  if (trimmed.isEmpty()) {
    return emptyList()
  }
  return trimmed.split(Regex("\\s+")).filter { it.isNotEmpty() }
}

fun replaceSuffix(path: String, suffix: String): String {
  return path.substring(0, path.length - 2) + suffix
}

fun run(command: List<String>, directory: File?): Boolean {
  return try {
    val builder = ProcessBuilder(*command.toTypedArray())
    builder.inheritIO()
    if (directory != null) {
      builder.directory(directory)
    }
    val process = builder.start()
    process.waitFor() == 0
  } catch (e: Exception) {
    println("ERROR: " + e.message)
    false
  }
}

fun collectFiles(directory: File, suffix: String, found: MutableList<File>) {
  val items = directory.listFiles() ?: return
  items.sortBy { it.name }
  for (item in items) {
    if (item.name.startsWith(".")) {
      continue
    }
    if (item.isDirectory) {
      collectFiles(item, suffix, found)
    } else if (item.isFile && item.name.endsWith(suffix)) {
      found.add(item)
    }
  }
}

fun findFiles(root: String, suffix: String): List<File> {
  val found = mutableListOf<File>()
  collectFiles(File(root), suffix, found)
  found.sortBy { it.path }
  return found
}

// source files
val CFILES = findFiles(SRC, ".c")
val TSTFILES = findFiles(TST, ".c")

fun buildLibrary(): Boolean {
  File(LIB).mkdirs()
  val ofiles = mutableListOf<String>()
  for (file in CFILES) {
    val path = file.path
    val obj = replaceSuffix(path, ".o")
    val dep = replaceSuffix(path, ".d")
    println("compile " + path + " to " + obj)
    val command = splitArgs(CC) + splitArgs(CFLAGS) +
      listOf("-I" + INC, "-I" + SRC_TYPE, "-c", path, "-o", obj, "-MD", "-MF", dep)
    if (!run(command, null)) {
      return false
    }
    ofiles.add(obj)
  }
  println("compile " + LIBSHARED)
  val shared = splitArgs(CC) + splitArgs(CSFLAGS) +
    listOf("-o", LIBSHARED) + ofiles + listOf("-lm")
  if (!run(shared, null)) {
    return false
  }
  println("compile " + LIBSTATIC)
  File(LIBSTATIC).delete()
  val archive = splitArgs(AR) + splitArgs(ARFLAGS) + listOf(LIBSTATIC) + ofiles
  if (!run(archive, null)) {
    return false
  }
  return true
}

fun runTests(): Boolean {
  var status = true
  for (file in TSTFILES) {
    val path = file.path
    val target = replaceSuffix(path, TSTSUFFIX)
    println("compile " + path + " to " + target)
    var command = splitArgs(CC) + splitArgs(CFLAGS) +
      listOf("-I" + INC, "-I" + SRC_TYPE, "-o", target, path)
    if (CC.contains("tcc")) {
      command = command + listOf(LIBSTATIC, "-lm")
    } else {
      command = command + listOf("-L" + LIB, "-static", "-l" + PRO, "-lm")
    }
    if (!run(command, null)) {
      status = false
      continue
    }
    val prefix = TST + File.separator
    val relative = if (target.startsWith(prefix)) target.substring(prefix.length) else target
    println("test " + target)
    if (!run(listOf("." + File.separator + relative), File(TST))) {
      status = false
    }
  }
  return status
}

fun cleanFiles() {
  for (file in CFILES) {
    val path = file.path
    val obj = replaceSuffix(path, ".o")
    val dep = replaceSuffix(path, ".d")
    println("clean " + obj)
    File(obj).delete()
    println("clean " + dep)
    File(dep).delete()
  }
  println("clean " + LIBSHARED)
  File(LIBSHARED).delete()
  println("clean " + LIBSTATIC)
  File(LIBSTATIC).delete()
  for (file in TSTFILES) {
    val target = replaceSuffix(file.path, TSTSUFFIX)
    println("clean " + target)
    File(target).delete()
  }
}

fun printHelp(name: String) {
  println(name + " <target>")
  println("<target>: ")
  println("                    compile cgraph")
  println("          all       compile cgraph")
  println("          test      test cgraph")
  println("          clean     clean all the generated files")
  println("          distclean clean all the generated files and directories")
  println("          help      commands to this program")
}

val SCRIPT_NAME = "compile.kts"
val command = if (args.isEmpty()) "all" else args[0]
var ok = true
if (command == "all") {
  ok = buildLibrary()
} else if (command == "test") {
  ok = buildLibrary() && runTests()
} else if (command == "clean") {
  cleanFiles()
} else if (command == "distclean") {
  cleanFiles()
  println("clean " + LIB)
  File(LIB).deleteRecursively()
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
