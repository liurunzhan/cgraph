# using subscript Makefile.sub to choose which self-defined script is used to compile library cgraph
# using make -f Makefile.self ? CMD=? TARGET=?

ROOT = .
export TOOLS = make cmake xmake premake meson ninja \
        sh csh tcsh zsh fish ksh vsh xsh cmd powershell \
        tcc c cpp bkl bsh ceylon clojure crystal d erlang escript elixir \
        fortran f fpc go groovy haxe haskell hx html io java javascript js \
        julia kotlin lisp lua m octave ml ocaml nims odin perl php pike \
        python r raku rebol red racket ruby rust scala scilab swift tcl \
        typescript v wa zig

MAKE ?= make

.PHONY: all test clean distclean help $(TOOLS) gtkdoc doxygen update branch cloc cloc-all format memchk

all: CMD=all

test: CMD=test

clean: CMD=clean

distclean: CMD=distclean

help: CMD=help

gtkdoc: CMD=gtkdoc

doxygen: CMD=doxygen

all test clean distclean help:
	$(MAKE) -f Makefile.sub make TOOL=make CMD=$(CMD)

$(TOOLS):
	$(MAKE) -f Makefile.sub $@ TOOL=$@ CMD=$(CMD)

cloc:
	cloc include src --force-lang=C,ct --force-lang="C/C++ Header",ht --include-ext=c,ct,h,ht

cloc-all:
	cloc include src test tools --force-lang=C,ct --force-lang="C/C++ Header",ht --force-lang=make,mk --exclude-ext=in,md --not-match-f="Makefile$$"

update:
	git clean -xf
	git pull --quiet

upgrade:
	git fetch --all
	git reset --hard origin/master
	git pull

define push-branch
	@echo push branch master to branch $(1)
	git checkout $(1)
	git rebase master
	-git push --force origin $(1)
	git checkout master
endef

branch:
	$(call push-branch,dist)
	$(call push-branch,julia)
	$(call push-branch,perl)
	$(call push-branch,python)
	$(call push-branch,r)
