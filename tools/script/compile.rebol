#!/usr/bin/rebol

REBOL [
	Title: "compile.rebol"
	Version: "1.0"
	Author: "Runzhan, Liu"
	Purpose: {A script to compile and test LIBRARY cgraph}
]

program: any [system/script/title "compile.rebol"]

PRO: "cgraph"
INC: %./include/
SRC: %./src/
SRC_TYPE: %./src/type/
TST: %./tests/
LIB: %./lib
LIBDIR: %./lib/
LIBSHARED: %./lib/libcgraph.so
LIBSTATIC: %./lib/libcgraph.a

env-or: func [name [string!] def [string!] /local v] [
	v: get-env name
	either all [v not empty? v] [v] [def]
]

split-flags: func [s [string!] /local words result w] [
	words: parse/all trim s " "
	result: copy []
	foreach w words [
		if not empty? w [append result w]
	]
	result
]

path-join: func [dir [file!] name [string!] /local d] [
	d: to-string dir
	if #"/" <> last d [append d "/"]
	to-file rejoin [d name]
]

dir-file: func [path [file!] /local s] [
	s: copy to-string path
	if #"/" <> last s [append s "/"]
	to-file s
]

discover: func [dir [file!] /local result item name path strings s] [
	result: copy []
	if not exists? dir [return result]
	foreach item read dir [
		name: to-string item
		if #"." <> first name [
			path: path-join dir name
			either dir? path [
				append result discover path
			][
				if all [
					2 <= length? name
					#"c" = last name
					#"." = pick name ((length? name) - 1)
				] [
					append result path
				]
			]
		]
	]
	strings: copy []
	foreach item result [append strings to-string item]
	sort strings
	result: copy []
	foreach s strings [append result to-file s]
	result
]

run-command: func [cmd [string!] /local out err code] [
	out: copy ""
	err: copy ""
	code: call/wait/output/error cmd out err
	if not empty? out [prin out]
	if not empty? err [prin err]
	code
]

build-library: func [/local ok file base obj dep args objs w] [
	if not exists? LIBDIR [make-dir LIBDIR]
	ok: true
	objs: copy []
	foreach file cfiles [
		base: copy/part to-string file ((length? to-string file) - 2)
		obj: to-file rejoin [base ".o"]
		dep: to-file rejoin [base ".d"]
		print rejoin ["compile " to-string file " to " to-string obj]
		args: copy ""
		foreach w split-flags cflags [append args rejoin [w " "]]
		append args rejoin [
			"-I" to-string INC " -I" to-string SRC_TYPE
			" -c " to-string file " -o " to-string obj
			" -MD -MF " to-string dep
		]
		if 0 <> (run-command args) [ok: false break]
		append objs obj
	]
	if ok [
		print rejoin ["compile " to-string LIBSHARED]
		args: copy ""
		foreach w split-flags csflags [append args rejoin [w " "]]
		append args rejoin ["-o " to-string LIBSHARED]
		foreach obj objs [append args rejoin [" " to-string obj]]
		append args " -lm"
		if 0 <> (run-command args) [ok: false]
	]
	if ok [
		print rejoin ["compile " to-string LIBSTATIC]
		if exists? LIBSTATIC [delete LIBSTATIC]
		args: copy ""
		foreach w split-flags arflags [append args rejoin [w " "]]
		append args to-string LIBSTATIC
		foreach obj objs [append args rejoin [" " to-string obj]]
		if 0 <> (run-command args) [ok: false]
	]
	ok
]

build-tests: func [/local ok file base args w tcc] [
	ok: true
	built: copy []
	tcc: not none? find to-string cc "tcc"
	foreach file tstfiles [
		base: copy/part to-string file ((length? to-string file) - 2)
		print rejoin ["compile " to-string file " to " base]
		args: copy ""
		foreach w split-flags cflags [append args rejoin [w " "]]
		append args rejoin [
			"-I" to-string INC " -I" to-string SRC_TYPE
			" -o " base " " to-string file
		]
		either tcc [
			append args rejoin [" " to-string LIBSTATIC " -lm"]
		][
			append args rejoin [" -L" to-string LIB " -static -l" PRO " -lm"]
		]
		either 0 = (run-command args) [
			append built base
		][
			ok: false
		]
	]
	ok
]

run-tests: func [/local ok file base name old code] [
	ok: true
	old: what-dir
	foreach file tstfiles [
		base: copy/part to-string file ((length? to-string file) - 2)
		if find built base [
			name: last parse/all base "/"
			print rejoin ["test " base]
			change-dir TST
			code: run-command rejoin ["./" name]
			change-dir old
			if 0 <> code [ok: false]
		]
	]
	ok
]

clean-files: func [/local file base obj dep target] [
	foreach file cfiles [
		base: copy/part to-string file ((length? to-string file) - 2)
		obj: to-file rejoin [base ".o"]
		dep: to-file rejoin [base ".d"]
		print rejoin ["clean " to-string obj]
		if exists? obj [delete obj]
		print rejoin ["clean " to-string dep]
		if exists? dep [delete dep]
	]
	print rejoin ["clean " to-string LIBSHARED]
	if exists? LIBSHARED [delete LIBSHARED]
	print rejoin ["clean " to-string LIBSTATIC]
	if exists? LIBSTATIC [delete LIBSTATIC]
	foreach file tstfiles [
		base: copy/part to-string file ((length? to-string file) - 2)
		print rejoin ["clean " base]
		target: to-file base
		if exists? target [delete target]
	]
]

remove-tree: func [path [file!] /local item name child] [
	if not exists? path [exit]
	either dir? path [
		foreach item read path [
			name: to-string item
			if #"." <> first name [
				child: path-join path name
				remove-tree child
			]
		]
		delete dir-file path
	][
		delete path
	]
]

print-help: func [prog [string!]] [
	print rejoin [prog " <target>"]
	print "<target>: "
	print "                    compile cgraph"
	print "          all       compile cgraph"
	print "          test      test cgraph"
	print "          clean     clean all the generated files"
	print "          distclean clean all the generated files and directories"
	print "          help      commands to this program"
]

cc: env-or "CC" "cc"
ar: env-or "AR" "ar"
mode: env-or "MODE" "debug"
csflags: env-or "CSFLAGS" "-shared"
arflags: env-or "ARFLAGS" "-rcs"
cflags: "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
extra: env-or "CFLAGS" ""
if not empty? extra [append cflags rejoin [" " extra]]
if none? find to-string cc "tcc" [append cflags " -pedantic-errors"]
if mode = "debug" [append cflags " -g -DDEBUG -O0"]
if mode = "release" [append cflags " -O2"]
cfiles: discover SRC
tstfiles: discover TST
target: "all"
if all [system/script/args not empty? trim system/script/args] [
	target: first parse/all trim system/script/args " "
]

case [
	target = "all" [
		if not build-library [quit/return 1]
	]
	target = "test" [
		if not build-library [quit/return 1]
		tests-ok: build-tests
		run-ok: run-tests
		if not all [tests-ok run-ok] [quit/return 1]
	]
	target = "clean" [clean-files]
	target = "distclean" [
		clean-files
		print rejoin ["clean " to-string LIB]
		remove-tree LIBDIR
	]
	any [target = "help" target = "--help" target = "-h"] [print-help program]
	true [
		print rejoin [target " is an unsupported command"]
		print rejoin ["use " {"} program { help"} " to know all supported commands"]
		quit/return 1
	]
]
