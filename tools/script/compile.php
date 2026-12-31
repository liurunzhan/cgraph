#!/usr/bin/env php
<?php

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

declare(strict_types=1);

function env_or(string $name, string $default): string {
  $value = getenv($name);
  if ($value === false || $value === "") {
    return $default;
  }
  return $value;
}

function split_command(string $value): array {
  $args = array();
  $current = "";
  $has_value = false;
  $quote = "";
  $length = strlen($value);
  for ($i = 0; $i < $length; $i++) {
    $ch = $value[$i];
    if ($quote !== "") {
      if ($ch === $quote) {
        $quote = "";
      } elseif ($ch === "\\" && $quote === '"' && $i + 1 < $length
          && ($value[$i + 1] === '"' || $value[$i + 1] === "\\")) {
        $i++;
        $current .= $value[$i];
      } else {
        $current .= $ch;
      }
      continue;
    }
    if ($ch === '"' || $ch === "'") {
      $quote = $ch;
      $has_value = true;
    } elseif (ctype_space($ch)) {
      if ($has_value) {
        $args[] = $current;
        $current = "";
        $has_value = false;
      }
    } else {
      $current .= $ch;
      $has_value = true;
    }
  }
  if ($has_value) {
    $args[] = $current;
  }
  return $args;
}

$PRO = "cgraph";
$DIR = ".";
$INC = $DIR . DIRECTORY_SEPARATOR . "include";
$SRC = $DIR . DIRECTORY_SEPARATOR . "src";
$SRC_TYPE = $SRC . DIRECTORY_SEPARATOR . "type";
$TST = $DIR . DIRECTORY_SEPARATOR . "tests";
$LIB = $DIR . DIRECTORY_SEPARATOR . "lib";

$CC = env_or("CC", "cc");
$AR = env_or("AR", "ar");
$MODE = env_or("MODE", "debug");
$CSFLAGS = env_or("CSFLAGS", "-shared");
$ARFLAGS = env_or("ARFLAGS", "-rcs");
$EXTRA_CFLAGS = env_or("CFLAGS", "");

$CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
if ($EXTRA_CFLAGS !== "") {
  $CFLAGS .= " " . $EXTRA_CFLAGS;
}
if ($CC !== "tcc") {
  $CFLAGS .= " -pedantic-errors";
}
if ($MODE === "debug") {
  $CFLAGS .= " -g -DDEBUG -O0";
} elseif ($MODE === "release") {
  $CFLAGS .= " -O2";
}

$CC_CMD = split_command($CC);
$AR_CMD = split_command($AR);
$CFLAG_ARGS = split_command($CFLAGS);
$CSFLAG_ARGS = split_command($CSFLAGS);
$ARFLAG_ARGS = split_command($ARFLAGS);

# source files
# get all source files recursively, including the root of src
function find_cfiles(string $path): array {
  $files = array();
  $din = opendir($path);
  if ($din === false) {
    return $files;
  }
  while (false !== ($item = readdir($din))) {
    if ($item === "." || $item === ".." || substr($item, 0, 1) === ".") {
      continue;
    }
    $subpath = $path . DIRECTORY_SEPARATOR . $item;
    if (is_dir($subpath)) {
      foreach (find_cfiles($subpath) as $file) {
        array_push($files, $file);
      }
    } elseif (is_file($subpath) && preg_match("/\.c$/", $item)) {
      array_push($files, $subpath);
    }
  }
  closedir($din);
  sort($files);
  return $files;
}

$CFILES = find_cfiles($SRC);
$TSTFILES = find_cfiles($TST);

if (PHP_OS == "WIN32" || PHP_OS == "winnt" || PHP_OS == "Windows") {
  # target files
  $LIBSHARED = $LIB . DIRECTORY_SEPARATOR . "lib{$PRO}.dll";
  $LIBSTATIC = $LIB . DIRECTORY_SEPARATOR . "lib{$PRO}.lib";
  # test files
  $TSTSUFFIX = ".exe";
} else {
  # target files
  $LIBSHARED = $LIB . DIRECTORY_SEPARATOR . "lib{$PRO}.so";
  $LIBSTATIC = $LIB . DIRECTORY_SEPARATOR . "lib{$PRO}.a";
  # test files
  $TSTSUFFIX = "";
}

function run_command(array $command, ?string $cwd = null): bool {
  $descriptors = array(
    0 => array("file", "php://stdin", "r"),
    1 => array("file", "php://stdout", "w"),
    2 => array("file", "php://stderr", "w"),
  );
  $process = @proc_open($command, $descriptors, $pipes, $cwd);
  if (!is_resource($process)) {
    return false;
  }
  return proc_close($process) === 0;
}

function remove_file(string $path): void {
  if (file_exists($path) || is_link($path)) {
    unlink($path);
  }
}

function remove_tree(string $path): void {
  if (!file_exists($path) && !is_link($path)) {
    return;
  }
  if (is_dir($path) && !is_link($path)) {
    $din = opendir($path);
    if ($din !== false) {
      while (false !== ($item = readdir($din))) {
        if ($item === "." || $item === "..") {
          continue;
        }
        remove_tree($path . DIRECTORY_SEPARATOR . $item);
      }
      closedir($din);
    }
    rmdir($path);
  } else {
    unlink($path);
  }
}

function build_library(): bool {
  global $LIB, $CFILES, $INC, $SRC_TYPE, $LIBSHARED, $LIBSTATIC;
  global $CC_CMD, $AR_CMD, $CFLAG_ARGS, $CSFLAG_ARGS, $ARFLAG_ARGS;
  if (!is_dir($LIB)) {
    if (!mkdir($LIB)) {
      return false;
    }
  }
  $OFILES = array();
  foreach ($CFILES as $file) {
    $obj = preg_replace("/\.c$/", ".o", $file);
    $dep = preg_replace("/\.c$/", ".d", $file);
    echo("compile {$file} to {$obj}\n");
    $cmd = array_merge($CC_CMD, $CFLAG_ARGS, array(
      "-I{$INC}", "-I{$SRC_TYPE}", "-c", $file, "-o", $obj, "-MD", "-MF", $dep
    ));
    if (!run_command($cmd)) {
      return false;
    }
    array_push($OFILES, $obj);
  }
  echo("compile {$LIBSHARED}\n");
  $cmd = array_merge($CC_CMD, $CSFLAG_ARGS, array("-o", $LIBSHARED), $OFILES, array("-lm"));
  if (!run_command($cmd)) {
    return false;
  }
  echo("compile {$LIBSTATIC}\n");
  remove_file($LIBSTATIC);
  $cmd = array_merge($AR_CMD, $ARFLAG_ARGS, array($LIBSTATIC), $OFILES);
  if (!run_command($cmd)) {
    return false;
  }
  return true;
}

function build_tests(): bool {
  global $TSTFILES, $TSTSUFFIX, $CC, $INC, $SRC_TYPE, $LIB, $PRO, $LIBSTATIC;
  global $CC_CMD, $CFLAG_ARGS;
  $failed = false;
  $BUILT = array();
  foreach ($TSTFILES as $file) {
    $target = preg_replace("/\.c$/", $TSTSUFFIX, $file);
    echo("compile {$file} to {$target}\n");
    if (strpos($CC, "tcc") !== false) {
      $link = array($LIBSTATIC, "-lm");
    } else {
      $link = array("-L{$LIB}", "-static", "-l{$PRO}", "-lm");
    }
    $cmd = array_merge($CC_CMD, $CFLAG_ARGS, array(
      "-I{$INC}", "-I{$SRC_TYPE}", "-o", $target, $file
    ), $link);
    if (run_command($cmd)) {
      array_push($BUILT, $target);
    } else {
      $failed = true;
    }
  }
  foreach ($BUILT as $target) {
    echo("test {$target}\n");
    $exe = realpath($target);
    if ($exe === false) {
      $exe = $target;
    }
    if (!run_command(array($exe), dirname($target))) {
      $failed = true;
    }
  }
  return !$failed;
}

function clean_files(): void {
  global $CFILES, $LIBSHARED, $LIBSTATIC, $TSTFILES, $TSTSUFFIX;
  foreach ($CFILES as $file) {
    $obj = preg_replace("/\.c$/", ".o", $file);
    $dep = preg_replace("/\.c$/", ".d", $file);
    echo("clean {$obj}\n");
    remove_file($obj);
    echo("clean {$dep}\n");
    remove_file($dep);
  }
  echo("clean {$LIBSHARED}\n");
  remove_file($LIBSHARED);
  echo("clean {$LIBSTATIC}\n");
  remove_file($LIBSTATIC);
  foreach ($TSTFILES as $file) {
    $target = preg_replace("/\.c$/", $TSTSUFFIX, $file);
    echo("clean {$target}\n");
    remove_file($target);
  }
}

$args = $argv;
$target = ($argc > 1) ? $args[1] : "all";
if ($target === "all") {
  exit(build_library() ? 0 : 1);
} elseif ($target === "test") {
  if (!build_library()) {
    exit(1);
  }
  if (!build_tests()) {
    exit(1);
  }
  exit(0);
} elseif ($target === "clean") {
  clean_files();
} elseif ($target === "distclean") {
  clean_files();
  echo("clean {$LIB}\n");
  remove_tree($LIB);
} elseif ($target === "help" || $target === "--help" || $target === "-h") {
  echo("{$args[0]} <target>\n");
  echo("<target>: \n");
  echo("                    compile cgraph\n");
  echo("          all       compile cgraph\n");
  echo("          test      test cgraph\n");
  echo("          clean     clean all the generated files\n");
  echo("          distclean clean all the generated files and directories\n");
  echo("          help      commands to this program\n");
} else {
  echo("{$target} is an unsupported command\n");
  echo("use \"{$args[0]} help\" to know all supported commands\n");
  exit(1);
}

?>
