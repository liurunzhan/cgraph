// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like Platforms
// gets source files iteratively from Directory src

constant PRO = "cgraph";
constant DIR = ".";
constant INC = "./include";
constant SRC = "./src";
constant SRC_TYPE = "./src/type";
constant TST = "./tests";
constant LIB = "./lib";

string CC, AR, MODE, CFLAGS, CSFLAGS, ARFLAGS;
string LIBSHARED, LIBSTATIC;
array(string) cfiles, tstfiles, built;

string env_or(string name, string def) {
  string v = getenv(name);
  if (!v || sizeof(v) == 0) return def;
  return v;
}

array(string) split_flags(string s) {
  s = replace(s, "\t", " ");
  return filter(s / " ", lambda(string w) { return sizeof(w) > 0; });
}

string join_path(string a, string b) {
  if (sizeof(a) == 0) return b;
  if (a[-1] == '/') return a + b;
  return a + "/" + b;
}

array(string) discover(string dir) {
  array(string) result = ({});
  if (!Stdio.is_dir(dir)) return result;
  mixed err = catch {
    array(string) entries = get_dir(dir);
    for (int i = 0; i < sizeof(entries); i++) {
      string name = entries[i];
      if (sizeof(name) == 0 || name[0] == '.') continue;
      string path = join_path(dir, name);
      if (Stdio.is_dir(path)) {
        result += discover(path);
      } else if (sizeof(name) > 2 && name[-2..] == ".c") {
        result += ({ path });
      }
    }
  };
  if (err) return ({});
  return sort(result);
}

int run_command(array(string) argv) {
  int status = 1;
  mixed err = catch {
    object p = Process.create_process(argv, ([
      "stdout": Stdio.stdout,
      "stderr": Stdio.stderr
    ]));
    status = p->wait();
  };
  if (err) {
    write("error: command failed\n");
    return 1;
  }
  return status;
}

void init_config() {
  string extra;
  CC = env_or("CC", "cc");
  AR = env_or("AR", "ar");
  MODE = env_or("MODE", "debug");
  CSFLAGS = env_or("CSFLAGS", "-shared");
  ARFLAGS = env_or("ARFLAGS", "-rcs");
  extra = env_or("CFLAGS", "");
  CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
  if (sizeof(extra) > 0) CFLAGS += " " + extra;
  if (strstr(CC, "tcc") < 0) CFLAGS += " -pedantic-errors";
  if (MODE == "debug") CFLAGS += " -g -DDEBUG -O0";
  else if (MODE == "release") CFLAGS += " -O2";
  LIBSHARED = LIB + "/lib" + PRO + ".so";
  LIBSTATIC = LIB + "/lib" + PRO + ".a";
  cfiles = discover(SRC);
  tstfiles = discover(TST);
}

int build_library() {
  if (!Stdio.is_dir(LIB)) mkdir(LIB);
  array(string) objs = ({});
  array(string) flags = split_flags(CFLAGS);
  for (int i = 0; i < sizeof(cfiles); i++) {
    string file = cfiles[i];
    string base = file[0..sizeof(file)-3];
    string obj = base + ".o";
    string dep = base + ".d";
    write("compile %s to %s\n", file, obj);
    array(string) args = flags + ({ "-I" + INC, "-I" + SRC_TYPE, "-c", file, "-o", obj, "-MD", "-MF", dep });
    if (run_command(args) != 0) return 0;
    objs += ({ obj });
  }
  write("compile %s\n", LIBSHARED);
  array(string) link_args = split_flags(CSFLAGS) + ({ "-o", LIBSHARED }) + objs + ({ "-lm" });
  if (run_command(link_args) != 0) return 0;
  write("compile %s\n", LIBSTATIC);
  if (file_stat(LIBSTATIC)) rm(LIBSTATIC);
  array(string) ar_args = split_flags(ARFLAGS) + ({ LIBSTATIC }) + objs;
  if (run_command(ar_args) != 0) return 0;
  return 1;
}

int build_tests() {
  int ok = 1;
  built = ({});
  array(string) flags = split_flags(CFLAGS);
  int is_tcc = strstr(CC, "tcc") >= 0;
  for (int i = 0; i < sizeof(tstfiles); i++) {
    string file = tstfiles[i];
    string target = file[0..sizeof(file)-3];
    write("compile %s to %s\n", file, target);
    array(string) args = flags + ({ "-I" + INC, "-I" + SRC_TYPE, "-o", target, file });
    if (is_tcc) {
      args += ({ LIBSTATIC, "-lm" });
    } else {
      args += ({ "-L" + LIB, "-static", "-l" + PRO, "-lm" });
    }
    if (run_command(args) == 0) {
      built += ({ target });
    } else {
      ok = 0;
    }
  }
  return ok;
}

int contains_string(array(string) arr, string value) {
  for (int i = 0; i < sizeof(arr); i++) {
    if (arr[i] == value) return 1;
  }
  return 0;
}

int run_tests() {
  int ok = 1;
  string old = getcwd();
  for (int i = 0; i < sizeof(tstfiles); i++) {
    string file = tstfiles[i];
    string target = file[0..sizeof(file)-3];
    if (!contains_string(built, target)) continue;
    string executable = join_path(old, target);
    write("test %s\n", target);
    cd(TST);
    int status = run_command(({ executable }));
    cd(old);
    if (status != 0) ok = 0;
  }
  return ok;
}

void clean_files() {
  for (int i = 0; i < sizeof(cfiles); i++) {
    string file = cfiles[i];
    string base = file[0..sizeof(file)-3];
    string obj = base + ".o";
    string dep = base + ".d";
    write("clean %s\n", obj);
    if (file_stat(obj)) rm(obj);
    write("clean %s\n", dep);
    if (file_stat(dep)) rm(dep);
  }
  write("clean %s\n", LIBSHARED);
  if (file_stat(LIBSHARED)) rm(LIBSHARED);
  write("clean %s\n", LIBSTATIC);
  if (file_stat(LIBSTATIC)) rm(LIBSTATIC);
  for (int i = 0; i < sizeof(tstfiles); i++) {
    string file = tstfiles[i];
    string target = file[0..sizeof(file)-3];
    write("clean %s\n", target);
    if (file_stat(target)) rm(target);
  }
}

void remove_tree(string path) {
  if (!file_stat(path)) return;
  if (Stdio.is_dir(path)) {
    array(string) entries = get_dir(path);
    for (int i = 0; i < sizeof(entries); i++) {
      string name = entries[i];
      if (name == "." || name == "..") continue;
      remove_tree(join_path(path, name));
    }
    rmdir(path);
  } else {
    rm(path);
  }
}

void print_help(string prog) {
  write("%s <target>\n", prog);
  write("<target>: \n");
  write("                    compile cgraph\n");
  write("          all       compile cgraph\n");
  write("          test      test cgraph\n");
  write("          clean     clean all the generated files\n");
  write("          distclean clean all the generated files and directories\n");
  write("          help      commands to this program\n");
}

int main(int argc, array(string) argv) {
  string prog = argc > 0 ? argv[0] : "compile.pike";
  string target = argc > 1 ? argv[1] : "all";
  init_config();
  if (target == "all") {
    if (!build_library()) return 1;
  } else if (target == "test") {
    if (!build_library()) return 1;
    int tests_ok = build_tests();
    int run_ok = run_tests();
    if (!tests_ok || !run_ok) return 1;
  } else if (target == "clean") {
    clean_files();
  } else if (target == "distclean") {
    clean_files();
    write("clean %s\n", LIB);
    remove_tree(LIB);
  } else if (target == "help" || target == "--help" || target == "-h") {
    print_help(prog);
  } else {
    write("%s is an unsupported command\n", target);
    write("use \"%s help\" to know all supported commands\n", prog);
    return 1;
  }
  return 0;
}
