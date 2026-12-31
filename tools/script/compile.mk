# Date : 2022-07-01
# A cross-platform GNU make build for Library cgraph.
# Sources and tests are discovered with GNU make wildcards instead of POSIX
# find/rm/for commands, so the same file works with Unix make and Windows
# mingw32-make (cmd or sh).
# targets: all, test, clean, distclean, help

PRO = cgraph

# compiler configuration
CC ?= cc
AR ?= ar
MODE ?= debug
ifeq ($(origin CSFLAGS),default)
CSFLAGS := -shared
endif
ifeq ($(origin CSFLAGS),undefined)
CSFLAGS := -shared
endif
ifeq ($(origin ARFLAGS),default)
ARFLAGS := -rcs
endif
ifeq ($(origin ARFLAGS),undefined)
ARFLAGS := -rcs
endif

# Cross-platform detection without running shell tools. Native Windows cmd
# PATH entries are separated by ';', Unix-like systems (including MSYS and
# Cygwin) by ':'.
ifneq (,$(findstring ;,$(PATH)))
OS := Windows
else ifneq (,$(findstring :,$(PATH)))
OS := Unix
else
OS := Unknown
endif
export MY_OS = $(OS)

ifeq ($(OS),Windows)
PSEP = /
EXEEXT = .exe
LIBSHARED_SUFFIX = .dll
LIBSTATIC_SUFFIX = .lib
RM = del
RMFLAGS = /Q /F
MKDIR = mkdir
MKDIRFLAGS =
RMDIR = rd
RMDIRFLAGS = /Q /S
EXEPREFIX =
NULLDEV = nul
else
PSEP = /
EXEEXT =
LIBSHARED_SUFFIX = .so
LIBSTATIC_SUFFIX = .a
RM = rm
RMFLAGS = -f
MKDIR = mkdir
MKDIRFLAGS = -p
RMDIR = rm
RMDIRFLAGS = -rf
EXEPREFIX = ./
NULLDEV = /dev/null
endif

# Convert make paths to native paths for commands that need them.
native_path = $(if $(filter Windows,$(OS)),$(subst /,\,$(1)),$(1))
quote_list = $(foreach f,$(1),"$(f)")

# directory tree
DIR = .
INC = $(DIR)$(PSEP)include
SRC = $(DIR)$(PSEP)src
SRC_TYPE = $(SRC)$(PSEP)type
TST = $(DIR)$(PSEP)tests
LIB = $(DIR)$(PSEP)lib
DOC = $(DIR)$(PSEP)doc

# target files
LIBSHARED = $(LIB)$(PSEP)lib$(PRO)$(LIBSHARED_SUFFIX)
LIBSTATIC = $(LIB)$(PSEP)lib$(PRO)$(LIBSTATIC_SUFFIX)

# Recursive wildcard implemented with GNU make functions (no shell find).
# GNU make's own wildcard ignores hidden files and directories.
rwildcard = $(wildcard $(1)/*$(2)) $(foreach d,$(wildcard $(1)/*),$(call rwildcard,$(d),$(2)))
CFILES := $(sort $(call rwildcard,$(SRC),.c))
TSTFILES := $(sort $(call rwildcard,$(TST),.c))
OFILES := $(patsubst %.c,%.o,$(CFILES))
DFILES := $(patsubst %.c,%.d,$(CFILES))
TSTTARGETS := $(patsubst %.c,%$(EXEEXT),$(TSTFILES))
TESTNAMES := $(patsubst $(TST)/%.c,%,$(TSTFILES))
TESTRUNS := $(addprefix run-test-,$(subst /,-,$(TESTNAMES)))

# compiler flags
ifneq ($(findstring tcc,$(CC)),)
TCC = 1
else
TCC = 0
endif

CGRAPH_CFLAGS := -std=c99 -Wall -pedantic -fPIC -fgnu89-inline $(CFLAGS)
ifeq ($(TCC),0)
CGRAPH_CFLAGS += -pedantic-errors
endif
ifeq ($(MODE),debug)
CGRAPH_CFLAGS += -g -DDEBUG -O0
else ifeq ($(MODE),release)
CGRAPH_CFLAGS += -O2
endif

ifeq ($(TCC),1)
TEST_LIBS = "$(LIBSTATIC)" -lm
else
TEST_LIBS = -L$(LIB) -static -l$(PRO) -lm
endif

PROG := $(lastword $(MAKEFILE_LIST))
.DEFAULT_GOAL := all
.PHONY: all test clean distclean help $(TESTRUNS)

all: $(LIBSHARED) $(LIBSTATIC)

$(LIB):
	@$(MKDIR) $(MKDIRFLAGS) "$(call native_path,$(LIB))"

$(SRC)/%.o: $(SRC)/%.c
	@echo compile $< to $@
	@$(CC) $(CGRAPH_CFLAGS) -I$(INC) -I$(SRC_TYPE) -c "$<" -o "$@" -MD -MF "$(patsubst %.o,%.d,$@)"

$(LIBSHARED): $(OFILES) | $(LIB)
	@echo compile $@
	@$(CC) $(CSFLAGS) -o "$@" $(OFILES) -lm

$(LIBSTATIC): $(OFILES) | $(LIB)
	@echo compile $@
	@-$(RM) $(RMFLAGS) "$(call native_path,$@)" >$(NULLDEV) 2>&1
	@$(AR) $(ARFLAGS) "$@" $(OFILES)

# One explicit rule per discovered test source; no shell loop is needed.
define TEST_BUILD_RULE
$(TST)/$(1)$(EXEEXT): $(TST)/$(1).c $(LIBSTATIC)
	@echo compile $$< to $$@
	@$(CC) $(CGRAPH_CFLAGS) -I$(INC) -I$(SRC_TYPE) -o "$$@" "$$<" $(TEST_LIBS)
endef
$(foreach t,$(TESTNAMES),$(eval $(call TEST_BUILD_RULE,$(t))))

# Run every test from its own directory.  The recursive make with -k keeps
# running after a failure while still returning a non-zero status.
define TEST_RUN_RULE
run-test-$(subst /,-,$(1)): $(TST)/$(1)$(EXEEXT)
	@echo test $(TST)/$(1)$(EXEEXT)
	@cd "$(call native_path,$(patsubst %/,%,$(dir $(TST)/$(1)$(EXEEXT))))" && $(EXEPREFIX)$(notdir $(1)$(EXEEXT))
endef
$(foreach t,$(TESTNAMES),$(eval $(call TEST_RUN_RULE,$(t))))

test: all
	@$(MAKE) --no-print-directory -f $(PROG) -k -j1 $(TESTRUNS)

clean:
	@-$(RM) $(RMFLAGS) $(call quote_list,$(call native_path,$(OFILES) $(DFILES) $(TSTTARGETS) $(LIBSHARED) $(LIBSTATIC))) >$(NULLDEV) 2>&1

distclean: clean
	@echo clean $(LIB)
	@-$(RMDIR) $(RMDIRFLAGS) "$(call native_path,$(LIB))" >$(NULLDEV) 2>&1

help:
	@echo "$(PROG) <target>"
	@echo "<target>: "
	@echo "                    compile cgraph"
	@echo "          all       compile cgraph"
	@echo "          test      test cgraph"
	@echo "          clean     clean all the generated files"
	@echo "          distclean clean all the generated files and directories"
	@echo "          help      commands to this program"

.DEFAULT:
	@echo "$@ is an unsupported command"
	@echo "use \"$(PROG) help\" to know all supported commands"
	@exit 1
