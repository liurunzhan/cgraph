#!/usr/bin/env -S xonsh --no-rc --no-script-cache

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

import os
import shlex
import shutil
import subprocess
import sys

# project
PRO = "cgraph"

# directory tree
INC = "include"
SRC = "src"
SRC_TYPE = os.path.join(SRC, "type")
TST = "tests"
LIB = "lib"

# compiler configuration
CC = os.environ.get("CC") or "cc"
AR = os.environ.get("AR") or "ar"
MODE = os.environ.get("MODE") or "debug"
CC_CMD = shlex.split(CC) or ["cc"]
AR_CMD = shlex.split(AR) or ["ar"]
CSFLAGS = shlex.split(os.environ.get("CSFLAGS") or "-shared")
ARFLAGS = shlex.split(os.environ.get("ARFLAGS") or "-rcs")
IS_TCC = any("tcc" in os.path.basename(part) for part in CC_CMD)

CFLAGS = ["-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline"]
CFLAGS += shlex.split(os.environ.get("CFLAGS") or "")
if not IS_TCC:
    CFLAGS.append("-pedantic-errors")
if MODE == "debug":
    CFLAGS += ["-g", "-DDEBUG", "-O0"]
elif MODE == "release":
    CFLAGS.append("-O2")

if os.name == "nt":
    LIBSHARED = os.path.join(LIB, "lib" + PRO + ".dll")
    LIBSTATIC = os.path.join(LIB, "lib" + PRO + ".lib")
    TEST_SUFFIX = ".exe"
else:
    LIBSHARED = os.path.join(LIB, "lib" + PRO + ".so")
    LIBSTATIC = os.path.join(LIB, "lib" + PRO + ".a")
    TEST_SUFFIX = ""


def find_c_files(root):
    found = []
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [name for name in sorted(dirnames) if not name.startswith(".")]
        for name in sorted(filenames):
            if name.startswith(".") or not name.endswith(".c"):
                continue
            found.append(os.path.join(dirpath, name))
    found.sort()
    return found


CFILES = find_c_files(SRC)
TSTFILES = find_c_files(TST)


def run_command(cmd):
    try:
        return subprocess.run(cmd, check=False).returncode
    except OSError as exc:
        print("error: failed to run %s: %s" % (cmd[0], exc))
        return 1


def build_library():
    os.makedirs(LIB, exist_ok=True)
    ofiles = []
    for file in CFILES:
        obj = file[:-2] + ".o"
        dep = file[:-2] + ".d"
        ofiles.append(obj)
        print("compile %s to %s" % (file, obj))
        cmd = CC_CMD + CFLAGS + [
            "-I" + INC, "-I" + SRC_TYPE, "-c", file,
            "-o", obj, "-MD", "-MF", dep,
        ]
        if run_command(cmd) != 0:
            return False
    print("compile %s" % LIBSHARED)
    cmd = CC_CMD + CSFLAGS + ["-o", LIBSHARED] + ofiles + ["-lm"]
    if run_command(cmd) != 0:
        return False
    print("compile %s" % LIBSTATIC)
    try:
        os.remove(LIBSTATIC)
    except FileNotFoundError:
        pass
    cmd = AR_CMD + ARFLAGS + [LIBSTATIC] + ofiles
    if run_command(cmd) != 0:
        return False
    return True


def build_tests():
    compiled = []
    failed = False
    for file in TSTFILES:
        target = file[:-2] + TEST_SUFFIX
        print("compile %s to %s" % (file, target))
        cmd = CC_CMD + CFLAGS + [
            "-I" + INC, "-I" + SRC_TYPE, "-o", target, file,
        ]
        if IS_TCC:
            cmd += [LIBSTATIC, "-lm"]
        else:
            cmd += ["-L" + LIB, "-static", "-l" + PRO, "-lm"]
        if run_command(cmd) != 0:
            failed = True
        else:
            compiled.append(target)
    return (not failed), compiled


def run_tests(targets):
    failed = False
    for target in targets:
        name = os.path.basename(target)
        print("test %s" % target)
        try:
            rc = subprocess.run(
                [os.path.join(".", name)], cwd=TST, check=False
            ).returncode
        except OSError as exc:
            print("error: failed to run %s: %s" % (name, exc))
            rc = 1
        if rc != 0:
            failed = True
    return not failed


def remove_path(path):
    try:
        if os.path.isdir(path) and not os.path.islink(path):
            shutil.rmtree(path)
        elif os.path.exists(path):
            os.remove(path)
    except OSError as exc:
        print("error: failed to remove %s: %s" % (path, exc))


def clean_files():
    for file in CFILES:
        obj = file[:-2] + ".o"
        dep = file[:-2] + ".d"
        print("clean %s" % obj)
        remove_path(obj)
        print("clean %s" % dep)
        remove_path(dep)
    print("clean %s" % LIBSHARED)
    remove_path(LIBSHARED)
    print("clean %s" % LIBSTATIC)
    remove_path(LIBSTATIC)
    for file in TSTFILES:
        target = file[:-2] + TEST_SUFFIX
        print("clean %s" % target)
        remove_path(target)


def print_help(prog):
    print("%s <target>" % prog)
    print("<target>: ")
    print("                    compile cgraph")
    print("          all       compile cgraph")
    print("          test      test cgraph")
    print("          clean     clean all the generated files")
    print("          distclean clean all the generated files and directories")
    print("          help      commands to this program")


def main(argv):
    prog = argv[0] if argv else "compile.xsh"
    target = argv[1] if len(argv) > 1 else "all"
    if target == "all":
        return 0 if build_library() else 1
    if target == "test":
        if not build_library():
            return 1
        build_ok, compiled = build_tests()
        run_ok = run_tests(compiled)
        return 0 if (build_ok and run_ok) else 1
    if target == "clean":
        clean_files()
        return 0
    if target == "distclean":
        clean_files()
        print("clean %s" % LIB)
        remove_path(LIB)
        return 0
    if target in ("help", "--help", "-h"):
        print_help(prog)
        return 0
    print("%s is an unsupported command" % target)
    print('use "%s help" to know all supported commands' % prog)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
