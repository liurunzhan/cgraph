#!/usr/bin/env rustx

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

use std::env;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{exit, Command};

const PRO: &str = "cgraph";
const INC: &str = "include";
const SRC: &str = "src";
const SRC_TYPE: &str = "src/type";
const TST: &str = "tests";
const LIB: &str = "lib";

fn env_or(name: &str, default: &str) -> String {
  match env::var(name) {
    Ok(value) => {
      if value.is_empty() { default.to_string() } else { value }
    }
    Err(_) => default.to_string(),
  }
}

fn split_flags(flags: &str) -> Vec<String> {
  flags.split_whitespace().map(String::from).collect()
}

fn is_tcc(cc: &str) -> bool {
  let base = Path::new(cc)
    .file_name()
    .and_then(|name| name.to_str())
    .unwrap_or(cc)
    .to_lowercase();
  base.contains("tcc")
}

fn discover_c(dir: &Path, files: &mut Vec<PathBuf>) -> std::io::Result<()> {
  let mut entries: Vec<PathBuf> = Vec::new();
  for entry in fs::read_dir(dir)? {
    entries.push(entry?.path());
  }
  entries.sort();
  for path in entries {
    let name = match path.file_name().and_then(|name| name.to_str()) {
      Some(name) => name.to_string(),
      None => continue,
    };
    if name.starts_with('.') {
      continue;
    }
    if path.is_dir() {
      discover_c(&path, files)?;
    } else if path.is_file() && name.ends_with(".c") {
      files.push(path);
    }
  }
  Ok(())
}

fn find_c(dir: &Path) -> Vec<PathBuf> {
  let mut files = Vec::new();
  if let Err(err) = discover_c(dir, &mut files) {
    eprintln!("failed to read {}: {}", dir.display(), err);
    exit(1);
  }
  files.sort();
  files
}

fn run(program: &str, args: &[String], dir: Option<&Path>) -> bool {
  let mut command = Command::new(program);
  command.args(args);
  if let Some(path) = dir {
    command.current_dir(path);
  }
  match command.status() {
    Ok(status) => status.success(),
    Err(err) => {
      eprintln!("failed to run {}: {}", program, err);
      false
    }
  }
}

struct Config {
  cc: String,
  ar: String,
  cflags: Vec<String>,
  csflags: Vec<String>,
  arflags: Vec<String>,
  is_tcc: bool,
  lib_shared: PathBuf,
  lib_static: PathBuf,
  test_ext: &'static str,
}

impl Config {
  fn new() -> Config {
    let cc = env_or("CC", "cc");
    let ar = env_or("AR", "ar");
    let mode = env_or("MODE", "debug");
    let csflags = split_flags(&env_or("CSFLAGS", "-shared"));
    let arflags = split_flags(&env_or("ARFLAGS", "-rcs"));
    let mut flags = String::from("-std=c99 -Wall -pedantic -fPIC -fgnu89-inline");
    let extra = env_or("CFLAGS", "");
    if !extra.is_empty() {
      flags.push(' ');
      flags.push_str(&extra);
    }
    let tcc = is_tcc(&cc);
    if !tcc {
      flags.push_str(" -pedantic-errors");
    }
    if mode == "debug" {
      flags.push_str(" -g -DDEBUG -O0");
    } else if mode == "release" {
      flags.push_str(" -O2");
    }
    let (lib_shared, lib_static, test_ext) = if cfg!(windows) {
      (
        Path::new(LIB).join(format!("lib{}.dll", PRO)),
        Path::new(LIB).join(format!("lib{}.lib", PRO)),
        ".exe",
      )
    } else {
      (
        Path::new(LIB).join(format!("lib{}.so", PRO)),
        Path::new(LIB).join(format!("lib{}.a", PRO)),
        "",
      )
    };
    Config {
      cc: cc,
      ar: ar,
      cflags: split_flags(&flags),
      csflags: csflags,
      arflags: arflags,
      is_tcc: tcc,
      lib_shared: lib_shared,
      lib_static: lib_static,
      test_ext: test_ext,
    }
  }

  fn build_library(&self) -> bool {
    if let Err(err) = fs::create_dir_all(LIB) {
      eprintln!("failed to create {}: {}", LIB, err);
      return false;
    }
    let mut objects: Vec<String> = Vec::new();
    for file in find_c(Path::new(SRC)) {
      let obj = file.with_extension("o");
      let dep = file.with_extension("d");
      println!("compile {} to {}", file.display(), obj.display());
      let mut args = self.cflags.clone();
      args.extend([
        format!("-I{}", INC),
        format!("-I{}", SRC_TYPE),
        "-c".to_string(),
        file.display().to_string(),
        "-o".to_string(),
        obj.display().to_string(),
        "-MD".to_string(),
        "-MF".to_string(),
        dep.display().to_string(),
      ]);
      if !run(&self.cc, &args, None) {
        return false;
      }
      objects.push(obj.display().to_string());
    }
    println!("compile {}", self.lib_shared.display());
    let mut args = self.csflags.clone();
    args.extend(["-o".to_string(), self.lib_shared.display().to_string()]);
    args.extend(objects.clone());
    args.push("-lm".to_string());
    if !run(&self.cc, &args, None) {
      return false;
    }
    println!("compile {}", self.lib_static.display());
    if self.lib_static.exists() {
      if let Err(err) = fs::remove_file(&self.lib_static) {
        eprintln!("failed to remove {}: {}", self.lib_static.display(), err);
        return false;
      }
    }
    let mut args = self.arflags.clone();
    args.push(self.lib_static.display().to_string());
    args.extend(objects);
    run(&self.ar, &args, None)
  }

  fn test_target(&self, file: &Path) -> PathBuf {
    if self.test_ext.is_empty() {
      file.with_extension("")
    } else {
      file.with_extension(&self.test_ext[1..])
    }
  }

  fn run_tests(&self) -> bool {
    let test_files = find_c(Path::new(TST));
    let mut failed = false;
    let mut compiled: Vec<PathBuf> = Vec::new();
    for file in &test_files {
      let target = self.test_target(file);
      println!("compile {} to {}", file.display(), target.display());
      let mut args = self.cflags.clone();
      args.extend([
        format!("-I{}", INC),
        format!("-I{}", SRC_TYPE),
        "-o".to_string(),
        target.display().to_string(),
        file.display().to_string(),
      ]);
      if self.is_tcc {
        args.push(self.lib_static.display().to_string());
      } else {
        args.extend([
          format!("-L{}", LIB),
          "-static".to_string(),
          format!("-l{}", PRO),
        ]);
      }
      args.push("-lm".to_string());
      if run(&self.cc, &args, None) {
        compiled.push(target);
      } else {
        failed = true;
      }
    }
    for target in &compiled {
      println!("test {}", target.display());
      let executable = env::current_dir()
        .map(|dir| dir.join(target))
        .unwrap_or_else(|_| target.clone());
      let directory = target.parent().unwrap_or_else(|| Path::new("."));
      if !run(executable.to_str().unwrap_or(""), &[], Some(directory)) {
        failed = true;
      }
    }
    !failed
  }

  fn clean_files(&self) {
    for file in find_c(Path::new(SRC)) {
      let obj = file.with_extension("o");
      let dep = file.with_extension("d");
      println!("clean {}", obj.display());
      if obj.exists() {
        let _ = fs::remove_file(&obj);
      }
      println!("clean {}", dep.display());
      if dep.exists() {
        let _ = fs::remove_file(&dep);
      }
    }
    println!("clean {}", self.lib_shared.display());
    if self.lib_shared.exists() {
      let _ = fs::remove_file(&self.lib_shared);
    }
    println!("clean {}", self.lib_static.display());
    if self.lib_static.exists() {
      let _ = fs::remove_file(&self.lib_static);
    }
    for file in find_c(Path::new(TST)) {
      let target = self.test_target(&file);
      println!("clean {}", target.display());
      if target.exists() {
        let _ = fs::remove_file(&target);
      }
    }
  }

  fn distclean(&self) {
    self.clean_files();
    println!("clean {}", LIB);
    if Path::new(LIB).exists() {
      if let Err(err) = fs::remove_dir_all(LIB) {
        eprintln!("failed to remove {}: {}", LIB, err);
      }
    }
  }
}

fn print_help(program: &str) {
  println!("{} <target>", program);
  println!("<target>: ");
  println!("                    compile cgraph");
  println!("          all       compile cgraph");
  println!("          test      test cgraph");
  println!("          clean     clean all the generated files");
  println!("          distclean clean all the generated files and directories");
  println!("          help      commands to this program");
}

fn main() {
  let config = Config::new();
  let args: Vec<String> = env::args().collect();
  let program = args.get(0).map(|arg| arg.as_str()).unwrap_or("compile.rs");
  let target = args.get(1).map(|arg| arg.as_str()).unwrap_or("all");
  let status = match target {
    "all" => {
      if config.build_library() { 0 } else { 1 }
    }
    "test" => {
      if config.build_library() && config.run_tests() { 0 } else { 1 }
    }
    "clean" => {
      config.clean_files();
      0
    }
    "distclean" => {
      config.distclean();
      0
    }
    "help" | "--help" | "-h" => {
      print_help(program);
      0
    }
    _ => {
      println!("{} is an unsupported command", target);
      println!("use \"{} help\" to know all supported commands", program);
      1
    }
  };
  if status != 0 {
    exit(status);
  }
}
