//!/usr/bin/env -S tcc -run

/*
 * Date : 2022-07-01
 * A script to compile Library cgraph in Unix-like and Windows Platforms
 * gets source files iteratively from Directory src
 *
 * This file is self-contained: run it with "tcc -run compile.c <target>" or
 * compile it with a C compiler and execute the resulting program. All paths
 * are relative to the repository root.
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
#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRO "cgraph"
#define TRUE (1)
#define FALSE (0)

typedef struct {
  char *data;
  size_t length;
  size_t capacity;
} Buffer;

typedef struct {
  char **items;
  size_t count;
  size_t capacity;
} StringList;

typedef struct {
  char *cc;
  char *ar;
  char *csflags;
  char *arflags;
  Buffer cflags;
  int cc_is_tcc;
  char *inc;
  char *src;
  char *src_type;
  char *tst;
  char *lib;
  char *libshared;
  char *libstatic;
} Config;

/**
 * @brief Allocate a copy of a string, exiting on allocation failure.
 * @return The newly allocated string.
 */
static char *duplicate_string(const char *s) {
  size_t n = strlen(s) + 1;
  char *p = (char *)malloc(n);
  if (NULL == p) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  memcpy(p, s, n);
  return p;
}

/**
 * @brief Allocate the concatenation of two strings.
 * @return The newly allocated string.
 */
static char *string_concat(const char *a, const char *b) {
  size_t na = strlen(a), nb = strlen(b);
  char *p = (char *)malloc(na + nb + 1);
  if (NULL == p) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  memcpy(p, a, na);
  memcpy(p + na, b, nb + 1);
  return p;
}

static void buffer_init(Buffer *b) {
  b->data = NULL;
  b->length = 0;
  b->capacity = 0;
}

static void buffer_reserve(Buffer *b, size_t extra) {
  if (b->length + extra + 1 > b->capacity) {
    size_t capacity = (b->capacity > 0) ? b->capacity * 2 : 256;
    char *data;
    while (capacity < b->length + extra + 1) {
      capacity *= 2;
    }
    data = (char *)realloc(b->data, capacity);
    if (NULL == data) {
      fprintf(stderr, "out of memory\n");
      exit(1);
    }
    b->data = data;
    b->capacity = capacity;
  }
}

static void buffer_append(Buffer *b, const char *s) {
  size_t n = strlen(s);
  buffer_reserve(b, n);
  memcpy(b->data + b->length, s, n);
  b->length += n;
  b->data[b->length] = '\0';
}

static void buffer_append_char(Buffer *b, char c) {
  buffer_reserve(b, 1);
  b->data[b->length++] = c;
  b->data[b->length] = '\0';
}

static void buffer_clear(Buffer *b) {
  b->length = 0;
  if (NULL != b->data) {
    b->data[0] = '\0';
  }
}

static const char *buffer_cstr(const Buffer *b) {
  return (NULL != b->data) ? b->data : "";
}

static void buffer_free(Buffer *b) {
  free(b->data);
  b->data = NULL;
  b->length = 0;
  b->capacity = 0;
}

static void list_init(StringList *l) {
  l->items = NULL;
  l->count = 0;
  l->capacity = 0;
}

static void list_add(StringList *l, const char *s) {
  if (l->count == l->capacity) {
    size_t capacity = (l->capacity > 0) ? l->capacity * 2 : 64;
    char **items = (char **)realloc(l->items, capacity * sizeof(char *));
    if (NULL == items) {
      fprintf(stderr, "out of memory\n");
      exit(1);
    }
    l->items = items;
    l->capacity = capacity;
  }
  l->items[l->count++] = duplicate_string(s);
}

static void list_free(StringList *l) {
  size_t i;
  for (i = 0; i < l->count; i++) {
    free(l->items[i]);
  }
  free(l->items);
  list_init(l);
}

/**
 * @brief Remove every stored string while keeping the list initialized.
 */
static void list_clear(StringList *l) {
  size_t i;
  for (i = 0; i < l->count; i++) {
    free(l->items[i]);
  }
  l->count = 0;
}

/**
 * @brief Split a command string into arguments without invoking a shell.
 */
static void list_add_tokens(StringList *l, const char *text) {
  Buffer token;
  size_t i = 0;
  if (NULL == text) {
    return;
  }
  buffer_init(&token);
  while ('\0' != text[i]) {
    char quote = '\0';
    int has_token = 0;
    while ('\0' != text[i] && isspace((unsigned char)text[i])) {
      i++;
    }
    if ('\0' == text[i]) {
      break;
    }
    buffer_clear(&token);
    while ('\0' != text[i]) {
      char c = text[i];
      if ('\0' != quote) {
        if (c == quote) {
          quote = '\0';
        } else {
          buffer_append_char(&token, c);
        }
        i++;
      } else if ('\"' == c || '\'' == c) {
        quote = c;
        has_token = 1;
        i++;
      } else if (isspace((unsigned char)c)) {
        break;
      } else {
        buffer_append_char(&token, c);
        has_token = 1;
        i++;
      }
    }
    if (has_token) {
      list_add(l, buffer_cstr(&token));
    }
  }
  buffer_free(&token);
}

static void list_add_option(StringList *l, const char *prefix, const char *value) {
  char *argument = string_concat(prefix, value);
  list_add(l, argument);
  free(argument);
}

static char **list_to_argv(const StringList *l) {
  char **argv = (char **)malloc((l->count + 1) * sizeof(char *));
  size_t i;
  if (NULL == argv) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  for (i = 0; i < l->count; i++) {
    argv[i] = l->items[i];
  }
  argv[l->count] = NULL;
  return argv;
}

/**
 * @brief Run a command from an argument vector using the native process API.
 */
static int execute_argv(const StringList *arguments, const char *directory) {
  char **argv;
  int result = FALSE;
  if (NULL == arguments || 0 == arguments->count) {
    return FALSE;
  }
  argv = list_to_argv(arguments);
  fflush(NULL);
#if PLATFORM_WINDOWS
  {
    char previous[4096];
    int changed = FALSE;
    if (NULL != directory && '\0' != *directory) {
      if (NULL == _getcwd(previous, (int)sizeof(previous))) {
        perror("_getcwd");
        free(argv);
        return FALSE;
      }
      if (0 != _chdir(directory)) {
        fprintf(stderr, "cannot enter %s: %s\n", directory, strerror(errno));
        free(argv);
        return FALSE;
      }
      changed = TRUE;
    }
    result = (0 == _spawnvp(_P_WAIT, argv[0], (const char *const *)argv)) ? TRUE : FALSE;
    if (changed) {
      _chdir(previous);
    }
  }
#else
  {
    pid_t pid = fork();
    if (pid < 0) {
      perror("fork");
    } else if (0 == pid) {
      if (NULL != directory && '\0' != *directory &&
          0 != chdir(directory)) {
        fprintf(stderr, "cannot enter %s: %s\n", directory, strerror(errno));
        _exit(127);
      }
      execvp(argv[0], argv);
      fprintf(stderr, "exec %s: %s\n", argv[0], strerror(errno));
      _exit(127);
    } else {
      int status;
      if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
      } else if (WIFEXITED(status) && 0 == WEXITSTATUS(status)) {
        result = TRUE;
      }
    }
  }
#endif
  free(argv);
  return result;
}

static int compare_strings(const void *a, const void *b) {
  const char *sa = *(const char * const *)a;
  const char *sb = *(const char * const *)b;
  return strcmp(sa, sb);
}

static void list_sort(StringList *l) {
  if (l->count > 1) {
    qsort(l->items, l->count, sizeof(char *), compare_strings);
  }
}

static char platform_separator(void) {
#if PLATFORM_WINDOWS
  return '\\';
#else
  return '/';
#endif
}

static char *path_join(const char *a, const char *b) {
  size_t na = strlen(a), nb = strlen(b);
  char *p = (char *)malloc(na + nb + 2);
  if (NULL == p) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  memcpy(p, a, na);
  p[na] = platform_separator();
  memcpy(p + na + 1, b, nb + 1);
  return p;
}

static int has_suffix(const char *s, const char *suffix) {
  size_t ns = strlen(s), nx = strlen(suffix);
  return (ns >= nx && 0 == strcmp(s + ns - nx, suffix)) ? TRUE : FALSE;
}

static char *replace_c_suffix(const char *path, char extension) {
  size_t n = strlen(path);
  char *result = duplicate_string(path);
  if (n >= 2 && '.' == result[n - 2] && 'c' == result[n - 1]) {
    result[n - 1] = extension;
  }
  return result;
}

static char *remove_suffix(const char *path, const char *suffix) {
  size_t n = strlen(path), nx = strlen(suffix);
  char *result;
  if (n >= nx && 0 == strcmp(path + n - nx, suffix)) {
    n -= nx;
  }
  result = (char *)malloc(n + 1);
  if (NULL == result) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  memcpy(result, path, n);
  result[n] = '\0';
  return result;
}

static char *test_target_path(const char *source) {
  char *base = remove_suffix(source, ".c");
#if PLATFORM_WINDOWS
  {
    char *target = string_concat(base, ".exe");
    free(base);
    return target;
  }
#else
  return base;
#endif
}

static int is_tcc_compiler(const char *cc) {
  const char *base = cc;
  const char *p;
  for (p = cc; '\0' != *p; p++) {
    if ('/' == *p || '\\' == *p) {
      base = p + 1;
    }
  }
  for (p = base; '\0' != *p; p++) {
    if (('t' == p[0] || 'T' == p[0]) && '\0' != p[1] && '\0' != p[2] &&
        ('c' == p[1] || 'C' == p[1]) && ('c' == p[2] || 'C' == p[2])) {
      return TRUE;
    }
  }
  return FALSE;
}

static char *environment_default(const char *name, const char *fallback) {
  const char *value = getenv(name);
  if (NULL == value || '\0' == *value) {
    return duplicate_string(fallback);
  }
  return duplicate_string(value);
}

static void config_init(Config *cfg) {
  const char *env_cflags;
  const char *mode;
  cfg->cc = environment_default("CC", "cc");
  cfg->ar = environment_default("AR", "ar");
  cfg->csflags = environment_default("CSFLAGS", "-shared");
  cfg->arflags = environment_default("ARFLAGS", "-rcs");
  cfg->cc_is_tcc = is_tcc_compiler(cfg->cc);
  buffer_init(&cfg->cflags);
  buffer_append(&cfg->cflags, "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline");
  env_cflags = getenv("CFLAGS");
  if (NULL != env_cflags && '\0' != *env_cflags) {
    buffer_append_char(&cfg->cflags, ' ');
    buffer_append(&cfg->cflags, env_cflags);
  }
  if (!cfg->cc_is_tcc) {
    buffer_append(&cfg->cflags, " -pedantic-errors");
  }
  mode = getenv("MODE");
  if (NULL == mode || '\0' == *mode) {
    mode = "debug";
  }
  if (0 == strcmp(mode, "debug")) {
    buffer_append(&cfg->cflags, " -g -DDEBUG -O0");
  } else if (0 == strcmp(mode, "release")) {
    buffer_append(&cfg->cflags, " -O2");
  }
  cfg->inc = duplicate_string("include");
  cfg->src = duplicate_string("src");
  cfg->src_type = path_join(cfg->src, "type");
  cfg->tst = duplicate_string("tests");
  cfg->lib = duplicate_string("lib");
#if PLATFORM_WINDOWS
  cfg->libshared = path_join(cfg->lib, "lib" PRO ".dll");
  cfg->libstatic = path_join(cfg->lib, "lib" PRO ".lib");
#else
  cfg->libshared = path_join(cfg->lib, "lib" PRO ".so");
  cfg->libstatic = path_join(cfg->lib, "lib" PRO ".a");
#endif
}

static void config_free(Config *cfg) {
  free(cfg->cc);
  free(cfg->ar);
  free(cfg->csflags);
  free(cfg->arflags);
  buffer_free(&cfg->cflags);
  free(cfg->inc);
  free(cfg->src);
  free(cfg->src_type);
  free(cfg->tst);
  free(cfg->lib);
  free(cfg->libshared);
  free(cfg->libstatic);
}

static int make_directory(const char *path) {
#if PLATFORM_WINDOWS
  return _mkdir(path);
#else
  return mkdir(path, 0777);
#endif
}

static int ensure_directory(const char *path) {
  int status;
  errno = 0;
  status = make_directory(path);
  if (0 == status) {
    return 0;
  }
  if (EEXIST == errno) {
    return 0;
  }
  fprintf(stderr, "create directory %s error: %s\n", path, strerror(errno));
  return -1;
}



#if PLATFORM_WINDOWS
static int scan_c_files(const char *directory, StringList *out, int recursive) {
  char *pattern = path_join(directory, "*");
  WIN32_FIND_DATAA data;
  HANDLE handle = FindFirstFileA(pattern, &data);
  free(pattern);
  if (INVALID_HANDLE_VALUE == handle) {
    if (ERROR_FILE_NOT_FOUND == GetLastError()) {
      return 0;
    }
    return -1;
  }
  do {
    char *path;
    if ('.' == data.cFileName[0]) {
      continue;
    }
    path = path_join(directory, data.cFileName);
    if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      if (recursive && scan_c_files(path, out, recursive) != 0) {
        free(path);
        FindClose(handle);
        return -1;
      }
    } else if (has_suffix(data.cFileName, ".c")) {
      list_add(out, path);
    }
    free(path);
  } while (FindNextFileA(handle, &data));
  FindClose(handle);
  list_sort(out);
  return 0;
}
#else
static int scan_c_files(const char *directory, StringList *out, int recursive) {
  DIR *dir = opendir(directory);
  struct dirent *entry;
  if (NULL == dir) {
    return -1;
  }
  while (NULL != (entry = readdir(dir))) {
    char *path;
    struct stat info;
    if ('.' == entry->d_name[0]) {
      continue;
    }
    path = path_join(directory, entry->d_name);
    if (stat(path, &info) != 0) {
      free(path);
      continue;
    }
    if (S_ISDIR(info.st_mode)) {
      if (recursive && scan_c_files(path, out, recursive) != 0) {
        free(path);
        closedir(dir);
        return -1;
      }
    } else if (S_ISREG(info.st_mode) && has_suffix(entry->d_name, ".c")) {
      list_add(out, path);
    }
    free(path);
  }
  closedir(dir);
  list_sort(out);
  return 0;
}
#endif

static void remove_tree(const char *path) {
#if PLATFORM_WINDOWS
  DWORD attributes = GetFileAttributesA(path);
  if (INVALID_FILE_ATTRIBUTES == attributes) {
    return;
  }
  if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
    char *pattern = path_join(path, "*");
    WIN32_FIND_DATAA data;
    HANDLE handle = FindFirstFileA(pattern, &data);
    free(pattern);
    if (INVALID_HANDLE_VALUE != handle) {
      do {
        char *child;
        if (0 == strcmp(data.cFileName, ".") || 0 == strcmp(data.cFileName, "..")) {
          continue;
        }
        child = path_join(path, data.cFileName);
        remove_tree(child);
        free(child);
      } while (FindNextFileA(handle, &data));
      FindClose(handle);
    }
    RemoveDirectoryA(path);
  } else {
    DeleteFileA(path);
  }
#else
  struct stat info;
  if (lstat(path, &info) != 0) {
    return;
  }
  if (S_ISDIR(info.st_mode)) {
    DIR *dir = opendir(path);
    if (NULL != dir) {
      struct dirent *entry;
      while (NULL != (entry = readdir(dir))) {
        char *child;
        if (0 == strcmp(entry->d_name, ".") || 0 == strcmp(entry->d_name, "..")) {
          continue;
        }
        child = path_join(path, entry->d_name);
        remove_tree(child);
        free(child);
      }
      closedir(dir);
    }
    rmdir(path);
  } else {
    remove(path);
  }
#endif
}

static int build_library(const Config *cfg, const StringList *sources) {
  StringList command;
  StringList objects;
  size_t i;
  int ok = TRUE;
  if (0 == sources->count) {
    fprintf(stderr, "no C source files found under %s\n", cfg->src);
    return FALSE;
  }
  if (ensure_directory(cfg->lib) != 0) {
    return FALSE;
  }
  list_init(&objects);
  list_init(&command);
  for (i = 0; i < sources->count; i++) {
    const char *source = sources->items[i];
    char *object = replace_c_suffix(source, 'o');
    char *dependency = replace_c_suffix(source, 'd');
    printf("compile %s to %s\n", source, object);
    list_clear(&command);
    list_add_tokens(&command, cfg->cc);
    list_add_tokens(&command, buffer_cstr(&cfg->cflags));
    list_add_option(&command, "-I", cfg->inc);
    list_add_option(&command, "-I", cfg->src_type);
    list_add(&command, "-c");
    list_add(&command, source);
    list_add(&command, "-o");
    list_add(&command, object);
    list_add(&command, "-MD");
    list_add(&command, "-MF");
    list_add(&command, dependency);
    if (!execute_argv(&command, NULL)) {
      ok = FALSE;
      free(object);
      free(dependency);
      break;
    }
    list_add(&objects, object);
    free(object);
    free(dependency);
  }
  if (TRUE == ok) {
    printf("compile %s\n", cfg->libshared);
    list_clear(&command);
    list_add_tokens(&command, cfg->cc);
    list_add_tokens(&command, cfg->csflags);
    list_add(&command, "-o");
    list_add(&command, cfg->libshared);
    for (i = 0; i < objects.count; i++) {
      list_add(&command, objects.items[i]);
    }
    list_add(&command, "-lm");
    if (!execute_argv(&command, NULL)) {
      ok = FALSE;
    }
  }
  if (TRUE == ok) {
    printf("compile %s\n", cfg->libstatic);
    remove(cfg->libstatic);
    list_clear(&command);
    list_add_tokens(&command, cfg->ar);
    list_add_tokens(&command, cfg->arflags);
    list_add(&command, cfg->libstatic);
    for (i = 0; i < objects.count; i++) {
      list_add(&command, objects.items[i]);
    }
    if (!execute_argv(&command, NULL)) {
      ok = FALSE;
    }
  }
  list_free(&command);
  list_free(&objects);
  return ok;
}

static int build_tests(const Config *cfg, const StringList *tests, StringList *built) {
  StringList command;
  size_t i;
  int ok = TRUE;
  list_init(built);
  list_init(&command);
  for (i = 0; i < tests->count; i++) {
    const char *source = tests->items[i];
    char *target = test_target_path(source);
    printf("compile %s to %s\n", source, target);
    list_clear(&command);
    list_add_tokens(&command, cfg->cc);
    list_add_tokens(&command, buffer_cstr(&cfg->cflags));
    list_add_option(&command, "-I", cfg->inc);
    list_add_option(&command, "-I", cfg->src_type);
    list_add(&command, "-o");
    list_add(&command, target);
    list_add(&command, source);
    if (cfg->cc_is_tcc) {
      list_add(&command, cfg->libstatic);
      list_add(&command, "-lm");
    } else {
      list_add_option(&command, "-L", cfg->lib);
      list_add(&command, "-static");
      list_add(&command, "-l" PRO);
      list_add(&command, "-lm");
    }
    if (execute_argv(&command, NULL)) {
      list_add(built, target);
    } else {
      ok = FALSE;
    }
    free(target);
  }
  list_free(&command);
  return ok;
}

static int run_tests(const Config *cfg, const StringList *built) {
  StringList command;
  size_t i;
  int ok = TRUE;
  (void)cfg;
  list_init(&command);
  for (i = 0; i < built->count; i++) {
    const char *target = built->items[i];
    const char *name = target;
    const char *last_separator = NULL;
    const char *p;
    char *directory;
    char *relative;
    for (p = target; '\0' != *p; p++) {
      if ('/' == *p || '\\' == *p) {
        last_separator = p;
      }
    }
    if (NULL != last_separator) {
      size_t length = (size_t)(last_separator - target);
      name = last_separator + 1;
      if (0 == length) {
        length = 1;
      }
      directory = (char *)malloc(length + 1);
      if (NULL == directory) {
        fprintf(stderr, "out of memory\n");
        exit(1);
      }
      memcpy(directory, target, length);
      directory[length] = '\0';
    } else {
      directory = duplicate_string(".");
    }
    printf("test %s\n", target);
    list_clear(&command);
#if PLATFORM_WINDOWS
    relative = string_concat(".\\", name);
#else
    relative = string_concat("./", name);
#endif
    list_add(&command, relative);
    free(relative);
    if (!execute_argv(&command, directory)) {
      ok = FALSE;
    }
    free(directory);
  }
  list_free(&command);
  return ok;
}

static void clean_files(const Config *cfg) {
  StringList files;
  size_t i;
  list_init(&files);
  if (0 == scan_c_files(cfg->src, &files, TRUE)) {
    for (i = 0; i < files.count; i++) {
      char *object = replace_c_suffix(files.items[i], 'o');
      char *dependency = replace_c_suffix(files.items[i], 'd');
      printf("clean %s\n", object);
      remove(object);
      printf("clean %s\n", dependency);
      remove(dependency);
      free(object);
      free(dependency);
    }
  }
  list_free(&files);
  printf("clean %s\n", cfg->libshared);
  remove(cfg->libshared);
  printf("clean %s\n", cfg->libstatic);
  remove(cfg->libstatic);
  list_init(&files);
  if (0 == scan_c_files(cfg->tst, &files, FALSE)) {
    for (i = 0; i < files.count; i++) {
      char *target = test_target_path(files.items[i]);
      printf("clean %s\n", target);
      remove(target);
      free(target);
    }
  }
  list_free(&files);
}

static void print_help(const char *program) {
  printf("%s <target>\n", program);
  printf("<target>: \n");
  printf("                    compile cgraph\n");
  printf("          all       compile cgraph\n");
  printf("          test      test cgraph\n");
  printf("          clean     clean all the generated files\n");
  printf("          distclean clean all the generated files and directories\n");
  printf("          help      commands to this program\n");
}

/**
 * @brief Entry point of the standalone compile helper script.
 * @return 0 on success, 1 on failure.
 */
int main(int argc, char *argv[]) {
  Config cfg;
  StringList sources;
  const char *target;
  int status = 0;
  config_init(&cfg);
  list_init(&sources);
  target = (argc > 1) ? argv[1] : "all";
  if (0 == strcmp(target, "all")) {
    if (scan_c_files(cfg.src, &sources, TRUE) != 0) {
      fprintf(stderr, "read directory %s error!\n", cfg.src);
      status = 1;
    } else if (!build_library(&cfg, &sources)) {
      status = 1;
    }
  } else if (0 == strcmp(target, "test")) {
    if (scan_c_files(cfg.src, &sources, TRUE) != 0) {
      fprintf(stderr, "read directory %s error!\n", cfg.src);
      status = 1;
    } else if (!build_library(&cfg, &sources)) {
      status = 1;
    } else {
      StringList tests;
      StringList built;
      int ok;
      list_init(&tests);
      if (scan_c_files(cfg.tst, &tests, FALSE) != 0) {
        list_free(&tests);
        list_init(&tests);
      }
      ok = build_tests(&cfg, &tests, &built);
      if (!run_tests(&cfg, &built)) {
        ok = FALSE;
      }
      if (TRUE != ok) {
        status = 1;
      }
      list_free(&built);
      list_free(&tests);
    }
  } else if (0 == strcmp(target, "clean")) {
    clean_files(&cfg);
  } else if (0 == strcmp(target, "distclean")) {
    clean_files(&cfg);
    printf("clean %s\n", cfg.lib);
    remove_tree(cfg.lib);
  } else if (0 == strcmp(target, "help") || 0 == strcmp(target, "--help") ||
             0 == strcmp(target, "-h")) {
    print_help(argv[0]);
  } else {
    printf("%s is an unsupported command\n", target);
    printf("use \"%s help\" to know all supported commands\n", argv[0]);
    status = 1;
  }
  list_free(&sources);
  config_free(&cfg);
  return status;
}
