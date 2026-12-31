#!/bin/powershell

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

# project
$PRO = "cgraph"

# directory tree
$INC = "include"
$SRC = "src"
$SRC_TYPE = Join-Path $SRC "type"
$TST = "tests"
$LIB = "lib"

$PROG = if ($PSCommandPath) { $PSCommandPath } else { $MyInvocation.MyCommand.Name }

# compiler configuration
$CC = if ($env:CC) { $env:CC } else { "cc" }
$AR = if ($env:AR) { $env:AR } else { "ar" }
$MODE = if ($env:MODE) { $env:MODE } else { "debug" }
$CSFLAGS = if ($env:CSFLAGS) { $env:CSFLAGS } else { "-shared" }
$ARFLAGS = if ($env:ARFLAGS) { $env:ARFLAGS } else { "-rcs" }

function Split-Flags {
  param([string]$Value)
  if ([string]::IsNullOrWhiteSpace($Value)) {
    return @()
  }
  return @($Value -split '\s+' | Where-Object { $_ -ne "" })
}

$IS_TCC = $CC -match 'tcc'
$CFLAGS = @("-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline")
if ($env:CFLAGS) {
  $CFLAGS += @(Split-Flags $env:CFLAGS)
}
if (-not $IS_TCC) {
  $CFLAGS += "-pedantic-errors"
}
if ($MODE -eq "debug") {
  $CFLAGS += @("-g", "-DDEBUG", "-O0")
} elseif ($MODE -eq "release") {
  $CFLAGS += "-O2"
}
$CSFLAGS = @(Split-Flags $CSFLAGS)
$ARFLAGS = @(Split-Flags $ARFLAGS)

$IS_WINDOWS = ($IsWindows -eq $true) -or ($env:OS -eq "Windows_NT")
if ($IS_WINDOWS) {
  $LIBSHARED = Join-Path $LIB "lib$PRO.dll"
  $LIBSTATIC = Join-Path $LIB "lib$PRO.lib"
  $TSTEXT = ".exe"
} else {
  $LIBSHARED = Join-Path $LIB "lib$PRO.so"
  $LIBSTATIC = Join-Path $LIB "lib$PRO.a"
  $TSTEXT = ""
}

function Get-RelativePath {
  param([string]$Path)
  $base = (Get-Location).Path
  $full = [System.IO.Path]::GetFullPath($Path)
  if ($full.StartsWith($base, [System.StringComparison]::OrdinalIgnoreCase)) {
    $rel = $full.Substring($base.Length)
    if ($rel.StartsWith("\") -or $rel.StartsWith("/")) {
      $rel = $rel.Substring(1)
    }
    return $rel
  }
  return $full
}

$CFILES = @(Get-ChildItem -Path $SRC -Recurse -File -Filter *.c |
  Where-Object { $_.Name -notlike ".*" } | Sort-Object FullName)
$TSTFILES = @(Get-ChildItem -Path $TST -Recurse -File -Filter *.c |
  Where-Object { $_.Name -notlike ".*" } | Sort-Object FullName)

$script:TEST_TARGETS = @()
$script:TEST_BUILD_FAILED = $false
$script:TEST_RUN_FAILED = $false

function Build-Library {
  if (-not (Test-Path $LIB)) {
    New-Item -ItemType Directory -Path $LIB -Force | Out-Null
  }
  $ofiles = @()
  foreach ($item in $CFILES) {
    $file = Get-RelativePath $item.FullName
    $obj = [System.IO.Path]::ChangeExtension($file, ".o")
    $dep = [System.IO.Path]::ChangeExtension($file, ".d")
    $ofiles += $obj
    Write-Output "compile $file to $obj"
    & $CC @CFLAGS "-I$INC" "-I$SRC_TYPE" -c $file -o $obj -MD -MF $dep
    if ($LASTEXITCODE -ne 0) {
      exit 1
    }
  }
  Write-Output "compile $LIBSHARED"
  & $CC @CSFLAGS -o $LIBSHARED @ofiles -lm
  if ($LASTEXITCODE -ne 0) {
    exit 1
  }
  Write-Output "compile $LIBSTATIC"
  if (Test-Path $LIBSTATIC) {
    Remove-Item -Force $LIBSTATIC
  }
  & $AR @ARFLAGS $LIBSTATIC @ofiles
  if ($LASTEXITCODE -ne 0) {
    exit 1
  }
}

function Build-Tests {
  $script:TEST_TARGETS = @()
  $script:TEST_BUILD_FAILED = $false
  foreach ($item in $TSTFILES) {
    $file = Get-RelativePath $item.FullName
    $base = [System.IO.Path]::GetFileNameWithoutExtension($item.Name)
    $target = Join-Path $TST ($base + $TSTEXT)
    Write-Output "compile $file to $target"
    if ($IS_TCC) {
      & $CC @CFLAGS "-I$INC" "-I$SRC_TYPE" -o $target $file $LIBSTATIC -lm
    } else {
      & $CC @CFLAGS "-I$INC" "-I$SRC_TYPE" -o $target $file "-L$LIB" -static "-l$PRO" -lm
    }
    if ($LASTEXITCODE -ne 0) {
      $script:TEST_BUILD_FAILED = $true
    } else {
      $script:TEST_TARGETS += $target
    }
  }
}

function Run-Tests {
  $script:TEST_RUN_FAILED = $false
  if ($script:TEST_TARGETS.Count -eq 0) {
    return
  }
  Push-Location $TST
  try {
    foreach ($target in $script:TEST_TARGETS) {
      $name = Split-Path -Leaf $target
      $display = Join-Path $TST $name
      Write-Output "test $display"
      & (Join-Path "." $name)
      if ($LASTEXITCODE -ne 0) {
        $script:TEST_RUN_FAILED = $true
      }
    }
  } finally {
    Pop-Location
  }
}

function Clean-Files {
  foreach ($item in $CFILES) {
    $file = Get-RelativePath $item.FullName
    $obj = [System.IO.Path]::ChangeExtension($file, ".o")
    $dep = [System.IO.Path]::ChangeExtension($file, ".d")
    Write-Output "clean $obj"
    if (Test-Path $obj) {
      Remove-Item -Force $obj
    }
    Write-Output "clean $dep"
    if (Test-Path $dep) {
      Remove-Item -Force $dep
    }
  }
  Write-Output "clean $LIBSHARED"
  if (Test-Path $LIBSHARED) {
    Remove-Item -Force $LIBSHARED
  }
  Write-Output "clean $LIBSTATIC"
  if (Test-Path $LIBSTATIC) {
    Remove-Item -Force $LIBSTATIC
  }
  foreach ($item in $TSTFILES) {
    $base = [System.IO.Path]::GetFileNameWithoutExtension($item.Name)
    $target = Join-Path $TST ($base + $TSTEXT)
    Write-Output "clean $target"
    if (Test-Path $target) {
      Remove-Item -Force $target
    }
  }
}

function Show-Help {
  Write-Output "$PROG <target>"
  Write-Output "<target>: "
  Write-Output "                    compile cgraph"
  Write-Output "          all       compile cgraph"
  Write-Output "          test      test cgraph"
  Write-Output "          clean     clean all the generated files"
  Write-Output "          distclean clean all the generated files and directories"
  Write-Output "          help      commands to this program"
}

$target = if ($args.Count -gt 0) { $args[0] } else { "all" }

if ($target -eq "all") {
  Build-Library
  exit 0
} elseif ($target -eq "test") {
  Build-Library
  Build-Tests
  Run-Tests
  if ($script:TEST_BUILD_FAILED -or $script:TEST_RUN_FAILED) {
    exit 1
  }
  exit 0
} elseif ($target -eq "clean") {
  Clean-Files
  exit 0
} elseif ($target -eq "distclean") {
  Clean-Files
  Write-Output "clean $LIB"
  if (Test-Path $LIB) {
    Remove-Item -Recurse -Force $LIB
  }
  exit 0
} elseif ($target -eq "help" -or $target -eq "--help" -or $target -eq "-h") {
  Show-Help
  exit 0
} else {
  Write-Output "$target is an unsupported command"
  Write-Output ('use "' + $PROG + ' help" to know all supported commands')
  exit 1
}
