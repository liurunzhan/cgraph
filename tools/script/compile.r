#!/usr/bin/Rscript

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

PRO <- "cgraph"
DIR <- "."
INC <- file.path(DIR, "include")
SRC <- file.path(DIR, "src")
SRC_TYPE <- file.path(SRC, "type")
TST <- file.path(DIR, "tests")
LIB <- file.path(DIR, "lib")

env_or <- function(name, default) {
  value <- Sys.getenv(name, unset = "")
  if (nzchar(value)) value else default
}

split_args <- function(value) {
  value <- trimws(value)
  if (!nzchar(value)) {
    return(character())
  }
  scan(text = value, what = character(), quiet = TRUE, comment.char = "")
}

CC <- env_or("CC", "cc")
AR <- env_or("AR", "ar")
MODE <- env_or("MODE", "debug")
CSFLAGS <- env_or("CSFLAGS", "-shared")
ARFLAGS <- env_or("ARFLAGS", "-rcs")
EXTRA_CFLAGS <- env_or("CFLAGS", "")

CFLAGS <- "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if (nzchar(EXTRA_CFLAGS)) {
  CFLAGS <- paste(CFLAGS, EXTRA_CFLAGS)
}
if (CC != "tcc") {
  CFLAGS <- paste(CFLAGS, "-pedantic-errors")
}
if (MODE == "debug") {
  CFLAGS <- paste(CFLAGS, "-g -DDEBUG -O0")
} else if (MODE == "release") {
  CFLAGS <- paste(CFLAGS, "-O2")
}

CC_ARGS <- split_args(CC)
AR_ARGS <- split_args(AR)
CFLAG_ARGS <- split_args(CFLAGS)
CSFLAG_ARGS <- split_args(CSFLAGS)
ARFLAG_ARGS <- split_args(ARFLAGS)

# get all source files recursively, including the root of src
find_cfiles <- function(base) {
  files <- list.files(base, pattern = "\\.c$", recursive = TRUE, full.names = TRUE, all.files = FALSE)
  files <- files[!grepl("/\\.", files)]
  sort(files)
}

CFILES <- find_cfiles(SRC)
TSTFILES <- find_cfiles(TST)

if (.Platform$OS.type == "windows") {
  # target files
  LIBSHARED <- file.path(LIB, paste("lib", PRO, ".dll", sep = ""))
  LIBSTATIC <- file.path(LIB, paste("lib", PRO, ".lib", sep = ""))
  # test files
  TSTSUFFIX <- ".exe"
} else {
  # target files
  LIBSHARED <- file.path(LIB, paste("lib", PRO, ".so", sep = ""))
  LIBSTATIC <- file.path(LIB, paste("lib", PRO, ".a", sep = ""))
  # test files
  TSTSUFFIX <- ""
}

run_command <- function(program, args = character()) {
  status <- system2(program, args)
  status == 0
}

remove_file <- function(path) {
  suppressWarnings(unlink(path, force = TRUE))
}

build_library <- function() {
  if (!dir.exists(LIB)) {
    dir.create(LIB)
  }
  OFILES <- character()
  for (file in CFILES) {
    obj <- sub("\\.c$", ".o", file)
    dep <- sub("\\.c$", ".d", file)
    cat(sprintf("compile %s to %s\n", file, obj))
    args <- c(CC_ARGS[-1], CFLAG_ARGS, paste0("-I", INC), paste0("-I", SRC_TYPE),
      "-c", file, "-o", obj, "-MD", "-MF", dep)
    if (!run_command(CC_ARGS[1], args)) return(FALSE)
    OFILES <- c(OFILES, obj)
  }
  cat(sprintf("compile %s\n", LIBSHARED))
  args <- c(CC_ARGS[-1], CSFLAG_ARGS, "-o", LIBSHARED, OFILES, "-lm")
  if (!run_command(CC_ARGS[1], args)) return(FALSE)
  cat(sprintf("compile %s\n", LIBSTATIC))
  remove_file(LIBSTATIC)
  args <- c(AR_ARGS[-1], ARFLAG_ARGS, LIBSTATIC, OFILES)
  if (!run_command(AR_ARGS[1], args)) return(FALSE)
  TRUE
}

build_tests <- function() {
  failed <- FALSE
  BUILT <- character()
  for (file in TSTFILES) {
    target <- sub("\\.c$", TSTSUFFIX, file)
    cat(sprintf("compile %s to %s\n", file, target))
    if (grepl("tcc", CC, fixed = TRUE)) {
      link <- c(LIBSTATIC, "-lm")
    } else {
      link <- c(paste0("-L", LIB), "-static", paste0("-l", PRO), "-lm")
    }
    args <- c(CC_ARGS[-1], CFLAG_ARGS, paste0("-I", INC), paste0("-I", SRC_TYPE),
      "-o", target, file, link)
    if (run_command(CC_ARGS[1], args)) {
      BUILT <- c(BUILT, target)
    } else {
      failed <- TRUE
    }
  }
  old <- getwd()
  for (target in BUILT) {
    name <- basename(target)
    cat(sprintf("test %s\n", target))
    setwd(dirname(target))
    exe <- normalizePath(name)
    ok <- run_command(exe, character())
    setwd(old)
    if (!ok) failed <- TRUE
  }
  !failed
}

clean_files <- function() {
  for (file in CFILES) {
    obj <- sub("\\.c$", ".o", file)
    dep <- sub("\\.c$", ".d", file)
    cat(sprintf("clean %s\n", obj))
    remove_file(obj)
    cat(sprintf("clean %s\n", dep))
    remove_file(dep)
  }
  cat(sprintf("clean %s\n", LIBSHARED))
  remove_file(LIBSHARED)
  cat(sprintf("clean %s\n", LIBSTATIC))
  remove_file(LIBSTATIC)
  for (file in TSTFILES) {
    target <- sub("\\.c$", TSTSUFFIX, file)
    cat(sprintf("clean %s\n", target))
    remove_file(target)
  }
}

argv_all <- commandArgs()
file_arg <- grep("^--file=", argv_all, value = TRUE)
script_name <- if (length(file_arg) > 0) sub("^--file=", "", file_arg[1]) else "compile.r"

args <- commandArgs(trailingOnly = TRUE)
target <- if (length(args) == 0) "all" else args[1]
if (target == "all") {
  if (!build_library()) quit(status = 1, save = "no")
} else if (target == "test") {
  if (!build_library()) quit(status = 1, save = "no")
  if (!build_tests()) quit(status = 1, save = "no")
} else if (target == "clean") {
  clean_files()
} else if (target == "distclean") {
  clean_files()
  cat(sprintf("clean %s\n", LIB))
  suppressWarnings(unlink(LIB, recursive = TRUE, force = TRUE))
} else if (target == "help" || target == "--help" || target == "-h") {
  cat(sprintf("%s <target>\n", script_name))
  cat("<target>: \n")
  cat("                    compile cgraph\n")
  cat("          all       compile cgraph\n")
  cat("          test      test cgraph\n")
  cat("          clean     clean all the generated files\n")
  cat("          distclean clean all the generated files and directories\n")
  cat("          help      commands to this program\n")
} else {
  cat(sprintf("%s is an unsupported command\n", target))
  cat(sprintf("use \"%s help\" to know all supported commands\n", script_name))
  quit(status = 1, save = "no")
}
