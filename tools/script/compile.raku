#!/usr/bin/perl6

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

use v6;

my $PRO = "cgraph";
my $DIR = ".";
my $INC = ~$DIR.IO.add("include");
my $SRC = ~$DIR.IO.add("src");
my $SRC_TYPE = ~$SRC.IO.add("type");
my $TST = ~$DIR.IO.add("tests");
my $LIB = ~$DIR.IO.add("lib");

sub env-or($name, $default) {
  my $value = %*ENV{$name};
  if $value.defined and $value.chars > 0 {
    return $value;
  }
  return $default;
}

my $CC = env-or("CC", "cc");
my $AR = env-or("AR", "ar");
my $MODE = env-or("MODE", "debug");
my $CSFLAGS = env-or("CSFLAGS", "-shared");
my $ARFLAGS = env-or("ARFLAGS", "-rcs");
my $EXTRA_CFLAGS = env-or("CFLAGS", "");

my $CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
$CFLAGS ~= " " ~ $EXTRA_CFLAGS if $EXTRA_CFLAGS ne "";
$CFLAGS ~= " -pedantic-errors" if $CC ne "tcc";
if $MODE eq "debug" {
  $CFLAGS ~= " -g -DDEBUG -O0";
} elsif $MODE eq "release" {
  $CFLAGS ~= " -O2";
}

sub split-args($value) {
  return $value.words;
}

my @CC_ARGS = split-args($CC);
my @AR_ARGS = split-args($AR);
my @CFLAG_ARGS = split-args($CFLAGS);
my @CSFLAG_ARGS = split-args($CSFLAGS);
my @ARFLAG_ARGS = split-args($ARFLAGS);

# source files
sub find-cfiles($base) {
  my @files;
  for dir($base) -> $item {
    my $name = $item.basename;
    next if $name.starts-with(".");
    if $item.d {
      @files.append: find-cfiles(~$item);
    } elsif $item.f and $name.ends-with(".c") {
      @files.push(~$item);
    }
  }
  return @files.sort;
}

my @CFILES = find-cfiles($SRC);
my @TSTFILES = find-cfiles($TST);

my $IS_WIN = $*VM.osname eq "MSWin32";
my $LIBSHARED = ~$LIB.IO.add("lib$PRO" ~ ($IS_WIN ?? ".dll" !! ".so"));
my $LIBSTATIC = ~$LIB.IO.add("lib$PRO" ~ ($IS_WIN ?? ".lib" !! ".a"));
my $TSTSUFFIX = $IS_WIN ?? ".exe" !! "";

sub run-command(@argv, $cwd = $*CWD) {
  my $proc = run(|@argv, :cwd($cwd));
  return $proc.exitcode == 0;
}

sub build-library() {
  mkdir $LIB unless $LIB.IO.e;
  my @ofiles;
  for @CFILES -> $file {
    my $obj = $file.subst(/\.c$/, ".o");
    my $dep = $file.subst(/\.c$/, ".d");
    say "compile $file to $obj";
    my @command = @CC_ARGS;
    @command.append: @CFLAG_ARGS;
    @command.append: ("-I$INC", "-I$SRC_TYPE", "-c", $file, "-o", $obj, "-MD", "-MF", $dep);
    return False unless run-command(@command);
    @ofiles.push($obj);
  }
  say "compile $LIBSHARED";
  my @shared-command = @CC_ARGS;
  @shared-command.append: @CSFLAG_ARGS;
  @shared-command.append: ("-o", $LIBSHARED);
  @shared-command.append: @ofiles;
  @shared-command.push: "-lm";
  return False unless run-command(@shared-command);
  say "compile $LIBSTATIC";
  try $LIBSTATIC.IO.unlink;
  my @static-command = @AR_ARGS;
  @static-command.append: @ARFLAG_ARGS;
  @static-command.push: $LIBSTATIC;
  @static-command.append: @ofiles;
  return False unless run-command(@static-command);
  return True;
}

sub build-tests() {
  my $failed = False;
  my @built;
  for @TSTFILES -> $file {
    my $target = $file.subst(/\.c$/, $TSTSUFFIX);
    say "compile $file to $target";
    my @link;
    if $CC.contains("tcc") {
      @link = ($LIBSTATIC, "-lm");
    } else {
      @link = ("-L$LIB", "-static", "-l$PRO", "-lm");
    }
    my @command = @CC_ARGS;
    @command.append: @CFLAG_ARGS;
    @command.append: ("-I$INC", "-I$SRC_TYPE", "-o", $target, $file);
    @command.append: @link;
    if run-command(@command) {
      @built.push($target);
    } else {
      $failed = True;
    }
  }
  for @built -> $target {
    my $target-io = $target.IO;
    say "test $target";
    $failed = True unless run-command([~$target-io.absolute], $target-io.parent);
  }
  return !$failed;
}

sub remove-tree($path) {
  my $io = $path.IO;
  return unless $io.e;
  if $io.d {
    for dir($path) -> $item {
      remove-tree(~$item);
    }
    try $io.rmdir;
  } else {
    try $io.unlink;
  }
}

sub clean-files() {
  for @CFILES -> $file {
    my $obj = $file.subst(/\.c$/, ".o");
    my $dep = $file.subst(/\.c$/, ".d");
    say "clean $obj";
    try $obj.IO.unlink;
    say "clean $dep";
    try $dep.IO.unlink;
  }
  say "clean $LIBSHARED";
  try $LIBSHARED.IO.unlink;
  say "clean $LIBSTATIC";
  try $LIBSTATIC.IO.unlink;
  for @TSTFILES -> $file {
    my $target = $file.subst(/\.c$/, $TSTSUFFIX);
    say "clean $target";
    try $target.IO.unlink;
  }
}

my @args = @*ARGS;
my $target = @args.elems > 0 ?? @args[0] !! "all";
if $target eq "all" {
  exit 1 unless build-library();
} elsif $target eq "test" {
  exit 1 unless build-library();
  exit 1 unless build-tests();
} elsif $target eq "clean" {
  clean-files();
} elsif $target eq "distclean" {
  clean-files();
  say "clean $LIB";
  remove-tree($LIB);
} elsif $target eq "help" or $target eq "--help" or $target eq "-h" {
  my $script = $*PROGRAM-NAME;
  say "$script <target>";
  say "<target>: ";
  say "                    compile cgraph";
  say "          all       compile cgraph";
  say "          test      test cgraph";
  say "          clean     clean all the generated files";
  say "          distclean clean all the generated files and directories";
  say "          help      commands to this program";
} else {
  say "$target is an unsupported command";
  say "use \"$*PROGRAM-NAME help\" to know all supported commands";
  exit 1;
}
