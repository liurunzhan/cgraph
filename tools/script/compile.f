! Date : 2022-07-01
! A script to compile Library cgraph in Unix-like Platforms
! gets source files iteratively from Directory src
! File deletion uses native Fortran I/O; directory listing/creation and
! process launch use the host shell because standard Fortran lacks those APIs.
      program compile_cgraph
      use iso_c_binding, only: c_int
      implicit none
      interface
        subroutine c_exit(status) bind(C, name="exit")
          import c_int
          integer(c_int), value :: status
        end subroutine c_exit
      end interface
      integer, parameter :: MAXF = 10000
      character(len=*), parameter :: PRO = 'cgraph'
      character(len=*), parameter :: DIR = '.'
      character(len=*), parameter :: INC = './include'
      character(len=*), parameter :: SRC = './src'
      character(len=*), parameter :: SRC_TYPE = './src/type'
      character(len=*), parameter :: TST = './tests'
      character(len=*), parameter :: LIB = './lib'
      character(len=512) :: LIBSHARED, LIBSTATIC
      character(len=64) :: CC, AR, MODE
      character(len=2048) :: CFLAGS, CSFLAGS, ARFLAGS
      character(len=1024) :: extra
      character(len=512) :: cfiles(MAXF), tstfiles(MAXF)
      character(len=512) :: arg, target, program
      character(len=2048) :: command
      integer :: nargs, nsrc, ntst, ios, stat
      logical :: ok, tests_ok, run_ok
      logical :: built(MAXF)

      LIBSHARED = trim(LIB) // '/lib' // trim(PRO) // '.so'
      LIBSTATIC = trim(LIB) // '/lib' // trim(PRO) // '.a'

      call get_command_argument(0, program)
      nargs = command_argument_count()
      if (nargs >= 1) then
        call get_command_argument(1, arg)
        target = trim(arg)
      else
        target = 'all'
      end if

      call init_config()
      call discover(trim(SRC), cfiles, nsrc)
      call discover(trim(TST), tstfiles, ntst)
      built(1:ntst) = .false.

      if (trim(target) == 'all') then
        call build_library(ok)
        if (.not. ok) call quit(1)
      else if (trim(target) == 'test') then
        call build_library(ok)
        if (.not. ok) call quit(1)
        call build_tests(tests_ok)
        call run_tests(run_ok)
        if (.not. (tests_ok .and. run_ok)) call quit(1)
      else if (trim(target) == 'clean') then
        call clean_files()
      else if (trim(target) == 'distclean') then
        call clean_files()
        write(*,'(a)') 'clean ' // trim(LIB)
        command = 'rm -rf "' // trim(LIB) // '"'
        call run_shell(command, stat)
      else if (trim(target) == 'help' .or. trim(target) == '--help'
     &.or. trim(target) == '-h') then
        call print_help()
      else
        write(*,'(a)') trim(target) // ' is an unsupported command'
        write(*,'(a)') 'use "' // trim(program) //
     &' help" to know all supported commands'
        call quit(1)
      end if

      contains

      subroutine quit(code)
        integer, intent(in) :: code
        call c_exit(int(code, c_int))
      end subroutine quit

      subroutine run_shell(cmd, code)
        character(len=*), intent(in) :: cmd
        integer, intent(out) :: code
        integer :: istat, cstat
        code = 1
        call execute_command_line(trim(cmd), exitstat=istat,
     &cmdstat=cstat)
        if (cstat == 0) code = istat
      end subroutine run_shell

      subroutine remove_file(path)
        character(len=*), intent(in) :: path
        integer :: u, ios
        open(newunit=u, file=trim(path), status='old', action='read',
     &iostat=ios)
        if (ios == 0) then
          close(u, status='delete', iostat=ios)
        end if
      end subroutine remove_file

      subroutine init_config()
        character(len=1024) :: value
        integer :: st
        value = ''
        CC = 'cc'
        call get_environment_variable('CC', value, status=st)
        if (st == 0 .and. len_trim(value) > 0) CC = trim(value)
        value = ''
        AR = 'ar'
        call get_environment_variable('AR', value, status=st)
        if (st == 0 .and. len_trim(value) > 0) AR = trim(value)
        value = ''
        MODE = 'debug'
        call get_environment_variable('MODE', value, status=st)
        if (st == 0 .and. len_trim(value) > 0) MODE = trim(value)
        value = ''
        call get_environment_variable('CSFLAGS', value, status=st)
        if (st == 0 .and. len_trim(value) > 0) then
          CSFLAGS = trim(value)
        else
          CSFLAGS = '-shared'
        end if
        value = ''
        call get_environment_variable('ARFLAGS', value, status=st)
        if (st == 0 .and. len_trim(value) > 0) then
          ARFLAGS = trim(value)
        else
          ARFLAGS = '-rcs'
        end if
        value = ''
        call get_environment_variable('CFLAGS', value, status=st)
        extra = ''
        if (st == 0) extra = trim(value)
        CFLAGS = '-std=c99 -Wall -pedantic -fPIC -fgnu89-inline'
        if (len_trim(extra) > 0) CFLAGS = trim(CFLAGS) // ' ' //
     &trim(extra)
        if (index(trim(CC), 'tcc') == 0) CFLAGS = trim(CFLAGS) //
     &' -pedantic-errors'
        if (trim(MODE) == 'debug') then
          CFLAGS = trim(CFLAGS) // ' -g -DDEBUG -O0'
        else if (trim(MODE) == 'release') then
          CFLAGS = trim(CFLAGS) // ' -O2'
        end if
      end subroutine init_config

      subroutine discover(path, files, n)
        character(len=*), intent(in) :: path
        character(len=*), intent(out) :: files(MAXF)
        integer, intent(out) :: n
        character(len=1024) :: line
        character(len=2048) :: cmd
        character(len=64) :: tmp
        integer :: u, ios, istat, cstat
        tmp = '.cgraph_list.tmp'
        cmd = 'find ' // trim(path) //
     &' -type f -name ''*.c'' -not -name ''.*'' | sort > ' // trim(tmp)
        call execute_command_line(trim(cmd), exitstat=istat,
     &cmdstat=cstat)
        n = 0
        if (istat == 0 .and. cstat == 0) then
          open(newunit=u, file=trim(tmp), status='old', action='read',
     &iostat=ios)
          if (ios == 0) then
            do
              read(u, '(a)', iostat=ios) line
              if (ios /= 0) exit
              if (len_trim(line) > 0) then
                if (n < MAXF) then
                  n = n + 1
                  files(n) = trim(line)
                end if
              end if
            end do
            close(u)
          end if
        end if
        call remove_file(trim(tmp))
      end subroutine discover

      subroutine build_library(ok)
        logical, intent(out) :: ok
        character(len=512) :: file, obj, dep
        character(len=65536) :: objs
        character(len=65536) :: cmd
        integer :: i, stat
        ok = .true.
        call run_shell('mkdir -p ' // trim(LIB), stat)
        if (stat /= 0) then
          ok = .false.
          return
        end if
        objs = ''
        do i = 1, nsrc
          file = trim(cfiles(i))
          obj = file(1:len_trim(file)-2) // '.o'
          dep = file(1:len_trim(file)-2) // '.d'
          write(*,'(a)') 'compile ' // trim(file) // ' to ' // trim(obj)
          cmd = trim(CC) // ' ' // trim(CFLAGS) // ' -I' // trim(INC)
     &// ' -I' // trim(SRC_TYPE) // ' -c "' // trim(file) // '" -o "'
     &// trim(obj) // '" -MD -MF "' // trim(dep) // '"'
          call run_shell(cmd, stat)
          if (stat /= 0) then
            ok = .false.
            return
          end if
          objs = trim(objs) // ' "' // trim(obj) // '"'
        end do
        write(*,'(a)') 'compile ' // trim(LIBSHARED)
        cmd = trim(CC) // ' ' // trim(CSFLAGS) // ' -o "' //
     &trim(LIBSHARED) // '"' // trim(objs) // ' -lm'
        call run_shell(cmd, stat)
        if (stat /= 0) then
          ok = .false.
          return
        end if
        write(*,'(a)') 'compile ' // trim(LIBSTATIC)
        call remove_file(trim(LIBSTATIC))
        cmd = trim(AR) // ' ' // trim(ARFLAGS) // ' "' //
     &trim(LIBSTATIC) // '"' // trim(objs)
        call run_shell(cmd, stat)
        if (stat /= 0) ok = .false.
      end subroutine build_library

      subroutine build_tests(ok)
        logical, intent(out) :: ok
        character(len=512) :: file, target
        character(len=65536) :: cmd
        integer :: i, stat
        logical :: tcc
        ok = .true.
        tcc = index(trim(CC), 'tcc') > 0
        do i = 1, ntst
          file = trim(tstfiles(i))
          target = file(1:len_trim(file)-2)
          write(*,'(a)') 'compile ' // trim(file) // ' to ' //
     &trim(target)
          cmd = trim(CC) // ' ' // trim(CFLAGS) // ' -I' // trim(INC)
     &// ' -I' // trim(SRC_TYPE) // ' -o "' // trim(target) // '" "' //
     &trim(file) // '"'
          if (tcc) then
            cmd = trim(cmd) // ' "' // trim(LIBSTATIC) // '" -lm'
          else
            cmd = trim(cmd) // ' -L' // trim(LIB) // ' -static -l' //
     &trim(PRO) // ' -lm'
          end if
          call run_shell(cmd, stat)
          if (stat == 0) then
            built(i) = .true.
          else
            ok = .false.
          end if
        end do
      end subroutine build_tests

      subroutine run_tests(ok)
        logical, intent(out) :: ok
        character(len=512) :: file, target, name
        character(len=2048) :: cmd
        integer :: i, stat, pos
        ok = .true.
        do i = 1, ntst
          if (built(i)) then
            file = trim(tstfiles(i))
            target = file(1:len_trim(file)-2)
            name = trim(target)
            pos = index(name, '/', back=.true.)
            if (pos > 0) name = name(pos+1:)
            write(*,'(a)') 'test ' // trim(target)
            cmd = 'cd "' // trim(TST) // '" && "./' // trim(name) // '"'
            call run_shell(cmd, stat)
            if (stat /= 0) ok = .false.
          end if
        end do
      end subroutine run_tests

      subroutine clean_files()
        character(len=512) :: file, obj, dep, target
        integer :: i, stat
        do i = 1, nsrc
          file = trim(cfiles(i))
          obj = file(1:len_trim(file)-2) // '.o'
          dep = file(1:len_trim(file)-2) // '.d'
          write(*,'(a)') 'clean ' // trim(obj)
          call remove_file(trim(obj))
          write(*,'(a)') 'clean ' // trim(dep)
          call remove_file(trim(dep))
        end do
        write(*,'(a)') 'clean ' // trim(LIBSHARED)
        call remove_file(trim(LIBSHARED))
        write(*,'(a)') 'clean ' // trim(LIBSTATIC)
        call remove_file(trim(LIBSTATIC))
        do i = 1, ntst
          file = trim(tstfiles(i))
          target = file(1:len_trim(file)-2)
          write(*,'(a)') 'clean ' // trim(target)
          call remove_file(trim(target))
        end do
      end subroutine clean_files

      subroutine print_help()
        write(*,'(a)') trim(program) // ' <target>'
        write(*,'(a)') '<target>: '
        write(*,'(a)') '                    compile cgraph'
        write(*,'(a)') '          all       compile cgraph'
        write(*,'(a)') '          test      test cgraph'
        write(*,'(a)') '          clean     clean all the ' //
     &'generated files'
        write(*,'(a)') '          distclean clean all the ' //
     &'generated files and directories'
        write(*,'(a)') '          help      commands to this program'
      end subroutine print_help

      end program compile_cgraph
