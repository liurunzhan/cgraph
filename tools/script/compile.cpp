/*
 * Date : 2022-07-01
 * A self-contained script to compile Library cgraph in Unix-like and Windows
 * platforms. Compile this file with a C++ compiler and run the resulting
 * program from the repository root.
 */

#if !defined(_WIN32) && !defined(_WIN64) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#if defined(_WIN32) || defined(_WIN64)
#if defined(__CYGWIN__)
#define PLATFORM_WINDOWS 0
#else
#define PLATFORM_WINDOWS 1
#endif
#else
#define PLATFORM_WINDOWS 0
#endif

#if PLATFORM_WINDOWS
#include <direct.h>
#include <io.h>
#include <process.h>
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Config {
  std::string pro;
  std::string cc;
  std::string ar;
  std::string csflags;
  std::string arflags;
  std::string cflags;
  bool cc_is_tcc;
  std::string inc;
  std::string src;
  std::string src_type;
  std::string tst;
  std::string lib;
  std::string libshared;
  std::string libstatic;
};

static char platform_separator() {
#if PLATFORM_WINDOWS
  return '\\';
#else
  return '/';
#endif
}

static std::string join_path(const std::string &a, const std::string &b) {
  return a + platform_separator() + b;
}

static bool ends_with(const std::string &s, const std::string &suffix) {
  return s.size() >= suffix.size() &&
         s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static std::string environment_default(const char *name, const char *fallback) {
  const char *value = getenv(name);
  if (value == NULL || value[0] == '\0') {
    return std::string(fallback);
  }
  return std::string(value);
}

static bool is_tcc_compiler(const std::string &cc) {
  std::string base = cc;
  size_t slash = cc.find_last_of("/\\");
  size_t i;
  if (slash != std::string::npos) {
    base = cc.substr(slash + 1);
  }
  for (i = 0; i < base.size(); i++) {
    if (base[i] >= 'A' && base[i] <= 'Z') {
      base[i] = static_cast<char>(base[i] - 'A' + 'a');
    }
  }
  return base.find("tcc") != std::string::npos;
}

static Config make_config() {
  Config cfg;
  std::string extra;
  std::string mode;
  cfg.pro = "cgraph";
  cfg.cc = environment_default("CC", "cc");
  cfg.ar = environment_default("AR", "ar");
  cfg.csflags = environment_default("CSFLAGS", "-shared");
  cfg.arflags = environment_default("ARFLAGS", "-rcs");
  cfg.cc_is_tcc = is_tcc_compiler(cfg.cc);
  cfg.cflags = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
  extra = environment_default("CFLAGS", "");
  if (!extra.empty()) {
    cfg.cflags += " " + extra;
  }
  if (!cfg.cc_is_tcc) {
    cfg.cflags += " -pedantic-errors";
  }
  mode = environment_default("MODE", "debug");
  if (mode == "debug") {
    cfg.cflags += " -g -DDEBUG -O0";
  } else if (mode == "release") {
    cfg.cflags += " -O2";
  }
  cfg.inc = "include";
  cfg.src = "src";
  cfg.src_type = join_path(cfg.src, "type");
  cfg.tst = "tests";
  cfg.lib = "lib";
#if PLATFORM_WINDOWS
  cfg.libshared = join_path(cfg.lib, "lib" + cfg.pro + ".dll");
  cfg.libstatic = join_path(cfg.lib, "lib" + cfg.pro + ".lib");
#else
  cfg.libshared = join_path(cfg.lib, "lib" + cfg.pro + ".so");
  cfg.libstatic = join_path(cfg.lib, "lib" + cfg.pro + ".a");
#endif
  return cfg;
}

static bool ensure_directory(const std::string &path) {
  int status;
  errno = 0;
#if PLATFORM_WINDOWS
  status = _mkdir(path.c_str());
#else
  status = mkdir(path.c_str(), 0777);
#endif
  if (status == 0 || errno == EEXIST) {
    return true;
  }
  std::cerr << "create directory " << path << " error: "
            << std::strerror(errno) << std::endl;
  return false;
}

static std::vector<std::string> split_command(const std::string &text) {
  std::vector<std::string> args;
  size_t i = 0;
  while (i < text.size()) {
    std::string token;
    bool has_token = false;
    char quote = '\0';
    while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) {
      i++;
    }
    if (i >= text.size()) {
      break;
    }
    while (i < text.size()) {
      char c = text[i];
      if ('\0' != quote) {
        if (c == quote) {
          quote = '\0';
        } else {
          token += c;
        }
        i++;
      } else if ('"' == c || '\'' == c) {
        quote = c;
        has_token = true;
        i++;
      } else if (std::isspace(static_cast<unsigned char>(c))) {
        break;
      } else {
        token += c;
        has_token = true;
        i++;
      }
    }
    if (has_token) {
      args.push_back(token);
    }
  }
  return args;
}

static void append_command(std::vector<std::string> &args,
                           const std::string &text) {
  std::vector<std::string> words = split_command(text);
  args.insert(args.end(), words.begin(), words.end());
}

static bool execute_command(const std::vector<std::string> &arguments,
                            const std::string &directory = std::string()) {
  std::vector<char *> argv;
  size_t i;
  if (arguments.empty()) {
    return false;
  }
  for (i = 0; i < arguments.size(); i++) {
    argv.push_back(const_cast<char *>(arguments[i].c_str()));
  }
  argv.push_back(NULL);
  std::fflush(NULL);
#if PLATFORM_WINDOWS
  {
    char buffer[4096];
    std::string previous;
    bool changed = false;
    if (!directory.empty()) {
      if (NULL == _getcwd(buffer, static_cast<int>(sizeof(buffer)))) {
        std::perror("_getcwd");
        return false;
      }
      previous = buffer;
      if (0 != _chdir(directory.c_str())) {
        std::cerr << "cannot enter " << directory << ": "
                  << std::strerror(errno) << std::endl;
        return false;
      }
      changed = true;
    }
    bool ok = 0 == _spawnvp(_P_WAIT, argv[0],
                            reinterpret_cast<const char *const *>(argv.data()));
    if (changed) {
      _chdir(previous.c_str());
    }
    return ok;
  }
#else
  {
    pid_t pid = fork();
    if (pid < 0) {
      std::perror("fork");
      return false;
    }
    if (0 == pid) {
      if (!directory.empty() && 0 != chdir(directory.c_str())) {
        std::cerr << "cannot enter " << directory << ": "
                  << std::strerror(errno) << std::endl;
        _exit(127);
      }
      execvp(argv[0], &argv[0]);
      std::cerr << "exec " << argv[0] << ": "
                << std::strerror(errno) << std::endl;
      _exit(127);
    }
    {
      int status;
      if (waitpid(pid, &status, 0) < 0) {
        std::perror("waitpid");
        return false;
      }
      return WIFEXITED(status) && 0 == WEXITSTATUS(status);
    }
  }
#endif
}

static bool scan_c_files(const std::string &directory,
                         std::vector<std::string> &out, bool recursive) {
#if PLATFORM_WINDOWS
  std::string pattern = join_path(directory, "*");
  WIN32_FIND_DATAA data;
  HANDLE handle = FindFirstFileA(pattern.c_str(), &data);
  if (handle == INVALID_HANDLE_VALUE) {
    return ERROR_FILE_NOT_FOUND == GetLastError();
  }
  do {
    std::string name = data.cFileName;
    std::string path;
    if (!name.empty() && name[0] == '.') {
      continue;
    }
    path = join_path(directory, name);
    if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      if (recursive && !scan_c_files(path, out, recursive)) {
        FindClose(handle);
        return false;
      }
    } else if (ends_with(name, ".c")) {
      out.push_back(path);
    }
  } while (FindNextFileA(handle, &data));
  FindClose(handle);
#else
  DIR *dir = opendir(directory.c_str());
  struct dirent *entry;
  if (dir == NULL) {
    return false;
  }
  while ((entry = readdir(dir)) != NULL) {
    std::string name = entry->d_name;
    std::string path;
    struct stat info;
    if (!name.empty() && name[0] == '.') {
      continue;
    }
    path = join_path(directory, name);
    if (stat(path.c_str(), &info) != 0) {
      continue;
    }
    if (S_ISDIR(info.st_mode)) {
      if (recursive && !scan_c_files(path, out, recursive)) {
        closedir(dir);
        return false;
      }
    } else if (S_ISREG(info.st_mode) && ends_with(name, ".c")) {
      out.push_back(path);
    }
  }
  closedir(dir);
#endif
  std::sort(out.begin(), out.end());
  return true;
}

static void remove_tree(const std::string &path) {
#if PLATFORM_WINDOWS
  DWORD attributes = GetFileAttributesA(path.c_str());
  if (attributes == INVALID_FILE_ATTRIBUTES) {
    return;
  }
  if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
    std::string pattern = join_path(path, "*");
    WIN32_FIND_DATAA data;
    HANDLE handle = FindFirstFileA(pattern.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE) {
      do {
        std::string name = data.cFileName;
        if (name == "." || name == "..") {
          continue;
        }
        remove_tree(join_path(path, name));
      } while (FindNextFileA(handle, &data));
      FindClose(handle);
    }
    RemoveDirectoryA(path.c_str());
  } else {
    DeleteFileA(path.c_str());
  }
#else
  struct stat info;
  if (lstat(path.c_str(), &info) != 0) {
    return;
  }
  if (S_ISDIR(info.st_mode)) {
    DIR *dir = opendir(path.c_str());
    if (dir != NULL) {
      struct dirent *entry;
      while ((entry = readdir(dir)) != NULL) {
        std::string name = entry->d_name;
        if (name == "." || name == "..") {
          continue;
        }
        remove_tree(join_path(path, name));
      }
      closedir(dir);
    }
    rmdir(path.c_str());
  } else {
    std::remove(path.c_str());
  }
#endif
}

static std::string replace_c_suffix(const std::string &path, char extension) {
  std::string result = path;
  if (result.size() >= 2 && result[result.size() - 2] == '.' &&
      result[result.size() - 1] == 'c') {
    result[result.size() - 1] = extension;
  }
  return result;
}

static std::string remove_suffix(const std::string &path,
                                 const std::string &suffix) {
  if (ends_with(path, suffix)) {
    return path.substr(0, path.size() - suffix.size());
  }
  return path;
}

static std::string test_target_path(const std::string &source) {
  std::string base = remove_suffix(source, ".c");
#if PLATFORM_WINDOWS
  return base + ".exe";
#else
  return base;
#endif
}

static bool build_library(const Config &cfg,
                          const std::vector<std::string> &sources) {
  std::vector<std::string> objects;
  size_t i;
  if (sources.empty()) {
    std::cerr << "no C source files found under " << cfg.src << std::endl;
    return false;
  }
  if (!ensure_directory(cfg.lib)) {
    return false;
  }
  for (i = 0; i < sources.size(); i++) {
    const std::string &source = sources[i];
    std::string object = replace_c_suffix(source, 'o');
    std::string dependency = replace_c_suffix(source, 'd');
    std::vector<std::string> command;
    std::cout << "compile " << source << " to " << object << "\n";
    append_command(command, cfg.cc);
    append_command(command, cfg.cflags);
    command.push_back("-I" + cfg.inc);
    command.push_back("-I" + cfg.src_type);
    command.push_back("-c");
    command.push_back(source);
    command.push_back("-o");
    command.push_back(object);
    command.push_back("-MD");
    command.push_back("-MF");
    command.push_back(dependency);
    if (!execute_command(command)) {
      return false;
    }
    objects.push_back(object);
  }
  {
    std::vector<std::string> command;
    std::cout << "compile " << cfg.libshared << "\n";
    append_command(command, cfg.cc);
    append_command(command, cfg.csflags);
    command.push_back("-o");
    command.push_back(cfg.libshared);
    for (i = 0; i < objects.size(); i++) {
      command.push_back(objects[i]);
    }
    command.push_back("-lm");
    if (!execute_command(command)) {
      return false;
    }
  }
  {
    std::vector<std::string> command;
    std::cout << "compile " << cfg.libstatic << "\n";
    std::remove(cfg.libstatic.c_str());
    append_command(command, cfg.ar);
    append_command(command, cfg.arflags);
    command.push_back(cfg.libstatic);
    for (i = 0; i < objects.size(); i++) {
      command.push_back(objects[i]);
    }
    if (!execute_command(command)) {
      return false;
    }
  }
  return true;
}

static bool build_tests(const Config &cfg,
                        const std::vector<std::string> &tests,
                        std::vector<std::string> &built) {
  bool ok = true;
  size_t i;
  built.clear();
  for (i = 0; i < tests.size(); i++) {
    const std::string &source = tests[i];
    std::string target = test_target_path(source);
    std::vector<std::string> command;
    std::cout << "compile " << source << " to " << target << "\n";
    append_command(command, cfg.cc);
    append_command(command, cfg.cflags);
    command.push_back("-I" + cfg.inc);
    command.push_back("-I" + cfg.src_type);
    command.push_back("-o");
    command.push_back(target);
    command.push_back(source);
    if (cfg.cc_is_tcc) {
      command.push_back(cfg.libstatic);
      command.push_back("-lm");
    } else {
      command.push_back("-L" + cfg.lib);
      command.push_back("-static");
      command.push_back("-l" + cfg.pro);
      command.push_back("-lm");
    }
    if (execute_command(command)) {
      built.push_back(target);
    } else {
      ok = false;
    }
  }
  return ok;
}

static bool run_tests(const Config &cfg,
                      const std::vector<std::string> &built) {
  bool ok = true;
  size_t i;
  (void)cfg;
  for (i = 0; i < built.size(); i++) {
    const std::string &target = built[i];
    size_t slash = target.find_last_of("/\\");
    std::string name = (slash == std::string::npos)
                           ? target
                           : target.substr(slash + 1);
    std::string directory = (slash == std::string::npos)
                                ? std::string(".")
                                : target.substr(0, slash);
    std::vector<std::string> command;
    std::cout << "test " << target << "\n";
#if PLATFORM_WINDOWS
    command.push_back(".\\" + name);
#else
    command.push_back("./" + name);
#endif
    if (!execute_command(command, directory)) {
      ok = false;
    }
  }
  return ok;
}

static void clean_files(const Config &cfg) {
  std::vector<std::string> files;
  size_t i;
  if (scan_c_files(cfg.src, files, true)) {
    for (i = 0; i < files.size(); i++) {
      std::string object = replace_c_suffix(files[i], 'o');
      std::string dependency = replace_c_suffix(files[i], 'd');
      std::cout << "clean " << object << "\n";
      std::remove(object.c_str());
      std::cout << "clean " << dependency << "\n";
      std::remove(dependency.c_str());
    }
  }
  std::cout << "clean " << cfg.libshared << "\n";
  std::remove(cfg.libshared.c_str());
  std::cout << "clean " << cfg.libstatic << "\n";
  std::remove(cfg.libstatic.c_str());
  files.clear();
  if (scan_c_files(cfg.tst, files, false)) {
    for (i = 0; i < files.size(); i++) {
      std::string target = test_target_path(files[i]);
      std::cout << "clean " << target << "\n";
      std::remove(target.c_str());
    }
  }
}

static void print_help(const char *program) {
  std::cout << program << " <target>" << std::endl;
  std::cout << "<target>: " << std::endl;
  std::cout << "                    compile cgraph" << std::endl;
  std::cout << "          all       compile cgraph" << std::endl;
  std::cout << "          test      test cgraph" << std::endl;
  std::cout << "          clean     clean all the generated files" << std::endl;
  std::cout << "          distclean clean all the generated files and "
               "directories"
            << std::endl;
  std::cout << "          help      commands to this program" << std::endl;
}

int main(int argc, char *argv[]) {
  Config cfg = make_config();
  std::vector<std::string> sources;
  std::string target = (argc > 1) ? std::string(argv[1]) : std::string("all");
  int status = 0;
  if (target == "all") {
    if (!scan_c_files(cfg.src, sources, true)) {
      std::cerr << "read directory " << cfg.src << " error!" << std::endl;
      status = 1;
    } else if (!build_library(cfg, sources)) {
      status = 1;
    }
  } else if (target == "test") {
    if (!scan_c_files(cfg.src, sources, true)) {
      std::cerr << "read directory " << cfg.src << " error!" << std::endl;
      status = 1;
    } else if (!build_library(cfg, sources)) {
      status = 1;
    } else {
      std::vector<std::string> tests;
      std::vector<std::string> built;
      bool ok;
      scan_c_files(cfg.tst, tests, false);
      ok = build_tests(cfg, tests, built);
      if (!run_tests(cfg, built)) {
        ok = false;
      }
      if (!ok) {
        status = 1;
      }
    }
  } else if (target == "clean") {
    clean_files(cfg);
  } else if (target == "distclean") {
    clean_files(cfg);
    std::cout << "clean " << cfg.lib << "\n";
    remove_tree(cfg.lib);
  } else if (target == "help" || target == "--help" || target == "-h") {
    print_help(argv[0]);
  } else {
    std::cout << target << " is an unsupported command" << std::endl;
    std::cout << "use \"" << argv[0]
              << " help\" to know all supported commands" << std::endl;
    status = 1;
  }
  return status;
}
