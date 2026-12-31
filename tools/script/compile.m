#!/usr/bin/env -S octave -qf

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like Platforms
# gets source files iteratively from Directory src
# MATLAB/Octave system() only accepts a command string; discovery, directories
# and file deletion use native functions.

1;

function value = env_or(name, default_value)
  value = getenv(name);
  if isempty(value)
    value = default_value;
  end
end

function words = split_flags(flags)
  flags = strtrim(flags);
  if isempty(flags)
    words = {};
  else
    flags = strrep(flags, char(9), ' ');
    words = strsplit(flags, ' ');
    words = words(~cellfun(@isempty, words));
  end
end

function p = join_path(a, b)
  if isempty(a)
    p = b;
  elseif a(end) == filesep
    p = [a b];
  else
    p = [a filesep b];
  end
end

function files = discover(root)
  files = {};
  if ~exist(root, 'dir')
    return;
  end
  entries = dir(root);
  for i = 1:numel(entries)
    name = entries(i).name;
    if strcmp(name, '.') || strcmp(name, '..') || name(1) == '.'
      continue;
    end
    path = join_path(root, name);
    if entries(i).isdir
      sub = discover(path);
      files = [files, sub];
    elseif numel(name) > 2 && strcmp(name(end-1:end), '.c')
      files{end+1} = path;
    end
  end
  files = sort(files);
end

function status = run_cmd(cmd)
  status = system(cmd);
end

function ok = build_library(cfg)
  ok = true;
  if ~exist(cfg.LIB, 'dir')
    mkdir(cfg.LIB);
  end
  objs = {};
  for i = 1:numel(cfg.CFILES)
    file = cfg.CFILES{i};
    base = file(1:end-2);
    obj = [base '.o'];
    dep = [base '.d'];
    printf('compile %s to %s\n', file, obj);
    cmd = [cfg.CC ' ' cfg.CFLAGS ' -I' cfg.INC ' -I' cfg.SRC_TYPE ...
           ' -c "' file '" -o "' obj '" -MD -MF "' dep '"'];
    if run_cmd(cmd) ~= 0
      ok = false;
      return;
    end
    objs{end+1} = obj;
  end
  printf('compile %s\n', cfg.LIBSHARED);
  objstr = strjoin(cellfun(@(x) ['"' x '"'], objs, 'UniformOutput', false), ' ');
  cmd = [cfg.CC ' ' cfg.CSFLAGS ' -o "' cfg.LIBSHARED '" ' objstr ' -lm'];
  if run_cmd(cmd) ~= 0
    ok = false;
    return;
  end
  printf('compile %s\n', cfg.LIBSTATIC);
  if exist(cfg.LIBSTATIC, 'file')
    delete(cfg.LIBSTATIC);
  end
  cmd = [cfg.AR ' ' cfg.ARFLAGS ' "' cfg.LIBSTATIC '" ' objstr];
  if run_cmd(cmd) ~= 0
    ok = false;
    return;
  end
end

function built = build_tests(cfg)
  built = false(1, numel(cfg.TSTFILES));
  for i = 1:numel(cfg.TSTFILES)
    file = cfg.TSTFILES{i};
    target = file(1:end-2);
    printf('compile %s to %s\n', file, target);
    cmd = [cfg.CC ' ' cfg.CFLAGS ' -I' cfg.INC ' -I' cfg.SRC_TYPE ...
           ' -o "' target '" "' file '"'];
    if ~isempty(strfind(lower(cfg.CC), 'tcc'))
      cmd = [cmd ' "' cfg.LIBSTATIC '" -lm'];
    else
      cmd = [cmd ' -L' cfg.LIB ' -static -l' cfg.PRO ' -lm'];
    end
    if run_cmd(cmd) == 0
      built(i) = true;
    end
  end
end

function ok = run_tests(cfg, built)
  ok = true;
  for i = 1:numel(cfg.TSTFILES)
    if ~built(i)
      continue;
    end
    file = cfg.TSTFILES{i};
    target = file(1:end-2);
    [target_dir, target_name, target_ext] = fileparts(target);
    printf('test %s\n', target);
    old = pwd();
    try
      cd(target_dir);
      exe = fullfile(pwd(), [target_name target_ext]);
      if run_cmd(sprintf('"%s"', exe)) ~= 0
        ok = false;
      end
    catch
      ok = false;
    end
    cd(old);
  end
end

function remove_file(path)
  if exist(path, 'file')
    delete(path);
  end
end

function clean_files(cfg)
  for i = 1:numel(cfg.CFILES)
    file = cfg.CFILES{i};
    base = file(1:end-2);
    obj = [base '.o'];
    dep = [base '.d'];
    printf('clean %s\n', obj);
    remove_file(obj);
    printf('clean %s\n', dep);
    remove_file(dep);
  end
  printf('clean %s\n', cfg.LIBSHARED);
  remove_file(cfg.LIBSHARED);
  printf('clean %s\n', cfg.LIBSTATIC);
  remove_file(cfg.LIBSTATIC);
  for i = 1:numel(cfg.TSTFILES)
    file = cfg.TSTFILES{i};
    target = file(1:end-2);
    printf('clean %s\n', target);
    remove_file(target);
  end
end

function print_help(prog)
  printf('%s <target>\n', prog);
  printf('<target>: \n');
  printf('                    compile cgraph\n');
  printf('          all       compile cgraph\n');
  printf('          test      test cgraph\n');
  printf('          clean     clean all the generated files\n');
  printf('          distclean clean all the generated files and directories\n');
  printf('          help      commands to this program\n');
end

args = argv();
if numel(args) >= 1
  target = args{1};
else
  target = 'all';
end
prog = program_name();
if isempty(prog)
  prog = 'compile.m';
end

cfg.PRO = 'cgraph';
cfg.DIR = '.';
cfg.INC = join_path(cfg.DIR, 'include');
cfg.SRC = join_path(cfg.DIR, 'src');
cfg.SRC_TYPE = join_path(cfg.SRC, 'type');
cfg.TST = join_path(cfg.DIR, 'tests');
cfg.LIB = join_path(cfg.DIR, 'lib');
cfg.CC = env_or('CC', 'cc');
cfg.AR = env_or('AR', 'ar');
cfg.MODE = env_or('MODE', 'debug');
cfg.CFLAGS = '-std=c99 -Wall -pedantic -fPIC -fgnu89-inline';
extra = env_or('CFLAGS', '');
if ~isempty(extra)
  cfg.CFLAGS = [cfg.CFLAGS ' ' extra];
end
if isempty(strfind(lower(cfg.CC), 'tcc'))
  cfg.CFLAGS = [cfg.CFLAGS ' -pedantic-errors'];
end
if strcmp(cfg.MODE, 'debug')
  cfg.CFLAGS = [cfg.CFLAGS ' -g -DDEBUG -O0'];
elseif strcmp(cfg.MODE, 'release')
  cfg.CFLAGS = [cfg.CFLAGS ' -O2'];
end
cfg.CSFLAGS = env_or('CSFLAGS', '-shared');
cfg.ARFLAGS = env_or('ARFLAGS', '-rcs');
cfg.LIBSHARED = join_path(cfg.LIB, ['lib' cfg.PRO '.so']);
cfg.LIBSTATIC = join_path(cfg.LIB, ['lib' cfg.PRO '.a']);
cfg.CFILES = discover(cfg.SRC);
cfg.TSTFILES = discover(cfg.TST);

if strcmp(target, 'all')
  if ~build_library(cfg)
    exit(1);
  end
elseif strcmp(target, 'test')
  if ~build_library(cfg)
    exit(1);
  end
  built = build_tests(cfg);
  ok = run_tests(cfg, built);
  if ~all(built) || ~ok
    exit(1);
  end
elseif strcmp(target, 'clean')
  clean_files(cfg);
elseif strcmp(target, 'distclean')
  clean_files(cfg);
  printf('clean %s\n', cfg.LIB);
  if exist(cfg.LIB, 'dir')
    confirm_recursive_rmdir(false);
    rmdir(cfg.LIB, 's');
  end
elseif any(strcmp(target, {'help', '--help', '-h'}))
  print_help(prog);
else
  printf('%s is an unsupported command\n', target);
  printf('use "%s help" to know all supported commands\n', prog);
  exit(1);
end
exit(0);
