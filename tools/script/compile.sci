// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like Platforms
// gets source files iteratively from Directory src
// Scilab host() only accepts a command string; discovery, directories and
// file deletion use native Scilab functions.
// Scilab-cli cannot parse a #! line inside a script file, so run this
// script with: scilab-cli -quit -f compile.sci -args <target>

function status = run_cmd(cmd)
  if exists('host') then
    [status, out] = host(cmd);
    for i = 1:size(out,1)*size(out,2)
      line = out(i);
      if length(line) > 0 then
        mprintf('%s\n', line);
      end
    end
  else
    status = unix(cmd);
  end
endfunction

function files = discover(path)
  files = [];
  if ~isdir(path) then
    return;
  end
  entries = listfiles(path);
  for i = 1:size(entries,1)*size(entries,2)
    name = entries(i);
    if length(name) == 0 then
      continue;
    end
    if strcmp(part(name, 1), '.') == 0 then
      continue;
    end
    full = path + '/' + name;
    if isdir(full) then
      sub = discover(full);
      if size(sub,1) > 0 then
        files = [files; sub];
      end
    elseif length(name) > 2 & strcmp(part(name, length(name)-1:length(name)), '.c') == 0 then
      files = [files; full];
    end
  end
  n = size(files,1);
  for i = 1:n-1
    for j = i+1:n
      if strcmp(files(i), files(j)) > 0 then
        tmp = files(i);
        files(i) = files(j);
        files(j) = tmp;
      end
    end
  end
endfunction

function ok = build_library(srcfiles, nsrc, cc, ar, cflags, inc, src_type, lib, csflags, arflags, libshared, libstatic)
  ok = %t;
  if isdir(lib) == %f then
    mkdir(lib);
  end
  objs = '';
  for i = 1:nsrc
    file = srcfiles(i);
    base = part(file, 1:length(file)-2);
    obj = base + '.o';
    dep = base + '.d';
    mprintf('compile %s to %s\n', file, obj);
    cmd = cc + ' ' + cflags + ' -I' + inc + ' -I' + src_type + ' -c ' + file + ' -o ' + obj + ' -MD -MF ' + dep;
    if run_cmd(cmd) <> 0 then
      ok = %f;
      return;
    end
    objs = objs + ' ' + obj;
  end
  mprintf('compile %s\n', libshared);
  cmd = cc + ' ' + csflags + ' -o ' + libshared + objs + ' -lm';
  if run_cmd(cmd) <> 0 then
    ok = %f;
    return;
  end
  mprintf('compile %s\n', libstatic);
  if isfile(libstatic) then
    mdelete(libstatic);
  end
  cmd = ar + ' ' + arflags + ' ' + libstatic + objs;
  if run_cmd(cmd) <> 0 then
    ok = %f;
    return;
  end
endfunction

function built = build_tests(tstfiles, ntst, cc, cflags, inc, src_type, lib, libstatic, pro, is_tcc)
  built = zeros(ntst, 1);
  for i = 1:ntst
    file = tstfiles(i);
    target = part(file, 1:length(file)-2);
    mprintf('compile %s to %s\n', file, target);
    cmd = cc + ' ' + cflags + ' -I' + inc + ' -I' + src_type + ' -o ' + target + ' ' + file;
    if is_tcc then
      cmd = cmd + ' ' + libstatic + ' -lm';
    else
      cmd = cmd + ' -L' + lib + ' -static -l' + pro + ' -lm';
    end
    if run_cmd(cmd) == 0 then
      built(i) = 1;
    end
  end
endfunction

function ok = run_tests(tstfiles, ntst, built, tst)
  ok = %t;
  dq = ascii(34);
  for i = 1:ntst
    if built(i) == 1 then
      file = tstfiles(i);
      target = part(file, 1:length(file)-2);
      [tpath, tname, text] = fileparts(target);
      mprintf('test %s\n', target);
      old = pwd();
      if chdir(tpath) == %f then
        mprintf('cannot enter %s\n', tpath);
        ok = %f;
      else
        cmd = dq + pwd() + '/' + tname + text + dq;
        if run_cmd(cmd) <> 0 then
          ok = %f;
        end
        chdir(old);
      end
    end
  end
endfunction

function clean_files(srcfiles, nsrc, tstfiles, ntst, libshared, libstatic)
  for i = 1:nsrc
    file = srcfiles(i);
    base = part(file, 1:length(file)-2);
    obj = base + '.o';
    dep = base + '.d';
    mprintf('clean %s\n', obj);
    if isfile(obj) then
      mdelete(obj);
    end
    mprintf('clean %s\n', dep);
    if isfile(dep) then
      mdelete(dep);
    end
  end
  mprintf('clean %s\n', libshared);
  if isfile(libshared) then
    mdelete(libshared);
  end
  mprintf('clean %s\n', libstatic);
  if isfile(libstatic) then
    mdelete(libstatic);
  end
  for i = 1:ntst
    file = tstfiles(i);
    target = part(file, 1:length(file)-2);
    mprintf('clean %s\n', target);
    if isfile(target) then
      mdelete(target);
    end
  end
endfunction

function print_help(prog)
  mprintf('%s <target>\n', prog);
  mprintf('<target>: \n');
  mprintf('                    compile cgraph\n');
  mprintf('          all       compile cgraph\n');
  mprintf('          test      test cgraph\n');
  mprintf('          clean     clean all the generated files\n');
  mprintf('          distclean clean all the generated files and directories\n');
  mprintf('          help      commands to this program\n');
endfunction

args = sciargs();
nargs = size(args,1) * size(args,2);
target = 'all';
prog = 'compile.sci';
for i = 1:nargs
  item = args(i);
  if strcmp(item, '-f') == 0 then
    if i < nargs then
      prog = args(i+1);
    end
  end
  if strcmp(item, '-args') == 0 then
    if i < nargs then
      target = args(i+1);
    end
  end
end

PRO = 'cgraph';
DIR = '.';
INC = './include';
SRC = './src';
SRC_TYPE = './src/type';
TST = './tests';
LIB = './lib';
LIBSHARED = LIB + '/lib' + PRO + '.so';
LIBSTATIC = LIB + '/lib' + PRO + '.a';
CC = getenv('CC', 'cc');
if length(CC) == 0 then
  CC = 'cc';
end
AR = getenv('AR', 'ar');
if length(AR) == 0 then
  AR = 'ar';
end
BUILD_MODE = getenv('MODE', 'debug');
if length(BUILD_MODE) == 0 then
  BUILD_MODE = 'debug';
end
CSFLAGS = getenv('CSFLAGS', '-shared');
if length(CSFLAGS) == 0 then
  CSFLAGS = '-shared';
end
ARFLAGS = getenv('ARFLAGS', '-rcs');
if length(ARFLAGS) == 0 then
  ARFLAGS = '-rcs';
end
EXTRA_CFLAGS = getenv('CFLAGS', '');
CFLAGS = '-std=c99 -Wall -pedantic -fPIC -fgnu89-inline';
if length(EXTRA_CFLAGS) > 0 then
  CFLAGS = CFLAGS + ' ' + EXTRA_CFLAGS;
end
IS_TCC = ~isempty(strindex(CC, 'tcc'));
if ~IS_TCC then
  CFLAGS = CFLAGS + ' -pedantic-errors';
end
if strcmp(BUILD_MODE, 'debug') == 0 then
  CFLAGS = CFLAGS + ' -g -DDEBUG -O0';
elseif strcmp(BUILD_MODE, 'release') == 0 then
  CFLAGS = CFLAGS + ' -O2';
end

srcfiles = discover(SRC);
nsrc = size(srcfiles,1) * size(srcfiles,2);
tstfiles = discover(TST);
ntst = size(tstfiles,1) * size(tstfiles,2);

if strcmp(target, 'all') == 0 then
  if build_library(srcfiles, nsrc, CC, AR, CFLAGS, INC, SRC_TYPE, LIB, CSFLAGS, ARFLAGS, LIBSHARED, LIBSTATIC) == %f then
    exit(1);
  end
elseif strcmp(target, 'test') == 0 then
  if build_library(srcfiles, nsrc, CC, AR, CFLAGS, INC, SRC_TYPE, LIB, CSFLAGS, ARFLAGS, LIBSHARED, LIBSTATIC) == %f then
    exit(1);
  end
  built = build_tests(tstfiles, ntst, CC, CFLAGS, INC, SRC_TYPE, LIB, LIBSTATIC, PRO, IS_TCC);
  tests_ok = run_tests(tstfiles, ntst, built, TST);
  if sum(built) < ntst then
    tests_ok = %f;
  end
  if tests_ok == %f then
    exit(1);
  end
elseif strcmp(target, 'clean') == 0 then
  clean_files(srcfiles, nsrc, tstfiles, ntst, LIBSHARED, LIBSTATIC);
elseif strcmp(target, 'distclean') == 0 then
  clean_files(srcfiles, nsrc, tstfiles, ntst, LIBSHARED, LIBSTATIC);
  mprintf('clean %s\n', LIB);
  if isdir(LIB) then
    rmdir(LIB, 's');
  end
elseif (strcmp(target, 'help') == 0) | (strcmp(target, '--help') == 0) | (strcmp(target, '-h') == 0) then
  print_help(prog);
else
  dq = ascii(34);
  mprintf('%s is an unsupported command\n', target);
  mprintf('use %s%s help%s to know all supported commands\n', dq, prog, dq);
  exit(1);
end
exit(0);
