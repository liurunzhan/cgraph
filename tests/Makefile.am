
DISTCLEANFILES = Makefile.in Makefile

PROJECT = cgraph

AM_LDFLAGS  = -L$(top_srcdir)/src -l$(PROJECT)
AM_CFLAGS   = -I$(top_srcdir)/include $(COMPILE_FLAGS)

TESTS = bigint bigmat bigmat3d bignum bitset \
        cgraph complex float8 float16 float32 float64 float128 fraction \
				bool logic int8 int16 int32 int64 int128 int long time \
				matrix matrix3d spamat spamat3d string vector \
				verilog version game point2d point3d

noinst_PROGRAMS = $(TESTS)

bigint_SOURCES    = bigint.c
bigmat_SOURCES    = bigmat.c
bigmat3d_SOURCES  = bigmat3d.c
bignum_SOURCES    = bignum.c
bitset_SOURCES    = bitset.c
cgraph_SOURCES    = cgraph.c
float8_SOURCES    = float8.c
float16_SOURCES   = float16.c
float32_SOURCES   = float32.c
float64_SOURCES   = float64.c
float128_SOURCES  = float128.c
fraction_SOURCES  = fraction.c
bool_SOURCES      = bool.c
logic_SOURCES     = logic.c
int8_SOURCES      = int8.c
int16_SOURCES     = int16.c
int32_SOURCES     = int32.c
int64_SOURCES     = int64.c
int128_SOURCES    = int128.c
int_SOURCES       = int.c
long_SOURCES      = long.c
point2d_SOURCES   = point2d.c
point3d_SOURCES   = point3d.c
matrix_SOURCES    = matrix.c
matrix3d_SOURCES  = matrix3d.c
spamat_SOURCES    = spamat.c
spamat3d_SOURCES  = spamat3d.c
string_SOURCES    = string.c
time_SOURCES      = time.c
vector_SOURCES    = vector.c 
verilog_SOURCES   = verilog.c
version_SOURCES   = version.c
game_SOURCES      = game.c

EXTRA_DIST = test_int.ct test_float.ct test_point.ct matrix.ct matrix3d.ct

clean-local:
	-rm -f .deps/*

distclean-local:
	-rm -rf .deps

@VALGRIND_CHECK_RULES@
