#!/usr/bin/rdmd

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

import std.algorithm : sort, canFind, startsWith, endsWith;
import std.array : split;
import std.file : dirEntries, SpanMode, exists, mkdirRecurse, remove, rmdirRecurse;
import std.path : absolutePath, baseName, buildPath, dirName;
import std.process : environment, spawnProcess, wait, Config;
import std.stdio : writeln, stderr, stdin, stdout;
import std.string : toLower;

enum string PRO = "cgraph";
immutable string INC = "include";
immutable string SRC = "src";
immutable string SRC_TYPE = "src/type";
immutable string TST = "tests";
immutable string LIB = "lib";

string CC;
string AR;
string[] CFLAGS;
string[] CSFLAGS;
string[] ARFLAGS;
string MODE;
bool isTcc;
string LIBSHARED;
string LIBSTATIC;
string testExt;

string envOr(string name, string def) {
  auto value = environment.get(name, def);
  return value.length ? value : def;
}

void initConfig() {
  CC = envOr("CC", "cc");
  AR = envOr("AR", "ar");
  MODE = envOr("MODE", "debug");
  CSFLAGS = envOr("CSFLAGS", "-shared").split();
  ARFLAGS = envOr("ARFLAGS", "-rcs").split();
  string flags = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
  auto extra = envOr("CFLAGS", "");
  if (extra.length) {
    flags ~= " " ~ extra;
  }
  isTcc = baseName(CC).toLower.canFind("tcc");
  if (!isTcc) {
    flags ~= " -pedantic-errors";
  }
  if (MODE == "debug") {
    flags ~= " -g -DDEBUG -O0";
  } else if (MODE == "release") {
    flags ~= " -O2";
  }
  CFLAGS = flags.split();
  version (Windows) {
    LIBSHARED = buildPath(LIB, "lib" ~ PRO ~ ".dll");
    LIBSTATIC = buildPath(LIB, "lib" ~ PRO ~ ".lib");
    testExt = ".exe";
  } else {
    LIBSHARED = buildPath(LIB, "lib" ~ PRO ~ ".so");
    LIBSTATIC = buildPath(LIB, "lib" ~ PRO ~ ".a");
    testExt = "";
  }
}

void collectC(string dir, ref string[] files) {
  foreach (entry; dirEntries(dir, SpanMode.shallow)) {
    auto name = baseName(entry.name);
    if (name.startsWith(".")) {
      continue;
    }
    if (entry.isDir) {
      collectC(entry.name, files);
    } else if (entry.isFile && name.endsWith(".c")) {
      files ~= entry.name;
    }
  }
}

string[] findC(string root) {
  string[] files;
  collectC(root, files);
  files.sort();
  return files;
}

bool runCommand(const string[] args, string workDir = null) {
  try {
    stdout.flush();
    stderr.flush();
    auto pid = spawnProcess(args, stdin, stdout, stderr, null, Config.none, workDir);
    return wait(pid) == 0;
  } catch (Exception err) {
    stderr.writeln(err.msg);
    return false;
  }
}

string testTarget(string file) {
  return file[0 .. $ - 2] ~ testExt;
}

bool buildLibrary() {
  mkdirRecurse(LIB);
  auto files = findC(SRC);
  string[] objects;
  foreach (file; files) {
    auto obj = file[0 .. $ - 2] ~ ".o";
    auto dep = file[0 .. $ - 2] ~ ".d";
    writeln("compile ", file, " to ", obj);
    auto args = [CC] ~ CFLAGS ~ ["-I" ~ INC, "-I" ~ SRC_TYPE, "-c", file, "-o", obj, "-MD", "-MF", dep];
    if (!runCommand(args)) {
      return false;
    }
    objects ~= obj;
  }
  writeln("compile ", LIBSHARED);
  auto sharedArgs = [CC] ~ CSFLAGS ~ ["-o", LIBSHARED] ~ objects ~ ["-lm"];
  if (!runCommand(sharedArgs)) {
    return false;
  }
  writeln("compile ", LIBSTATIC);
  if (exists(LIBSTATIC)) {
    remove(LIBSTATIC);
  }
  auto staticArgs = [AR] ~ ARFLAGS ~ [LIBSTATIC] ~ objects;
  return runCommand(staticArgs);
}

bool runTests() {
  auto files = findC(TST);
  bool failed = false;
  string[] compiled;
  foreach (file; files) {
    auto target = testTarget(file);
    writeln("compile ", file, " to ", target);
    string[] link;
    if (isTcc) {
      link = ["-I" ~ INC, "-I" ~ SRC_TYPE, "-o", target, file, LIBSTATIC, "-lm"];
    } else {
      link = ["-I" ~ INC, "-I" ~ SRC_TYPE, "-o", target, file, "-L" ~ LIB, "-static", "-l" ~ PRO, "-lm"];
    }
    auto args = [CC] ~ CFLAGS ~ link;
    if (!runCommand(args)) {
      failed = true;
      continue;
    }
    compiled ~= target;
  }
  foreach (target; compiled) {
    writeln("test ", target);
    auto workDir = dirName(target);
    if (workDir.length == 0) {
      workDir = ".";
    }
    if (!runCommand([absolutePath(target)], workDir)) {
      failed = true;
    }
  }
  return !failed;
}

void cleanFiles() {
  foreach (file; findC(SRC)) {
    auto obj = file[0 .. $ - 2] ~ ".o";
    auto dep = file[0 .. $ - 2] ~ ".d";
    writeln("clean ", obj);
    if (exists(obj)) {
      remove(obj);
    }
    writeln("clean ", dep);
    if (exists(dep)) {
      remove(dep);
    }
  }
  writeln("clean ", LIBSHARED);
  if (exists(LIBSHARED)) {
    remove(LIBSHARED);
  }
  writeln("clean ", LIBSTATIC);
  if (exists(LIBSTATIC)) {
    remove(LIBSTATIC);
  }
  foreach (file; findC(TST)) {
    auto target = testTarget(file);
    writeln("clean ", target);
    if (exists(target)) {
      remove(target);
    }
  }
}

void distclean() {
  cleanFiles();
  writeln("clean ", LIB);
  if (exists(LIB)) {
    rmdirRecurse(LIB);
  }
}

void printHelp(string program) {
  writeln(program, " <target>");
  writeln("<target>: ");
  writeln("                    compile cgraph");
  writeln("          all       compile cgraph");
  writeln("          test      test cgraph");
  writeln("          clean     clean all the generated files");
  writeln("          distclean clean all the generated files and directories");
  writeln("          help      commands to this program");
}

int main(string[] args) {
  initConfig();
  string target = args.length > 1 ? args[1] : "all";
  string program = args[0];
  if (target == "all") {
    return buildLibrary() ? 0 : 1;
  } else if (target == "test") {
    if (!buildLibrary()) {
      return 1;
    }
    return runTests() ? 0 : 1;
  } else if (target == "clean") {
    cleanFiles();
    return 0;
  } else if (target == "distclean") {
    distclean();
    return 0;
  } else if (target == "help" || target == "--help" || target == "-h") {
    printHelp(program);
    return 0;
  } else {
    writeln(target, " is an unsupported command");
    writeln("use \"", program, " help\" to know all supported commands");
    return 1;
  }
}
