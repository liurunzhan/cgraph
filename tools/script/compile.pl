#!/usr/bin/perl -w

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

use strict;
use warnings;
use Cwd qw(getcwd);
use File::Find;
use File::Path qw(remove_tree);
use File::Spec;
use File::Basename qw(basename dirname);

sub env_or {
  my ($name, $default) = @_;
  return (defined $ENV{$name} && $ENV{$name} ne "") ? $ENV{$name} : $default;
}

sub split_args {
  my ($value) = @_;
  my @args;
  my $token = "";
  my $has_value = 0;
  my $quote = "";
  my $length = length($value);
  for (my $i = 0; $i < $length; $i++) {
    my $ch = substr($value, $i, 1);
    if ($quote ne "") {
      if ($ch eq $quote) {
        $quote = "";
      } elsif ($ch eq "\\" && $quote eq '"' && $i + 1 < $length &&
               (substr($value, $i + 1, 1) eq '"' || substr($value, $i + 1, 1) eq "\\")) {
        $i++;
        $token .= substr($value, $i, 1);
      } else {
        $token .= $ch;
      }
    } elsif ($ch eq '"' || $ch eq "'") {
      $quote = $ch;
      $has_value = 1;
    } elsif ($ch =~ /\s/) {
      if ($has_value) {
        push @args, $token;
        $token = "";
        $has_value = 0;
      }
    } else {
      $token .= $ch;
      $has_value = 1;
    }
  }
  push @args, $token if $has_value;
  return @args;
}

my $PRO = "cgraph";
my $DIR = ".";
my $INC = File::Spec->catdir($DIR, "include");
my $SRC = File::Spec->catdir($DIR, "src");
my $SRC_TYPE = File::Spec->catdir($SRC, "type");
my $TST = File::Spec->catdir($DIR, "tests");
my $LIB = File::Spec->catdir($DIR, "lib");

my $CC = env_or("CC", "cc");
my $AR = env_or("AR", "ar");
my $MODE = env_or("MODE", "debug");
my $CSFLAGS = env_or("CSFLAGS", "-shared");
my $ARFLAGS = env_or("ARFLAGS", "-rcs");
my $EXTRA_CFLAGS = env_or("CFLAGS", "");

my $CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
$CFLAGS .= " $EXTRA_CFLAGS" if $EXTRA_CFLAGS ne "";
$CFLAGS .= " -pedantic-errors" if $CC ne "tcc";
if ($MODE eq "debug") {
  $CFLAGS .= " -g -DDEBUG -O0";
} elsif ($MODE eq "release") {
  $CFLAGS .= " -O2";
}

my @CC_CMD = split_args($CC);
my @AR_CMD = split_args($AR);
my @CFLAG_ARGS = split_args($CFLAGS);
my @CSFLAG_ARGS = split_args($CSFLAGS);
my @ARFLAG_ARGS = split_args($ARFLAGS);

# source files
sub find_cfiles {
  my ($base) = @_;
  my @files = ();
  find({
    no_chdir => 1,
    wanted => sub {
      my $path = $File::Find::name;
      my $name = $path;
      $name =~ s{.*[/\\]}{};
      if (-d $path) {
        if ($path ne $base && $name =~ /^\./) {
          $File::Find::prune = 1;
        }
        return;
      }
      return if $name =~ /^\./;
      return unless $name =~ /\.c$/;
      push @files, $path;
    }
  }, $base);
  return sort @files;
}

my @CFILES = find_cfiles($SRC);
my @TSTFILES = find_cfiles($TST);

my $LIBSHARED;
my $LIBSTATIC;
my $TSTSUFFIX;
if ($^O eq "MSWin32") {
  # target files
  $LIBSHARED = File::Spec->catfile($LIB, "lib$PRO.dll");
  $LIBSTATIC = File::Spec->catfile($LIB, "lib$PRO.lib");
  # test files
  $TSTSUFFIX = ".exe";
} else {
  # target files
  $LIBSHARED = File::Spec->catfile($LIB, "lib$PRO.so");
  $LIBSTATIC = File::Spec->catfile($LIB, "lib$PRO.a");
  # test files
  $TSTSUFFIX = "";
}

sub run_command {
  my (@argv) = @_;
  return 0 unless @argv;
  system(@argv);
  return $? == 0;
}

sub build_library {
  if (! -d $LIB) {
    mkdir $LIB or do {
      print STDERR "cannot create $LIB\n";
      return 0;
    };
  }
  my @OFILES = ();
  foreach my $file (@CFILES) {
    (my $obj = $file) =~ s/\.c$/.o/;
    (my $dep = $file) =~ s/\.c$/.d/;
    print "compile $file to $obj\n";
    return 0 unless run_command(@CC_CMD, @CFLAG_ARGS,
      "-I$INC", "-I$SRC_TYPE", "-c", $file, "-o", $obj, "-MD", "-MF", $dep);
    push(@OFILES, $obj);
  }
  print "compile $LIBSHARED\n";
  return 0 unless run_command(@CC_CMD, @CSFLAG_ARGS, "-o", $LIBSHARED,
    @OFILES, "-lm");
  print "compile $LIBSTATIC\n";
  unlink $LIBSTATIC;
  return 0 unless run_command(@AR_CMD, @ARFLAG_ARGS, $LIBSTATIC, @OFILES);
  return 1;
}

sub build_tests {
  my $failed = 0;
  my @BUILT = ();
  foreach my $file (@TSTFILES) {
    (my $target = $file) =~ s/\.c$/$TSTSUFFIX/;
    print "compile $file to $target\n";
    my @link;
    if (index($CC, "tcc") >= 0) {
      @link = ($LIBSTATIC, "-lm");
    } else {
      @link = ("-L$LIB", "-static", "-l$PRO", "-lm");
    }
    if (run_command(@CC_CMD, @CFLAG_ARGS, "-I$INC", "-I$SRC_TYPE",
      "-o", $target, $file, @link)) {
      push(@BUILT, $target);
    } else {
      $failed = 1;
    }
  }
  my $old = getcwd();
  foreach my $target (@BUILT) {
    my $dir = dirname($target);
    my $name = basename($target);
    print "test $target\n";
    if (! chdir $dir) {
      print STDERR "cannot enter $dir\n";
      $failed = 1;
      next;
    }
    my $exe = File::Spec->rel2abs($name);
    system { $exe } $exe;
    $failed = 1 if $? != 0;
    chdir $old;
  }
  return !$failed;
}

sub remove_file {
  my ($path) = @_;
  unlink $path if -e $path || -l $path;
}

sub clean_files {
  foreach my $file (@CFILES) {
    (my $obj = $file) =~ s/\.c$/.o/;
    (my $dep = $file) =~ s/\.c$/.d/;
    print "clean $obj\n";
    remove_file($obj);
    print "clean $dep\n";
    remove_file($dep);
  }
  print "clean $LIBSHARED\n";
  remove_file($LIBSHARED);
  print "clean $LIBSTATIC\n";
  remove_file($LIBSTATIC);
  foreach my $file (@TSTFILES) {
    (my $target = $file) =~ s/\.c$/$TSTSUFFIX/;
    print "clean $target\n";
    remove_file($target);
  }
}

my $target = defined $ARGV[0] ? $ARGV[0] : "all";
if ($target eq "all") {
  exit(build_library() ? 0 : 1);
} elsif ($target eq "test") {
  exit 1 unless build_library();
  exit 1 unless build_tests();
  exit 0;
} elsif ($target eq "clean") {
  clean_files();
} elsif ($target eq "distclean") {
  clean_files();
  print "clean $LIB\n";
  eval { remove_tree($LIB) } if -d $LIB;
} elsif ($target eq "help" || $target eq "--help" || $target eq "-h") {
  print "$0 <target>\n";
  print "<target>: \n";
  print "                    compile cgraph\n";
  print "          all       compile cgraph\n";
  print "          test      test cgraph\n";
  print "          clean     clean all the generated files\n";
  print "          distclean clean all the generated files and directories\n";
  print "          help      commands to this program\n";
} else {
  print "$target is an unsupported command\n";
  print "use \"$0 help\" to know all supported commands\n";
  exit 1;
}
