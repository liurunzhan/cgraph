#!/usr/bin/env node

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

const syspath = require("path");
const fs = require("fs");
const os = require("os");
const child_process = require("child_process");

// project
const PRO = "cgraph";

// directory tree
const DIR = ".";
const INC = syspath.join(DIR, "include");
const SRC = syspath.join(DIR, "src");
const SRC_TYPE = syspath.join(SRC, "type");
const TST = syspath.join(DIR, "tests");
const LIB = syspath.join(DIR, "lib");

function getenv(name, fallback) {
  const value = process.env[name];
  return value === undefined || value === "" ? fallback : value;
}

// compiler configuration
const CC = getenv("CC", "cc");
const AR = getenv("AR", "ar");
const MODE = getenv("MODE", "debug");
const CSFLAGS = getenv("CSFLAGS", "-shared");
const ARFLAGS = getenv("ARFLAGS", "-rcs");
const EXTRA_CFLAGS = getenv("CFLAGS", "");

let CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
if (EXTRA_CFLAGS.length > 0) {
  CFLAGS += " " + EXTRA_CFLAGS;
}
if (!CC.includes("tcc")) {
  CFLAGS += " -pedantic-errors";
}
if (MODE === "debug") {
  CFLAGS += " -g -DDEBUG -O0";
} else if (MODE === "release") {
  CFLAGS += " -O2";
}

// target files
const IS_WINDOWS = os.type() === "Windows_NT";
const LIBSHARED = syspath.join(LIB, `lib${PRO}${IS_WINDOWS ? ".dll" : ".so"}`);
const LIBSTATIC = syspath.join(LIB, `lib${PRO}${IS_WINDOWS ? ".lib" : ".a"}`);
const TSTSUFFIX = IS_WINDOWS ? ".exe" : "";

// source files
function findFiles(root, suffix) {
  const found = [];
  function walk(dir) {
    let entries;
    try {
      entries = fs.readdirSync(dir, { withFileTypes: true });
    } catch (err) {
      return;
    }
    entries.sort((a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
    for (const entry of entries) {
      if (entry.name.startsWith(".")) {
        continue;
      }
      const full = syspath.join(dir, entry.name);
      if (entry.isDirectory()) {
        walk(full);
      } else if (entry.isFile() && entry.name.endsWith(suffix)) {
        found.push(full);
      }
    }
  }
  walk(root);
  found.sort();
  return found;
}

const CFILES = findFiles(SRC, ".c");
const TSTFILES = findFiles(TST, ".c");

function splitArgs(text) {
  return text.trim().length === 0 ? [] : text.trim().split(/\s+/);
}

function replaceSuffix(file, suffix) {
  return file.slice(0, -2) + suffix;
}

function run(args, cwd) {
  const result = child_process.spawnSync(args[0], args.slice(1), {
    stdio: "inherit",
    cwd: cwd || undefined,
  });
  if (result.error) {
    console.error(`ERROR: ${result.error.message}`);
    return false;
  }
  return result.status === 0;
}

function buildLibrary() {
  fs.mkdirSync(LIB, { recursive: true });
  const OFILES = [];
  for (const file of CFILES) {
    const obj = replaceSuffix(file, ".o");
    const dep = replaceSuffix(file, ".d");
    console.log(`compile ${file} to ${obj}`);
    const args = splitArgs(CC).concat(
      splitArgs(CFLAGS),
      [`-I${INC}`, `-I${SRC_TYPE}`, "-c", file, "-o", obj, "-MD", "-MF", dep]
    );
    if (!run(args)) {
      return false;
    }
    OFILES.push(obj);
  }
  console.log(`compile ${LIBSHARED}`);
  const shared = splitArgs(CC).concat(
    splitArgs(CSFLAGS),
    ["-o", LIBSHARED],
    OFILES,
    ["-lm"]
  );
  if (!run(shared)) {
    return false;
  }
  console.log(`compile ${LIBSTATIC}`);
  fs.rmSync(LIBSTATIC, { force: true });
  const archive = splitArgs(AR).concat(splitArgs(ARFLAGS), [LIBSTATIC], OFILES);
  if (!run(archive)) {
    return false;
  }
  return true;
}

function runTests() {
  let status = true;
  for (const file of TSTFILES) {
    const target = replaceSuffix(file, TSTSUFFIX);
    console.log(`compile ${file} to ${target}`);
    let args = splitArgs(CC).concat(
      splitArgs(CFLAGS),
      [`-I${INC}`, `-I${SRC_TYPE}`, "-o", target, file]
    );
    if (CC.includes("tcc")) {
      args = args.concat([LIBSTATIC, "-lm"]);
    } else {
      args = args.concat([`-L${LIB}`, "-static", `-l${PRO}`, "-lm"]);
    }
    if (!run(args)) {
      status = false;
      continue;
    }
    let relative = target;
    const prefix = TST + syspath.sep;
    if (relative.startsWith(prefix)) {
      relative = relative.slice(prefix.length);
    }
    console.log(`test ${target}`);
    if (!run(["." + syspath.sep + relative], TST)) {
      status = false;
    }
  }
  return status;
}

function cleanFiles() {
  for (const file of CFILES) {
    const obj = replaceSuffix(file, ".o");
    const dep = replaceSuffix(file, ".d");
    console.log(`clean ${obj}`);
    fs.rmSync(obj, { force: true });
    console.log(`clean ${dep}`);
    fs.rmSync(dep, { force: true });
  }
  console.log(`clean ${LIBSHARED}`);
  fs.rmSync(LIBSHARED, { force: true });
  console.log(`clean ${LIBSTATIC}`);
  fs.rmSync(LIBSTATIC, { force: true });
  for (const file of TSTFILES) {
    const target = replaceSuffix(file, TSTSUFFIX);
    console.log(`clean ${target}`);
    fs.rmSync(target, { force: true });
  }
}

function printHelp(name) {
  console.log(`${name} <target>`);
  console.log("<target>: ");
  console.log("                    compile cgraph");
  console.log("          all       compile cgraph");
  console.log("          test      test cgraph");
  console.log("          clean     clean all the generated files");
  console.log("          distclean clean all the generated files and directories");
  console.log("          help      commands to this program");
}

const command = process.argv.length > 2 ? process.argv[2] : "all";
let ok = true;
if (command === "all") {
  ok = buildLibrary();
} else if (command === "test") {
  ok = buildLibrary() && runTests();
} else if (command === "clean") {
  cleanFiles();
} else if (command === "distclean") {
  cleanFiles();
  console.log(`clean ${LIB}`);
  fs.rmSync(LIB, { recursive: true, force: true });
} else if (command === "help" || command === "--help" || command === "-h") {
  printHelp(process.argv[1]);
} else {
  console.log(`${command} is an unsupported command`);
  console.log(`use "${process.argv[1]} help" to know all supported commands`);
  ok = false;
}
if (!ok) {
  process.exit(1);
}
