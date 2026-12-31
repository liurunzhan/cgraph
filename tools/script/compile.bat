@echo off
setlocal enableextensions enabledelayedexpansion

rem Date : 2022-07-01
rem A script to compile Library cgraph in Unix-like and Windows Platforms
rem gets source files iteratively from Directory src

rem project
set PRO=cgraph

rem directory tree
rem set DIR=%~dp0
set DIR=.
set INC=%DIR%\include
set SRC=%DIR%\src
set SRC_TYPE=%SRC%\type
set TST=%DIR%\tests
set LIB=%DIR%\lib

rem compiler configuration
if not defined CC set "CC=cc"
if not defined AR set "AR=ar"
if not defined MODE set "MODE=debug"
if not defined CSFLAGS set "CSFLAGS=-shared"
if not defined ARFLAGS set "ARFLAGS=-rcs"
if not defined CFLAGS set "CFLAGS="
set "CFLAGS=-std=c99 -Wall -pedantic -fPIC -fgnu89-inline %CFLAGS%"

set "IS_TCC=0"
echo %CC% | findstr /i /c:"tcc" >nul
if not errorlevel 1 set "IS_TCC=1"
if "%IS_TCC%"=="0" set "CFLAGS=%CFLAGS% -pedantic-errors"

rem optional target bitness (preserves platform handling)
if "%TARBITS%"=="32" set "CFLAGS=%CFLAGS% -m32"
if "%TARBITS%"=="64" set "CFLAGS=%CFLAGS% -m64"
if "%TARBITS%"=="32" set "ARFLAGS=%ARFLAGS% -X32"
if "%TARBITS%"=="64" set "ARFLAGS=%ARFLAGS% -X64"
if "%TARBITS%"=="32_64" set "ARFLAGS=%ARFLAGS% -X32_64"

rem debug or release mode
if /I "%MODE%"=="debug" set "CFLAGS=%CFLAGS% -g -DDEBUG -O0"
if /I "%MODE%"=="release" set "CFLAGS=%CFLAGS% -O2"

rem build and clean commands
set "MKDIR=mkdir"
set "RM=del"
set "RMFLAGS=/Q /F"
set "RMDIR=rd"
set "RMDIRFLAGS=/S /Q"

rem target files
set "LIBSHARED=%LIB%\lib%PRO%.dll"
set "LIBSTATIC=%LIB%\lib%PRO%.lib"

set "TARGET=%~1"
if "%TARGET%"=="" set "TARGET=all"

if /I "%TARGET%"=="all" goto do_build
if /I "%TARGET%"=="test" goto do_test
if /I "%TARGET%"=="clean" goto do_clean
if /I "%TARGET%"=="distclean" goto do_distclean
if /I "%TARGET%"=="help" goto do_help
if /I "%TARGET%"=="--help" goto do_help
if /I "%TARGET%"=="-h" goto do_help
echo %TARGET% is an unsupported command
echo use "%0 help" to know all supported commands
exit /b 1

:do_build
call :build_library
exit /b %errorlevel%

:do_test
call :build_library
if errorlevel 1 exit /b 1
call :build_tests
set "TEST_BUILD_RC=%errorlevel%"
call :run_tests
set "TEST_RUN_RC=%errorlevel%"
if not "%TEST_BUILD_RC%"=="0" exit /b 1
if not "%TEST_RUN_RC%"=="0" exit /b 1
exit /b 0

:do_clean
call :clean_files
exit /b 0

:do_distclean
call :clean_files
echo clean %LIB%
if exist "%LIB%" rd /S /Q "%LIB%"
exit /b 0

:do_help
echo %0 ^<target^>
echo ^<target^>:
echo                     compile cgraph
echo           all       compile cgraph
echo           test      test cgraph
echo           clean     clean all the generated files
echo           distclean clean all the generated files and directories
echo           help      commands to this program
exit /b 0

:build_library
if not exist "%LIB%" mkdir "%LIB%"
if not exist "%LIB%" (
  echo failed to create %LIB%
  exit /b 1
)
set "OFILES="
for /F "delims=" %%F in ('dir /B /S /O:N /A:-D "%SRC%\*.c" 2^>nul ^| sort') do (
  set "file=%%F"
  set "base=%%~nxF"
  if not "!base:~0,1!"=="." (
    set "obj=!file:.c=.o!"
    set "dep=!file:.c=.d!"
    echo compile !file! to !obj!
    %CC% %CFLAGS% -I"%INC%" -I"%SRC_TYPE%" -c "!file!" -o "!obj!" -MD -MF "!dep!"
    if errorlevel 1 exit /b 1
    set OFILES=!OFILES! "!obj!"
  )
)
echo compile %LIBSHARED%
%CC% %CSFLAGS% -o "%LIBSHARED%" !OFILES! -lm
if errorlevel 1 exit /b 1
echo compile %LIBSTATIC%
if exist "%LIBSTATIC%" del /Q /F "%LIBSTATIC%"
%AR% %ARFLAGS% "%LIBSTATIC%" !OFILES!
if errorlevel 1 exit /b 1
exit /b 0

:build_tests
set "TEST_FAILED=0"
set "TEST_TARGETS="
for /F "delims=" %%F in ('dir /B /S /O:N /A:-D "%TST%\*.c" 2^>nul ^| sort') do (
  set "file=%%F"
  set "base=%%~nxF"
  if not "!base:~0,1!"=="." (
    set "name=%%~nF"
    set "target=%TST%\!name!.exe"
    echo compile !file! to !target!
    if "!IS_TCC!"=="1" (
      %CC% %CFLAGS% -I"%INC%" -I"%SRC_TYPE%" -o "!target!" "!file!" "%LIBSTATIC%" -lm
    ) else (
      %CC% %CFLAGS% -I"%INC%" -I"%SRC_TYPE%" -o "!target!" "!file!" -L"%LIB%" -static -l%PRO% -lm
    )
    if errorlevel 1 (
      set "TEST_FAILED=1"
    ) else (
      set "TEST_TARGETS=!TEST_TARGETS! !name!"
    )
  )
)
if "!TEST_FAILED!"=="1" exit /b 1
exit /b 0

:run_tests
set "RUN_FAILED=0"
if not defined TEST_TARGETS exit /b 0
for %%N in (%TEST_TARGETS%) do (
  echo test %TST%\%%N
  pushd "%TST%"
  ".\%%N.exe"
  set "RUN_RC=!errorlevel!"
  popd
  if not "!RUN_RC!"=="0" set "RUN_FAILED=1"
)
if "!RUN_FAILED!"=="1" exit /b 1
exit /b 0

:clean_files
for /F "delims=" %%F in ('dir /B /S /O:N /A:-D "%SRC%\*.c" 2^>nul ^| sort') do (
  set "file=%%F"
  set "base=%%~nxF"
  if not "!base:~0,1!"=="." (
    set "obj=!file:.c=.o!"
    set "dep=!file:.c=.d!"
    echo clean !obj!
    if exist "!obj!" del /Q /F "!obj!"
    echo clean !dep!
    if exist "!dep!" del /Q /F "!dep!"
  )
)
echo clean %LIBSHARED%
if exist "%LIBSHARED%" del /Q /F "%LIBSHARED%"
echo clean %LIBSTATIC%
if exist "%LIBSTATIC%" del /Q /F "%LIBSTATIC%"
for /F "delims=" %%F in ('dir /B /S /O:N /A:-D "%TST%\*.c" 2^>nul ^| sort') do (
  set "base=%%~nxF"
  if not "!base:~0,1!"=="." (
    set "name=%%~nF"
    set "target=%TST%\!name!.exe"
    echo clean !target!
    if exist "!target!" del /Q /F "!target!"
  )
)
exit /b 0
