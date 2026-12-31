///!/usr/bin/env -S zig run

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

const std = @import("std");
const builtin = @import("builtin");
const Allocator = std.mem.Allocator;

const PRO = "cgraph";
const INC = "include";
const SRC = "src";
const SRC_TYPE = "src/type";
const TST = "tests";
const LIB = "lib";
const INC_FLAG = "-I" ++ INC;
const SRC_TYPE_FLAG = "-I" ++ SRC_TYPE;
const TST_LIB_FLAG = "-L" ++ LIB;
const TST_LINK_FLAG = "-l" ++ PRO;

const is_windows = builtin.os.tag == .windows;
const LIBSHARED = if (is_windows) "lib/libcgraph.dll" else "lib/libcgraph.so";
const LIBSTATIC = if (is_windows) "lib/libcgraph.lib" else "lib/libcgraph.a";

const Config = struct {
  cc: []const u8,
  ar: []const u8,
  cflags: []const []const u8,
  csflags: []const []const u8,
  arflags: []const []const u8,
  is_tcc: bool,

  fn create(init: std.process.Init, arena: Allocator) !Config {
    const cc = envOr(init, "CC", "cc");
    const ar = envOr(init, "AR", "ar");
    const mode = envOr(init, "MODE", "debug");
    const tcc = isTcc(cc);
    var flags: std.ArrayList(u8) = .empty;
    try flags.appendSlice(arena, "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline");
    const extra = envOr(init, "CFLAGS", "");
    if (extra.len > 0) {
      try flags.appendSlice(arena, " ");
      try flags.appendSlice(arena, extra);
    }
    if (!tcc) {
      try flags.appendSlice(arena, " -pedantic-errors");
    }
    if (std.mem.eql(u8, mode, "debug")) {
      try flags.appendSlice(arena, " -g -DDEBUG -O0");
    } else if (std.mem.eql(u8, mode, "release")) {
      try flags.appendSlice(arena, " -O2");
    }
    return Config{
      .cc = cc,
      .ar = ar,
      .cflags = try splitFlags(arena, flags.items),
      .csflags = try splitFlags(arena, envOr(init, "CSFLAGS", "-shared")),
      .arflags = try splitFlags(arena, envOr(init, "ARFLAGS", "-rcs")),
      .is_tcc = tcc,
    };
  }
};

fn envOr(init: std.process.Init, name: []const u8, default: []const u8) []const u8 {
  if (init.environ_map.get(name)) |value| {
    if (value.len > 0) return value;
  }
  return default;
}

fn baseName(path: []const u8) []const u8 {
  var start: usize = 0;
  for (path, 0..) |c, i| {
    if (c == '/' or c == '\\') start = i + 1;
  }
  return path[start..];
}

fn containsIgnoreCase(haystack: []const u8, needle: []const u8) bool {
  if (needle.len == 0) return true;
  if (haystack.len < needle.len) return false;
  var i: usize = 0;
  while (i + needle.len <= haystack.len) : (i += 1) {
    if (std.ascii.eqlIgnoreCase(haystack[i .. i + needle.len], needle)) return true;
  }
  return false;
}

fn isTcc(cc: []const u8) bool {
  return containsIgnoreCase(baseName(cc), "tcc");
}

fn splitFlags(arena: Allocator, flags: []const u8) ![]const []const u8 {
  var list: std.ArrayList([]const u8) = .empty;
  var tokens = std.mem.tokenizeAny(u8, flags, " \t\r\n");
  while (tokens.next()) |token| {
    try list.append(arena, token);
  }
  return list.items;
}

fn print(io: std.Io, comptime format: []const u8, args: anytype) void {
  var buffer: [4096]u8 = undefined;
  const message = std.fmt.bufPrint(&buffer, format, args) catch return;
  std.Io.File.stdout().writeStreamingAll(io, message) catch {};
}

fn appendStrings(alloc: Allocator, list: *std.ArrayList([]const u8), items: []const []const u8) !void {
  for (items) |item| {
    try list.append(alloc, item);
  }
}

fn runCommand(init: std.process.Init, argv: []const []const u8, cwd: std.process.Child.Cwd) bool {
  var child = std.process.spawn(init.io, .{
    .argv = argv,
    .cwd = cwd,
    .stdin = .inherit,
    .stdout = .inherit,
    .stderr = .inherit,
  }) catch |err| {
    std.debug.print("failed to run {s}: {}\n", .{ argv[0], err });
    return false;
  };
  const term = child.wait(init.io) catch |err| {
    std.debug.print("failed to wait for {s}: {}\n", .{ argv[0], err });
    return false;
  };
  return term.success();
}

fn strLess(_: void, a: []const u8, b: []const u8) bool {
  return std.mem.lessThan(u8, a, b);
}

fn collectCFromDir(alloc: Allocator, io: std.Io, dir: std.Io.Dir, prefix: []const u8, files: *std.ArrayList([]const u8)) !void {
  var it = dir.iterate();
  while (try it.next(io)) |entry| {
    if (entry.name.len == 0 or entry.name[0] == '.') continue;
    if (entry.kind == .directory) {
      {
        var sub = try dir.openDir(io, entry.name, .{ .iterate = true });
        defer sub.close(io);
        const child = try std.fmt.allocPrint(alloc, "{s}/{s}", .{ prefix, entry.name });
        try collectCFromDir(alloc, io, sub, child, files);
      }
    } else if (entry.kind == .file) {
      if (std.mem.endsWith(u8, entry.name, ".c")) {
        const full = try std.fmt.allocPrint(alloc, "{s}/{s}", .{ prefix, entry.name });
        try files.append(alloc, full);
      }
    }
  }
}

fn findC(alloc: Allocator, io: std.Io, root: []const u8) ![]const []const u8 {
  var files: std.ArrayList([]const u8) = .empty;
  var dir = try std.Io.Dir.cwd().openDir(io, root, .{ .iterate = true });
  defer dir.close(io);
  try collectCFromDir(alloc, io, dir, root, &files);
  std.mem.sort([]const u8, files.items, {}, strLess);
  return files.items;
}

fn testTarget(alloc: Allocator, file: []const u8) ![]const u8 {
  const stem = file[0 .. file.len - 2];
  if (is_windows) {
    return std.fmt.allocPrint(alloc, "{s}.exe", .{stem});
  }
  return stem;
}

fn buildLibrary(init: std.process.Init, arena: Allocator, cfg: *const Config) !bool {
  std.Io.Dir.cwd().createDirPath(init.io, LIB) catch |err| {
    std.debug.print("failed to create {s}: {}\n", .{ LIB, err });
    return false;
  };
  const files = try findC(arena, init.io, SRC);
  var objects: std.ArrayList([]const u8) = .empty;
  for (files) |file| {
    const stem = file[0 .. file.len - 2];
    const obj = try std.fmt.allocPrint(arena, "{s}.o", .{stem});
    const dep = try std.fmt.allocPrint(arena, "{s}.d", .{stem});
    print(init.io, "compile {s} to {s}\n", .{ file, obj });
    var argv: std.ArrayList([]const u8) = .empty;
    try argv.append(arena, cfg.cc);
    try appendStrings(arena, &argv, cfg.cflags);
    try argv.append(arena, INC_FLAG);
    try argv.append(arena, SRC_TYPE_FLAG);
    try argv.append(arena, "-c");
    try argv.append(arena, file);
    try argv.append(arena, "-o");
    try argv.append(arena, obj);
    try argv.append(arena, "-MD");
    try argv.append(arena, "-MF");
    try argv.append(arena, dep);
    if (!runCommand(init, argv.items, .inherit)) return false;
    try objects.append(arena, obj);
  }
  print(init.io, "compile {s}\n", .{LIBSHARED});
  var shared_argv: std.ArrayList([]const u8) = .empty;
  try shared_argv.append(arena, cfg.cc);
  try appendStrings(arena, &shared_argv, cfg.csflags);
  try shared_argv.append(arena, "-o");
  try shared_argv.append(arena, LIBSHARED);
  try appendStrings(arena, &shared_argv, objects.items);
  try shared_argv.append(arena, "-lm");
  if (!runCommand(init, shared_argv.items, .inherit)) return false;
  print(init.io, "compile {s}\n", .{LIBSTATIC});
  std.Io.Dir.cwd().deleteFile(init.io, LIBSTATIC) catch {};
  var static_argv: std.ArrayList([]const u8) = .empty;
  try static_argv.append(arena, cfg.ar);
  try appendStrings(arena, &static_argv, cfg.arflags);
  try static_argv.append(arena, LIBSTATIC);
  try appendStrings(arena, &static_argv, objects.items);
  return runCommand(init, static_argv.items, .inherit);
}

fn runTests(init: std.process.Init, arena: Allocator, cfg: *const Config) !bool {
  const files = try findC(arena, init.io, TST);
  var failed = false;
  var compiled: std.ArrayList([]const u8) = .empty;
  for (files) |file| {
    const target = try testTarget(arena, file);
    print(init.io, "compile {s} to {s}\n", .{ file, target });
    var argv: std.ArrayList([]const u8) = .empty;
    try argv.append(arena, cfg.cc);
    try appendStrings(arena, &argv, cfg.cflags);
    try argv.append(arena, INC_FLAG);
    try argv.append(arena, SRC_TYPE_FLAG);
    try argv.append(arena, "-o");
    try argv.append(arena, target);
    try argv.append(arena, file);
    if (cfg.is_tcc) {
      try argv.append(arena, LIBSTATIC);
    } else {
      try argv.append(arena, TST_LIB_FLAG);
      try argv.append(arena, "-static");
      try argv.append(arena, TST_LINK_FLAG);
    }
    try argv.append(arena, "-lm");
    if (runCommand(init, argv.items, .inherit)) {
      try compiled.append(arena, target);
    } else {
      failed = true;
    }
  }
  for (compiled.items) |target| {
    print(init.io, "test {s}\n", .{target});
    const name = baseName(target);
    const command = if (is_windows) name else try std.fmt.allocPrint(arena, "./{s}", .{name});
    const run_argv = [_][]const u8{command};
    if (!runCommand(init, &run_argv, .{ .path = TST })) failed = true;
  }
  return !failed;
}

fn cleanFiles(init: std.process.Init, arena: Allocator) !void {
  const files = try findC(arena, init.io, SRC);
  for (files) |file| {
    const stem = file[0 .. file.len - 2];
    const obj = try std.fmt.allocPrint(arena, "{s}.o", .{stem});
    const dep = try std.fmt.allocPrint(arena, "{s}.d", .{stem});
    print(init.io, "clean {s}\n", .{obj});
    std.Io.Dir.cwd().deleteFile(init.io, obj) catch {};
    print(init.io, "clean {s}\n", .{dep});
    std.Io.Dir.cwd().deleteFile(init.io, dep) catch {};
  }
  print(init.io, "clean {s}\n", .{LIBSHARED});
  std.Io.Dir.cwd().deleteFile(init.io, LIBSHARED) catch {};
  print(init.io, "clean {s}\n", .{LIBSTATIC});
  std.Io.Dir.cwd().deleteFile(init.io, LIBSTATIC) catch {};
  const test_files = try findC(arena, init.io, TST);
  for (test_files) |file| {
    const target = try testTarget(arena, file);
    print(init.io, "clean {s}\n", .{target});
    std.Io.Dir.cwd().deleteFile(init.io, target) catch {};
  }
}

fn distclean(init: std.process.Init, arena: Allocator) !void {
  try cleanFiles(init, arena);
  print(init.io, "clean {s}\n", .{LIB});
  std.Io.Dir.cwd().deleteTree(init.io, LIB) catch {};
}

fn printHelp(io: std.Io, program: []const u8) void {
  print(io, "{s} <target>\n", .{program});
  print(io, "<target>: \n", .{});
  print(io, "                    compile cgraph\n", .{});
  print(io, "          all       compile cgraph\n", .{});
  print(io, "          test      test cgraph\n", .{});
  print(io, "          clean     clean all the generated files\n", .{});
  print(io, "          distclean clean all the generated files and directories\n", .{});
  print(io, "          help      commands to this program\n", .{});
}

pub fn main(init: std.process.Init) !void {
  const arena = init.arena.allocator();
  const args = try init.minimal.args.toSlice(arena);
  const program: []const u8 = if (args.len > 0) args[0] else "compile.zig";
  const target: []const u8 = if (args.len > 1) args[1] else "all";
  if (std.mem.eql(u8, target, "all")) {
    const cfg = try Config.create(init, arena);
    if (!try buildLibrary(init, arena, &cfg)) std.process.exit(1);
  } else if (std.mem.eql(u8, target, "test")) {
    const cfg = try Config.create(init, arena);
    if (!try buildLibrary(init, arena, &cfg)) std.process.exit(1);
    if (!try runTests(init, arena, &cfg)) std.process.exit(1);
  } else if (std.mem.eql(u8, target, "clean")) {
    try cleanFiles(init, arena);
  } else if (std.mem.eql(u8, target, "distclean")) {
    try distclean(init, arena);
  } else if (std.mem.eql(u8, target, "help") or std.mem.eql(u8, target, "--help") or std.mem.eql(u8, target, "-h")) {
    printHelp(init.io, program);
  } else {
    print(init.io, "{s} is an unsupported command\n", .{target});
    print(init.io, "use \"{s} help\" to know all supported commands\n", .{program});
    std.process.exit(1);
  }
}
