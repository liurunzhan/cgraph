project('cgraph', 'c',
  version: '0.0.0',
  license: 'GPL-3.0',
  default_options: [
    'buildtype=debug',
    'c_std=c99',
  ])

cc = meson.get_compiler('c')
fs = import('fs')
python = import('python').find_installation('python3')

if fs.exists('src/version.c')
  repo_prefix = ''
else
  repo_prefix = '../../'
endif

inc = include_directories(repo_prefix + 'include', repo_prefix + 'src/type')
tst = meson.current_source_dir() / (repo_prefix + 'tests')

cflags = [
  '-std=c99',
  '-Wall',
  '-pedantic',
  '-fPIC',
  '-fgnu89-inline',
]
if cc.get_id() != 'tcc'
  cflags += ['-pedantic-errors']
endif
if get_option('buildtype') == 'debug'
  cflags += ['-g', '-DDEBUG', '-O0']
elif get_option('buildtype') == 'release'
  cflags += ['-O2']
endif
add_project_arguments(cflags, language: 'c')

test_link_args = []
if host_machine.system() != 'windows' and cc.get_id() != 'tcc'
  test_link_args += ['-static']
endif

m_dep = cc.find_library('m', required: false)

# Dynamically discover all C sources under src/ and all test programs under
# tests/.  The lists are evaluated at configure time, so adding or removing a
# source/test file only requires re-running 'meson setup' (or --reconfigure).
discover = 'import os,sys; root=sys.argv[1]; base=os.path.join(root, sys.argv[2]); print(chr(10).join(sorted(os.path.relpath(os.path.join(dp, f), root).replace(os.sep, "/") for dp, dn, fn in os.walk(base) for f in fn if f.endswith(".c") and not any(part.startswith(".") and part not in (".", "..") for part in os.path.relpath(os.path.join(dp, f), root).replace(os.sep, "/").split("/")))))'
source_files = run_command(python, '-c', discover, meson.project_source_root(), repo_prefix + 'src', check: true).stdout().strip().split('\n')
test_source_files = run_command(python, '-c', discover, meson.project_source_root(), repo_prefix + 'tests', check: true).stdout().strip().split('\n')
sources = files(source_files)
test_sources = files(test_source_files)

libstatic = static_library('cgraph', sources,
  include_directories: inc,
  install: false)

libshared = shared_library('cgraph', sources,
  include_directories: inc,
  dependencies: m_dep,
  install: false)

foreach test_source : test_sources
  name = fs.stem(test_source)
  test_exe = executable(name, test_source,
    include_directories: inc,
    link_with: libstatic,
    dependencies: m_dep,
    link_args: test_link_args,
    install: false)
  test(name, test_exe, workdir: tst)
endforeach
