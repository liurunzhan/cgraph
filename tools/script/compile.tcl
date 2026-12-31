#!/usr/bin/tclsh

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

set PRO "cgraph"
set DIR "."
set INC [file join ${DIR} "include"]
set SRC [file join ${DIR} "src"]
set SRC_TYPE [file join ${SRC} "type"]
set TST [file join ${DIR} "tests"]
set LIB [file join ${DIR} "lib"]

proc env_or {name default} {
  global env
  if {[info exists env($name)] && $env($name) ne ""} {
    return $env($name)
  }
  return $default
}

set CC [env_or "CC" "cc"]
set AR [env_or "AR" "ar"]
set MODE [env_or "MODE" "debug"]
set CSFLAGS [env_or "CSFLAGS" "-shared"]
set ARFLAGS [env_or "ARFLAGS" "-rcs"]
set EXTRA_CFLAGS [env_or "CFLAGS" ""]

set CFLAGS "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
if { $EXTRA_CFLAGS ne "" } {
  append CFLAGS " " $EXTRA_CFLAGS
}
if { $CC ne "tcc" } {
  append CFLAGS " -pedantic-errors"
}
if { $MODE eq "debug" } {
  append CFLAGS " -g -DDEBUG -O0"
} elseif { $MODE eq "release" } {
  append CFLAGS " -O2"
}

proc command_tokens {cmd} {
  return [regexp -all -inline {\S+} $cmd]
}

set CC_TOKENS [command_tokens $CC]
set AR_TOKENS [command_tokens $AR]
set CFLAGS_TOKENS [command_tokens $CFLAGS]
set CSFLAGS_TOKENS [command_tokens $CSFLAGS]
set ARFLAGS_TOKENS [command_tokens $ARFLAGS]

# source files
proc find_cfiles {path} {
  set files {}
  foreach file [glob -nocomplain -types f -directory $path *.c] {
    set name [file tail $file]
    if { ![string match ".*" $name] } {
      lappend files $file
    }
  }
  foreach dir [glob -nocomplain -types d -directory $path *] {
    set name [file tail $dir]
    if { ![string match ".*" $name] } {
      foreach file [find_cfiles $dir] {
        lappend files $file
      }
    }
  }
  return [lsort $files]
}

set CFILES [find_cfiles $SRC]
set TSTFILES [find_cfiles $TST]

if { $tcl_platform(platform) eq "windows" } {
  set LIBSHARED [file join ${LIB} "lib${PRO}.dll"]
  set LIBSTATIC [file join ${LIB} "lib${PRO}.lib"]
  set TSTSUFFIX ".exe"
  set EXEPREFIX ".\\"
} else {
  set LIBSHARED [file join ${LIB} "lib${PRO}.so"]
  set LIBSTATIC [file join ${LIB} "lib${PRO}.a"]
  set TSTSUFFIX ""
  set EXEPREFIX "./"
}

proc run_command {cmd} {
  if { [catch {exec -ignorestderr {*}$cmd} output] } {
    if { [string length $output] > 0 } {
      puts stderr $output
    }
    return 0
  }
  if { [string length $output] > 0 } {
    puts stdout $output
  }
  return 1
}

proc build_library {} {
  global CFILES CC_TOKENS CFLAGS_TOKENS INC SRC_TYPE LIB LIBSHARED LIBSTATIC CSFLAGS_TOKENS AR_TOKENS ARFLAGS_TOKENS
  file mkdir $LIB
  set ofiles {}
  foreach file $CFILES {
    regsub {\.c$} $file .o obj
    regsub {\.c$} $file .d dep
    puts "compile ${file} to ${obj}"
    set cmd [concat $CC_TOKENS $CFLAGS_TOKENS [list -I$INC -I$SRC_TYPE -c $file -o $obj -MD -MF $dep]]
    if { ![run_command $cmd] } {
      return 0
    }
    lappend ofiles $obj
  }
  puts "compile ${LIBSHARED}"
  set cmd [concat $CC_TOKENS $CSFLAGS_TOKENS [list -o $LIBSHARED] $ofiles [list -lm]]
  if { ![run_command $cmd] } {
    return 0
  }
  puts "compile ${LIBSTATIC}"
  catch { file delete -force $LIBSTATIC }
  set cmd [concat $AR_TOKENS $ARFLAGS_TOKENS [list $LIBSTATIC] $ofiles]
  if { ![run_command $cmd] } {
    return 0
  }
  return 1
}

proc build_tests {} {
  global TSTFILES TSTSUFFIX TST LIB LIBSTATIC PRO CC CC_TOKENS CFLAGS_TOKENS INC SRC_TYPE EXEPREFIX
  set failed 0
  set built {}
  foreach file $TSTFILES {
    regsub {\.c$} $file $TSTSUFFIX target
    puts "compile ${file} to ${target}"
    if { [string first "tcc" $CC] >= 0 } {
      set link [list $LIBSTATIC -lm]
    } else {
      set link [list -L$LIB -static -l$PRO -lm]
    }
    set cmd [concat $CC_TOKENS $CFLAGS_TOKENS [list -I$INC -I$SRC_TYPE -o $target $file] $link]
    if { [run_command $cmd] } {
      lappend built $target
    } else {
      set failed 1
    }
  }
  set old [pwd]
  foreach target $built {
    set name [file tail $target]
    puts "test ${target}"
    if { [catch {cd $TST} err] } {
      puts stderr $err
      set failed 1
      continue
    }
    if { ![run_command [list ${EXEPREFIX}${name}]] } {
      set failed 1
    }
    cd $old
  }
  return [expr {!$failed}]
}

proc remove_file {path} {
  catch { file delete -force $path }
}

proc clean_files {} {
  global CFILES LIBSHARED LIBSTATIC TSTFILES TSTSUFFIX
  foreach file $CFILES {
    regsub {\.c$} $file .o obj
    regsub {\.c$} $file .d dep
    puts "clean ${obj}"
    remove_file $obj
    puts "clean ${dep}"
    remove_file $dep
  }
  puts "clean ${LIBSHARED}"
  remove_file $LIBSHARED
  puts "clean ${LIBSTATIC}"
  remove_file $LIBSTATIC
  foreach file $TSTFILES {
    regsub {\.c$} $file $TSTSUFFIX target
    puts "clean ${target}"
    remove_file $target
  }
}

if { $argc == 0 } {
  set target "all"
} else {
  set target [lindex $argv 0]
}
if { $target eq "all" } {
  if { ![build_library] } { exit 1 }
} elseif { $target eq "test" } {
  if { ![build_library] } { exit 1 }
  if { ![build_tests] } { exit 1 }
} elseif { $target eq "clean" } {
  clean_files
} elseif { $target eq "distclean" } {
  clean_files
  puts "clean ${LIB}"
  catch { file delete -force $LIB }
} elseif { $target eq "help" || $target eq "--help" || $target eq "-h" } {
  puts "$argv0 <target>"
  puts "<target>: "
  puts "                    compile cgraph"
  puts "          all       compile cgraph"
  puts "          test      test cgraph"
  puts "          clean     clean all the generated files"
  puts "          distclean clean all the generated files and directories"
  puts "          help      commands to this program"
} else {
  puts "$target is an unsupported command"
  puts "use \"$argv0 help\" to know all supported commands"
  exit 1
}
