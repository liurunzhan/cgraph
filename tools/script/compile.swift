#!/usr/bin/env swift

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

import Foundation
#if canImport(Glibc)
import Glibc
#elseif canImport(Darwin)
import Darwin
#endif

let fileManager = FileManager.default

let PRO = "cgraph"
let INC = "include"
let SRC = "src"
let SRC_TYPE = "src/type"
let TST = "tests"
let LIB = "lib"

func envOr(_ name: String, _ defaultValue: String) -> String {
  if let value = ProcessInfo.processInfo.environment[name], !value.isEmpty {
    return value
  }
  return defaultValue
}

func splitFlags(_ flags: String) -> [String] {
  return flags.split(whereSeparator: { $0 == " " || $0 == "\t" || $0 == "\n" }).map(String.init)
}

let CC = envOr("CC", "cc")
let AR = envOr("AR", "ar")
let MODE = envOr("MODE", "debug")
let CSFLAGS = splitFlags(envOr("CSFLAGS", "-shared"))
let ARFLAGS = splitFlags(envOr("ARFLAGS", "-rcs"))
let isTcc = (CC as NSString).lastPathComponent.lowercased().contains("tcc")

var CFLAGS = splitFlags("-std=c99 -Wall -pedantic -fPIC -fgnu89-inline")
let extraFlags = envOr("CFLAGS", "")
if !extraFlags.isEmpty {
  CFLAGS += splitFlags(extraFlags)
}
if !isTcc {
  CFLAGS.append("-pedantic-errors")
}
if MODE == "debug" {
  CFLAGS += ["-g", "-DDEBUG", "-O0"]
} else if MODE == "release" {
  CFLAGS.append("-O2")
}

#if os(Windows)
let LIBSHARED = "\(LIB)/lib\(PRO).dll"
let LIBSTATIC = "\(LIB)/lib\(PRO).lib"
let TEST_EXT = ".exe"
#else
let LIBSHARED = "\(LIB)/lib\(PRO).so"
let LIBSTATIC = "\(LIB)/lib\(PRO).a"
let TEST_EXT = ""
#endif

func resolveProgram(_ program: String) -> String {
  if program.contains("/") || program.contains("\\") {
    return program
  }
  let environment = ProcessInfo.processInfo.environment
#if os(Windows)
  let pathSeparator: Character = ";"
  var extensions = [""]
  if let pathExt = environment["PATHEXT"] {
    extensions += pathExt.split(separator: ";").map(String.init)
  } else {
    extensions += [".COM", ".EXE", ".BAT", ".CMD"]
  }
#else
  let pathSeparator: Character = ":"
  let extensions = [""]
#endif
  if let searchPath = environment["PATH"] {
    for directory in searchPath.split(separator: pathSeparator) {
      for ext in extensions {
#if os(Windows)
        let candidate = String(directory) + "\\" + program + ext
#else
        let candidate = String(directory) + "/" + program + ext
#endif
        if fileManager.isExecutableFile(atPath: candidate) {
          return candidate
        }
      }
    }
  }
  return program
}

func run(_ program: String, _ args: [String], chdir: String? = nil) -> Bool {
  let task = Process()
  task.executableURL = URL(fileURLWithPath: resolveProgram(program))
  task.arguments = args
  if let dir = chdir {
    task.currentDirectoryURL = URL(fileURLWithPath: dir)
  }
  do {
    #if canImport(Glibc) || canImport(Darwin)
    fflush(stdout)
    fflush(stderr)
    #endif
    try task.run()
    task.waitUntilExit()
    return task.terminationReason == .exit && task.terminationStatus == 0
  } catch {
    FileHandle.standardError.write(Data("failed to run \(program): \(error)\n".utf8))
    return false
  }
}

func collectCSources(in dir: String, into files: inout [String]) throws {
  let entries = try fileManager.contentsOfDirectory(atPath: dir)
  for entry in entries {
    if entry.hasPrefix(".") {
      continue
    }
    let path = dir + "/" + entry
    var isDirectory: ObjCBool = false
    if fileManager.fileExists(atPath: path, isDirectory: &isDirectory) {
      if isDirectory.boolValue {
        try collectCSources(in: path, into: &files)
      } else if entry.hasSuffix(".c") {
        files.append(path)
      }
    }
  }
}

func findCSources(_ root: String) -> [String] {
  var files = [String]()
  do {
    try collectCSources(in: root, into: &files)
  } catch {
    FileHandle.standardError.write(Data("failed to read \(root): \(error)\n".utf8))
    exit(1)
  }
  return files.sorted()
}

func removeIfExists(_ path: String) {
  if fileManager.fileExists(atPath: path) {
    do {
      try fileManager.removeItem(atPath: path)
    } catch {
      FileHandle.standardError.write(Data("failed to remove \(path): \(error)\n".utf8))
    }
  }
}

func testTarget(_ file: String) -> String {
  return String(file.dropLast(2)) + TEST_EXT
}

func buildLibrary() -> Bool {
  do {
    try fileManager.createDirectory(atPath: LIB, withIntermediateDirectories: true, attributes: nil)
  } catch {
    FileHandle.standardError.write(Data("failed to create \(LIB): \(error)\n".utf8))
    return false
  }
  var objects = [String]()
  for file in findCSources(SRC) {
    let base = String(file.dropLast(2))
    let obj = base + ".o"
    let dep = base + ".d"
    print("compile \(file) to \(obj)")
    let args = CFLAGS + ["-I\(INC)", "-I\(SRC_TYPE)", "-c", file, "-o", obj, "-MD", "-MF", dep]
    if !run(CC, args) {
      return false
    }
    objects.append(obj)
  }
  print("compile \(LIBSHARED)")
  if !run(CC, CSFLAGS + ["-o", LIBSHARED] + objects + ["-lm"]) {
    return false
  }
  print("compile \(LIBSTATIC)")
  removeIfExists(LIBSTATIC)
  return run(AR, ARFLAGS + [LIBSTATIC] + objects)
}

func runTests() -> Bool {
  var failed = false
  var compiled = [String]()
  for file in findCSources(TST) {
    let target = testTarget(file)
    print("compile \(file) to \(target)")
    var args = CFLAGS + ["-I\(INC)", "-I\(SRC_TYPE)", "-o", target, file]
    if isTcc {
      args.append(LIBSTATIC)
    } else {
      args += ["-L\(LIB)", "-static", "-l\(PRO)"]
    }
    args.append("-lm")
    if run(CC, args) {
      compiled.append(target)
    } else {
      failed = true
    }
  }
  for target in compiled {
    print("test \(target)")
    let directory = (target as NSString).deletingLastPathComponent
    let runDir = directory.isEmpty ? "." : directory
    let absolute = (fileManager.currentDirectoryPath as NSString).appendingPathComponent(target)
    if !run(absolute, [], chdir: runDir) {
      failed = true
    }
  }
  return !failed
}

func cleanFiles() {
  for file in findCSources(SRC) {
    let base = String(file.dropLast(2))
    print("clean \(base).o")
    removeIfExists(base + ".o")
    print("clean \(base).d")
    removeIfExists(base + ".d")
  }
  print("clean \(LIBSHARED)")
  removeIfExists(LIBSHARED)
  print("clean \(LIBSTATIC)")
  removeIfExists(LIBSTATIC)
  for file in findCSources(TST) {
    let target = testTarget(file)
    print("clean \(target)")
    removeIfExists(target)
  }
}

func distclean() {
  cleanFiles()
  print("clean \(LIB)")
  if fileManager.fileExists(atPath: LIB) {
    do {
      try fileManager.removeItem(atPath: LIB)
    } catch {
      FileHandle.standardError.write(Data("failed to remove \(LIB): \(error)\n".utf8))
    }
  }
}

func printHelp(_ program: String) {
  print("\(program) <target>")
  print("<target>: ")
  print("                    compile cgraph")
  print("          all       compile cgraph")
  print("          test      test cgraph")
  print("          clean     clean all the generated files")
  print("          distclean clean all the generated files and directories")
  print("          help      commands to this program")
}

let arguments = CommandLine.arguments
let program = arguments.count > 0 ? arguments[0] : "compile.swift"
let target = arguments.count > 1 ? arguments[1] : "all"
switch target {
case "all":
  if !buildLibrary() { exit(1) }
case "test":
  if !buildLibrary() { exit(1) }
  if !runTests() { exit(1) }
case "clean":
  cleanFiles()
case "distclean":
  distclean()
case "help", "--help", "-h":
  printHelp(program)
default:
  print("\(target) is an unsupported command")
  print("use \"\(program) help\" to know all supported commands")
  exit(1)
}
