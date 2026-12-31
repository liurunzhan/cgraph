#!/usr/bin/python

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

import os
import shutil
import subprocess
import sys

# Locate the repository root from this script's location so the script also
# works when invoked through tools/script or from another working directory.
def find_repo_root():
  path = os.path.dirname(os.path.abspath(__file__))
  while True:
    if os.path.isdir(os.path.join(path, "src")) and os.path.isdir(os.path.join(path, "tests")):
      return path
    parent = os.path.dirname(path)
    if parent == path:
      return os.getcwd()
    path = parent


os.chdir(find_repo_root())

PRO = "cgraph"
DIR = "."
INC = os.path.join(DIR, "include")
SRC = os.path.join(DIR, "src")
SRC_TYPE = os.path.join(SRC, "type")
TST = os.path.join(DIR, "tests")
LIB = os.path.join(DIR, "lib")


def env_or(name, default):
  value = os.environ.get(name)
  if value is None or value == "":
    return default
  return value


def split_command(value):
  """Split a command string into arguments without shell semantics."""
  args = []
  token = ""
  has_value = False
  quote = ""
  i = 0
  while i < len(value):
    ch = value[i]
    if quote:
      if ch == quote:
        quote = ""
      elif ch == "\\" and quote == '"' and i + 1 < len(value) and value[i + 1] in ('"', '\\'):
        i += 1
        token += value[i]
      else:
        token += ch
    elif ch in ('"', "'"):
      quote = ch
      has_value = True
    elif ch.isspace():
      if has_value:
        args.append(token)
        token = ""
        has_value = False
    else:
      token += ch
      has_value = True
    i += 1
  if has_value:
    args.append(token)
  return args


CC = env_or("CC", "cc")
AR = env_or("AR", "ar")
MODE = env_or("MODE", "debug")
CSFLAGS = env_or("CSFLAGS", "-shared")
ARFLAGS = env_or("ARFLAGS", "-rcs")
EXTRA_CFLAGS = env_or("CFLAGS", "")

CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if EXTRA_CFLAGS:
  CFLAGS += " " + EXTRA_CFLAGS
if CC != "tcc":
  CFLAGS += " -pedantic-errors"
if MODE == "debug":
  CFLAGS += " -g -DDEBUG -O0"
elif MODE == "release":
  CFLAGS += " -O2"


# source files
def find_cfiles(base):
  result = []
  for root, dirs, files in os.walk(base):
    dirs[:] = sorted(d for d in dirs if not d.startswith("."))
    for file in files:
      if not file.startswith(".") and file.endswith(".c"):
        result.append(os.path.join(root, file))
  result.sort()
  return result


CFILES = find_cfiles(SRC)
TSTFILES = find_cfiles(TST)

# target files
if os.name == "nt" or sys.platform.startswith("win"):
  LIBSHARED = os.path.join(LIB, "lib{}.dll".format(PRO))
  LIBSTATIC = os.path.join(LIB, "lib{}.lib".format(PRO))
  TSTSUFFIX = ".exe"
else:
  LIBSHARED = os.path.join(LIB, "lib{}.so".format(PRO))
  LIBSTATIC = os.path.join(LIB, "lib{}.a".format(PRO))
  TSTSUFFIX = ""


def run_command(command):
  return subprocess.run(command, check=False).returncode == 0


def remove_file(path):
  try:
    os.remove(path)
  except OSError:
    pass


def build_library():
  os.makedirs(LIB, exist_ok=True)
  ofiles = []
  for file in CFILES:
    obj = file[:-2] + ".o"
    dep = file[:-2] + ".d"
    print("compile {} to {}".format(file, obj))
    command = split_command(CC) + split_command(CFLAGS) + [
      "-I" + INC, "-I" + SRC_TYPE, "-c", file, "-o", obj, "-MD", "-MF", dep
    ]
    if not run_command(command):
      return False
    ofiles.append(obj)
  print("compile {}".format(LIBSHARED))
  command = split_command(CC) + split_command(CSFLAGS) + ["-o", LIBSHARED] + ofiles + ["-lm"]
  if not run_command(command):
    return False
  print("compile {}".format(LIBSTATIC))
  remove_file(LIBSTATIC)
  command = split_command(AR) + split_command(ARFLAGS) + [LIBSTATIC] + ofiles
  return run_command(command)


def build_tests():
  failed = False
  built = []
  for file in TSTFILES:
    target = file[:-2] + TSTSUFFIX
    print("compile {} to {}".format(file, target))
    if "tcc" in CC:
      link = [LIBSTATIC, "-lm"]
    else:
      link = ["-L" + LIB, "-static", "-l" + PRO, "-lm"]
    command = split_command(CC) + split_command(CFLAGS) + [
      "-I" + INC, "-I" + SRC_TYPE, "-o", target, file
    ] + link
    if run_command(command):
      built.append(target)
    else:
      failed = True
  for target in built:
    directory = os.path.dirname(target) or "."
    executable = os.path.abspath(target)
    print("test {}".format(target))
    if subprocess.run([executable], cwd=directory, check=False).returncode != 0:
      failed = True
  return not failed


def clean_files():
  for file in CFILES:
    obj = file[:-2] + ".o"
    dep = file[:-2] + ".d"
    print("clean {}".format(obj))
    remove_file(obj)
    print("clean {}".format(dep))
    remove_file(dep)
  print("clean {}".format(LIBSHARED))
  remove_file(LIBSHARED)
  print("clean {}".format(LIBSTATIC))
  remove_file(LIBSTATIC)
  for file in TSTFILES:
    target = file[:-2] + TSTSUFFIX
    print("clean {}".format(target))
    remove_file(target)


def print_help(program):
  print("{} <target>".format(program))
  print("<target>: ")
  print("                    compile cgraph")
  print("          all       compile cgraph")
  print("          test      test cgraph")
  print("          clean     clean all the generated files")
  print("          distclean clean all the generated files and directories")
  print("          help      commands to this program")


def main():
  target = sys.argv[1] if len(sys.argv) > 1 else "all"
  if target == "all":
    sys.exit(0 if build_library() else 1)
  elif target == "test":
    if not build_library():
      sys.exit(1)
    if not build_tests():
      sys.exit(1)
    sys.exit(0)
  elif target == "clean":
    clean_files()
  elif target == "distclean":
    clean_files()
    print("clean {}".format(LIB))
    shutil.rmtree(LIB, ignore_errors=True)
  elif target in ("help", "--help", "-h"):
    print_help(sys.argv[0])
  else:
    print("{} is an unsupported command".format(target))
    print("use \"{} help\" to know all supported commands".format(sys.argv[0]))
    sys.exit(1)


if __name__ == "__main__":
  main()
