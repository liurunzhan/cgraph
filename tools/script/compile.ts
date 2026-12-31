#!/usr/bin/env ts-node

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

const syspath = require("path");
const fs = require("fs");
const os = require("os");
const child_process = require("child_process");

// project
const PRO: string = "cgraph";

// directory tree
const DIR: string = ".";
const INC: string = syspath.join(DIR, "include");
const SRC: string = syspath.join(DIR, "src");
const SRC_TYPE: string = syspath.join(SRC, "type");
const TST: string = syspath.join(DIR, "tests");
const LIB: string = syspath.join(DIR, "lib");

function getenv(name: string, fallback: string): string {
  const value: string | undefined = process.env[name];
  return value === undefined || value === "" ? fallback : value;
}

// compiler configuration
const CC: string = getenv("CC", "cc");
const AR: string = getenv("AR", "ar");
const MODE: string = getenv("MODE", "debug");
const CSFLAGS: string = getenv("CSFLAGS", "-shared");
const ARFLAGS: string = getenv("ARFLAGS", "-rcs");
const EXTRA_CFLAGS: string = getenv("CFLAGS", "");

let CFLAGS: string = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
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
const IS_WINDOWS: boolean = os.type() === "Windows_NT";
const LIBSHARED: string = syspath.join(LIB, `lib${PRO}${IS_WINDOWS ? ".dll" : ".so"}`);
const LIBSTATIC: string = syspath.join(LIB, `lib${PRO}${IS_WINDOWS ? ".lib" : ".a"}`);
const TSTSUFFIX: string = IS_WINDOWS ? ".exe" : "";

// source files
function findFiles(root: string, suffix: string): string[] {
  const found: string[] = [];
  function walk(dir: string): void {
    let entries: any[];
    try {
      entries = fs.readdirSync(dir, { withFileTypes: true });
    } catch (err) {
      return;
    }
    entries.sort((a: any, b: any) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
    for (const entry of entries) {
      if (entry.name.startsWith(".")) {
        continue;
      }
      const full: string = syspath.join(dir, entry.name);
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

const CFILES: string[] = findFiles(SRC, ".c");
const TSTFILES: string[] = findFiles(TST, ".c");

function splitArgs(text: string): string[] {
  return text.trim().length === 0 ? [] : text.trim().split(/\s+/);
}

function replaceSuffix(file: string, suffix: string): string {
  return file.slice(0, -2) + suffix;
}

function run(args: string[], cwd?: string): boolean {
  const result: any = child_process.spawnSync(args[0], args.slice(1), {
    stdio: "inherit",
    cwd: cwd || undefined,
  });
  if (result.error) {
    console.error(`ERROR: ${result.error.message}`);
    return false;
  }
  return result.status === 0;
}

function buildLibrary(): boolean {
  fs.mkdirSync(LIB, { recursive: true });
  const OFILES: string[] = [];
  for (const file of CFILES) {
    const obj: string = replaceSuffix(file, ".o");
    const dep: string = replaceSuffix(file, ".d");
    console.log(`compile ${file} to ${obj}`);
    const args: string[] = splitArgs(CC).concat(
      splitArgs(CFLAGS),
      [`-I${INC}`, `-I${SRC_TYPE}`, "-c", file, "-o", obj, "-MD", "-MF", dep]
    );
    if (!run(args)) {
      return false;
    }
    OFILES.push(obj);
  }
  console.log(`compile ${LIBSHARED}`);
  const shared: string[] = splitArgs(CC).concat(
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
  const archive: string[] = splitArgs(AR).concat(splitArgs(ARFLAGS), [LIBSTATIC], OFILES);
  if (!run(archive)) {
    return false;
  }
  return true;
}

function runTests(): boolean {
  let status: boolean = true;
  for (const file of TSTFILES) {
    const target: string = replaceSuffix(file, TSTSUFFIX);
    console.log(`compile ${file} to ${target}`);
    let args: string[] = splitArgs(CC).concat(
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
    let relative: string = target;
    const prefix: string = TST + syspath.sep;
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

function cleanFiles(): void {
  for (const file of CFILES) {
    const obj: string = replaceSuffix(file, ".o");
    const dep: string = replaceSuffix(file, ".d");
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
    const target: string = replaceSuffix(file, TSTSUFFIX);
    console.log(`clean ${target}`);
    fs.rmSync(target, { force: true });
  }
}

function printHelp(name: string): void {
  console.log(`${name} <target>`);
  console.log("<target>: ");
  console.log("                    compile cgraph");
  console.log("          all       compile cgraph");
  console.log("          test      test cgraph");
  console.log("          clean     clean all the generated files");
  console.log("          distclean clean all the generated files and directories");
  console.log("          help      commands to this program");
}

const command: string = process.argv.length > 2 ? process.argv[2] : "all";
let ok: boolean = true;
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
