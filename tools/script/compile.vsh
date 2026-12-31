#!/usr/bin/env -S v run

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src
// Build commands use os.system_args (V 0.5.3+) with argument arrays, so no
// shell parses compiler or test paths.

import os

fn base_name(path string) string {
	parts := path.replace('\\', '/').split('/')
	return parts[parts.len - 1]
}

fn is_hidden(path string) bool {
	name := base_name(path)
	return name.starts_with('.')
}

fn change_ext(path string, ext string) string {
	if path.ends_with('.c') {
		return path[0..path.len - 2] + ext
	}
	return path
}

fn split_args(value string) []string {
	mut result := []string{}
	for part in value.split(' ') {
		if part.len > 0 {
			result << part
		}
	}
	return result
}

fn collect_c_files(root string) []string {
	mut files := []string{}
	for file in os.walk_ext(root, '.c') {
		if !is_hidden(file) {
			files << file
		}
	}
	files.sort()
	return files
}

fn build_library(cc string, ar string, cflags []string, csflags string, arflags string, inc string, src_type string, lib string, libshared string, libstatic string, cfiles []string) bool {
	if !os.is_dir(lib) {
		os.mkdir_all(lib) or { panic(err) }
	}
	mut ofiles := []string{}
	for file in cfiles {
		obj := change_ext(file, '.o')
		dep := change_ext(file, '.d')
		ofiles << obj
		println('compile ${file} to ${obj}')
		mut command := []string{}
		for part in split_args(cc) {
			command << part
		}
		for part in cflags {
			command << part
		}
		command << '-I${inc}'
		command << '-I${src_type}'
		command << '-c'
		command << file
		command << '-o'
		command << obj
		command << '-MD'
		command << '-MF'
		command << dep
		if os.system_args(command) != 0 {
			return false
		}
	}
	println('compile ${libshared}')
	mut shared_command := []string{}
	for part in split_args(cc) {
		shared_command << part
	}
	for part in split_args(csflags) {
		shared_command << part
	}
	shared_command << '-o'
	shared_command << libshared
	for object in ofiles {
		shared_command << object
	}
	shared_command << '-lm'
	if os.system_args(shared_command) != 0 {
		return false
	}
	println('compile ${libstatic}')
	if os.exists(libstatic) {
		os.rm(libstatic) or { }
	}
	mut static_command := []string{}
	for part in split_args(ar) {
		static_command << part
	}
	for part in split_args(arflags) {
		static_command << part
	}
	static_command << libstatic
	for object in ofiles {
		static_command << object
	}
	if os.system_args(static_command) != 0 {
		return false
	}
	return true
}

fn build_tests(cc string, is_tcc bool, pro string, cflags []string, inc string, src_type string, lib string, libstatic string, test_ext string, tstfiles []string) (bool, []string) {
	mut compiled := []string{}
	mut ok := true
	for file in tstfiles {
		target := change_ext(file, test_ext)
		println('compile ${file} to ${target}')
		mut command := []string{}
		for part in split_args(cc) {
			command << part
		}
		for part in cflags {
			command << part
		}
		command << '-I${inc}'
		command << '-I${src_type}'
		command << '-o'
		command << target
		command << file
		if is_tcc {
			command << libstatic
			command << '-lm'
		} else {
			command << '-L${lib}'
			command << '-static'
			command << '-l${pro}'
			command << '-lm'
		}
		if os.system_args(command) != 0 {
			ok = false
		} else {
			compiled << target
		}
	}
	return ok, compiled
}

fn run_tests(tst string, compiled []string) bool {
	if compiled.len == 0 {
		return true
	}
	os.chdir(tst) or { panic(err) }
	mut ok := true
	for target in compiled {
		name := base_name(target)
		println('test ${target}')
		mut exec_path := './${name}'
		$if windows {
			exec_path = name
		}
		if os.system_args([exec_path]) != 0 {
			ok = false
		}
	}
	return ok
}

fn clean_files(cfiles []string, tstfiles []string, libshared string, libstatic string, test_ext string) {
	for file in cfiles {
		obj := change_ext(file, '.o')
		dep := change_ext(file, '.d')
		println('clean ${obj}')
		if os.exists(obj) {
			os.rm(obj) or { }
		}
		println('clean ${dep}')
		if os.exists(dep) {
			os.rm(dep) or { }
		}
	}
	println('clean ${libshared}')
	if os.exists(libshared) {
		os.rm(libshared) or { }
	}
	println('clean ${libstatic}')
	if os.exists(libstatic) {
		os.rm(libstatic) or { }
	}
	for file in tstfiles {
		target := change_ext(file, test_ext)
		println('clean ${target}')
		if os.exists(target) {
			os.rm(target) or { }
		}
	}
}

fn print_help(prog string) {
	println('${prog} <target>')
	println('<target>: ')
	println('                    compile cgraph')
	println('          all       compile cgraph')
	println('          test      test cgraph')
	println('          clean     clean all the generated files')
	println('          distclean clean all the generated files and directories')
	println('          help      commands to this program')
}

fn main() {
	pro := 'cgraph'
	inc := 'include'
	src := 'src'
	src_type := os.join_path(src, 'type')
	tst := 'tests'
	lib := 'lib'

	mut cc := os.getenv('CC')
	if cc == '' {
		cc = 'cc'
	}
	mut ar := os.getenv('AR')
	if ar == '' {
		ar = 'ar'
	}
	mut mode := os.getenv('MODE')
	if mode == '' {
		mode = 'debug'
	}
	mut csflags := os.getenv('CSFLAGS')
	if csflags == '' {
		csflags = '-shared'
	}
	mut arflags := os.getenv('ARFLAGS')
	if arflags == '' {
		arflags = '-rcs'
	}

	mut cflags := ['-std=c99', '-Wall', '-pedantic', '-fPIC', '-fgnu89-inline']
	user_cflags := os.getenv('CFLAGS')
	if user_cflags.len > 0 {
		for flag in user_cflags.split(' ') {
			if flag.len > 0 {
				cflags << flag
			}
		}
	}
	is_tcc := cc.contains('tcc')
	if !is_tcc {
		cflags << '-pedantic-errors'
	}
	if mode == 'debug' {
		cflags << '-g'
		cflags << '-DDEBUG'
		cflags << '-O0'
	} else if mode == 'release' {
		cflags << '-O2'
	}

	mut libshared := ''
	mut libstatic := ''
	mut test_ext := ''
	$if windows {
		libshared = os.join_path(lib, 'lib${pro}.dll')
		libstatic = os.join_path(lib, 'lib${pro}.lib')
		test_ext = '.exe'
	} $else {
		libshared = os.join_path(lib, 'lib${pro}.so')
		libstatic = os.join_path(lib, 'lib${pro}.a')
		test_ext = ''
	}

	cfiles := collect_c_files(src)
	tstfiles := collect_c_files(tst)

	mut target := 'all'
	if os.args.len > 1 {
		target = os.args[1]
	}
	prog := os.args[0]

	if target == 'all' {
		if !build_library(cc, ar, cflags, csflags, arflags, inc, src_type, lib, libshared, libstatic, cfiles) {
			exit(1)
		}
	} else if target == 'test' {
		if !build_library(cc, ar, cflags, csflags, arflags, inc, src_type, lib, libshared, libstatic, cfiles) {
			exit(1)
		}
		build_ok, compiled := build_tests(cc, is_tcc, pro, cflags, inc, src_type, lib, libstatic, test_ext, tstfiles)
		mut passed := build_ok
		if !run_tests(tst, compiled) {
			passed = false
		}
		if !passed {
			exit(1)
		}
	} else if target == 'clean' {
		clean_files(cfiles, tstfiles, libshared, libstatic, test_ext)
	} else if target == 'distclean' {
		clean_files(cfiles, tstfiles, libshared, libstatic, test_ext)
		println('clean ${lib}')
		if os.is_dir(lib) {
			os.rmdir_all(lib) or { }
		}
	} else if target == 'help' || target == '--help' || target == '-h' {
		print_help(prog)
	} else {
		println('${target} is an unsupported command')
		println('use "${prog} help" to know all supported commands')
		exit(1)
	}
}
