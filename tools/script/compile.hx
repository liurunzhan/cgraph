#!/usr/bin/env haxe

class compile {
	static var PRO:String = "cgraph";
	static var DIR:String = ".";
	static var INC:String = haxe.io.Path.join([DIR, "include"]);
	static var SRC:String = haxe.io.Path.join([DIR, "src"]);
	static var SRC_TYPE:String = haxe.io.Path.join([SRC, "type"]);
	static var TST:String = haxe.io.Path.join([DIR, "tests"]);
	static var LIB:String = haxe.io.Path.join([DIR, "lib"]);
	static var LIBSHARED:String;
	static var LIBSTATIC:String;
	static var CC:String;
	static var AR:String;
	static var CFLAGS:String;
	static var CSFLAGS:String;
	static var ARFLAGS:String;
	static var cfiles:Array<String>;
	static var tstfiles:Array<String>;
	static var built:Array<String>;

	static function envOr(name:String, def:String):String {
		var v = Sys.getEnv(name);
		if (v == null || v.length == 0) return def;
		return v;
	}

	static function splitFlags(s:String):Array<String> {
		var t = s.split("\t").join(" ");
		return t.split(" ").filter(function(p) return p.length > 0);
	}

	static function discover(dir:String):Array<String> {
		var result:Array<String> = [];
		if (!sys.FileSystem.exists(dir) || !sys.FileSystem.isDirectory(dir)) return result;
		var entries = sys.FileSystem.readDirectory(dir);
		for (name in entries) {
			if (name.length == 0 || name.charAt(0) == ".") continue;
			var path = haxe.io.Path.join([dir, name]);
			if (sys.FileSystem.isDirectory(path)) {
				for (f in discover(path)) result.push(f);
			} else if (name.length > 2 && StringTools.endsWith(name, ".c")) {
				result.push(path);
			}
		}
		result.sort(function(a, b) return Reflect.compare(a, b));
		return result;
	}

	static function run(exe:String, args:Array<String>):Int {
		try {
			return Sys.command(exe, args);
		} catch (e:Dynamic) {
			Sys.println("error: " + Std.string(e));
			return 1;
		}
	}

	static function buildLibrary():Bool {
		if (!sys.FileSystem.exists(LIB)) sys.FileSystem.createDirectory(LIB);
		var objs:Array<String> = [];
		var flags = splitFlags(CFLAGS);
		for (file in cfiles) {
			var base = file.substr(0, file.length - 2);
			var obj = base + ".o";
			var dep = base + ".d";
			Sys.println("compile " + file + " to " + obj);
			var args = flags.concat(["-I" + INC, "-I" + SRC_TYPE, "-c", file, "-o", obj, "-MD", "-MF", dep]);
			if (run(CC, args) != 0) return false;
			objs.push(obj);
		}
		Sys.println("compile " + LIBSHARED);
		var args = splitFlags(CSFLAGS).concat(["-o", LIBSHARED]).concat(objs).concat(["-lm"]);
		if (run(CC, args) != 0) return false;
		Sys.println("compile " + LIBSTATIC);
		if (sys.FileSystem.exists(LIBSTATIC)) sys.FileSystem.deleteFile(LIBSTATIC);
		var arArgs = splitFlags(ARFLAGS).concat([LIBSTATIC]).concat(objs);
		if (run(AR, arArgs) != 0) return false;
		return true;
	}

	static function buildTests():Bool {
		built = [];
		var ok = true;
		var flags = splitFlags(CFLAGS);
		for (file in tstfiles) {
			var target = file.substr(0, file.length - 2);
			Sys.println("compile " + file + " to " + target);
			var args = flags.concat(["-I" + INC, "-I" + SRC_TYPE, "-o", target, file]);
			if (CC.indexOf("tcc") >= 0) {
				args.push(LIBSTATIC);
			} else {
				args.push("-L" + LIB);
				args.push("-static");
				args.push("-l" + PRO);
			}
			args.push("-lm");
			if (run(CC, args) == 0) {
				built.push(target);
			} else {
				ok = false;
			}
		}
		return ok;
	}

	static function runTests():Bool {
		var ok = true;
		var oldCwd = Sys.getCwd();
		for (file in tstfiles) {
			var target = file.substr(0, file.length - 2);
			if (built.indexOf(target) < 0) continue;
			var name = haxe.io.Path.withoutDirectory(target);
			Sys.println("test " + target);
			try {
				Sys.setCwd(TST);
				var executable = Sys.systemName() == "Windows" ? name : "./" + name;
				var code = Sys.command(executable);
				if (code != 0) ok = false;
			} catch (e:Dynamic) {
				Sys.println("error: " + Std.string(e));
				ok = false;
			}
			Sys.setCwd(oldCwd);
		}
		return ok;
	}

	static function removeTree(path:String):Void {
		if (!sys.FileSystem.exists(path)) return;
		if (sys.FileSystem.isDirectory(path)) {
			var entries = sys.FileSystem.readDirectory(path);
			for (name in entries) removeTree(haxe.io.Path.join([path, name]));
			sys.FileSystem.deleteDirectory(path);
		} else {
			sys.FileSystem.deleteFile(path);
		}
	}

	static function removeFile(path:String):Void {
		if (!sys.FileSystem.exists(path)) return;
		if (sys.FileSystem.isDirectory(path)) {
			removeTree(path);
		} else {
			sys.FileSystem.deleteFile(path);
		}
	}

	static function cleanFiles():Void {
		for (file in cfiles) {
			var base = file.substr(0, file.length - 2);
			for (ext in [".o", ".d"]) {
				var p = base + ext;
				Sys.println("clean " + p);
				removeFile(p);
			}
		}
		Sys.println("clean " + LIBSHARED);
		removeFile(LIBSHARED);
		Sys.println("clean " + LIBSTATIC);
		removeFile(LIBSTATIC);
		for (file in tstfiles) {
			var target = file.substr(0, file.length - 2);
			Sys.println("clean " + target);
			removeFile(target);
		}
	}

	static function printHelp(prog:String):Void {
		Sys.println(prog + " <target>");
		Sys.println("<target>: ");
		Sys.println("                    compile cgraph");
		Sys.println("          all       compile cgraph");
		Sys.println("          test      test cgraph");
		Sys.println("          clean     clean all the generated files");
		Sys.println("          distclean clean all the generated files and directories");
		Sys.println("          help      commands to this program");
	}

	static function init():Void {
		CC = envOr("CC", "cc");
		AR = envOr("AR", "ar");
		var mode = envOr("MODE", "debug");
		var extra = envOr("CFLAGS", "");
		CFLAGS = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline";
		if (extra.length > 0) CFLAGS += " " + extra;
		if (CC.indexOf("tcc") < 0) CFLAGS += " -pedantic-errors";
		if (mode == "debug") CFLAGS += " -g -DDEBUG -O0";
		else if (mode == "release") CFLAGS += " -O2";
		CSFLAGS = envOr("CSFLAGS", "-shared");
		ARFLAGS = envOr("ARFLAGS", "-rcs");
		LIBSHARED = haxe.io.Path.join([LIB, "lib" + PRO + ".so"]);
		LIBSTATIC = haxe.io.Path.join([LIB, "lib" + PRO + ".a"]);
		cfiles = discover(SRC);
		tstfiles = discover(TST);
	}

	static public function main():Void {
		init();
		var args = Sys.args();
		var target = args.length > 0 ? args[0] : "all";
		var prog = "compile.hx";
		if (target == "all") {
			if (!buildLibrary()) Sys.exit(1);
		} else if (target == "test") {
			if (!buildLibrary()) Sys.exit(1);
			var testsOk = buildTests();
			var runOk = runTests();
			if (!testsOk || !runOk) Sys.exit(1);
		} else if (target == "clean") {
			cleanFiles();
		} else if (target == "distclean") {
			cleanFiles();
			Sys.println("clean " + LIB);
			removeTree(LIB);
		} else if (target == "help" || target == "--help" || target == "-h") {
			printHelp(prog);
		} else {
			Sys.println(target + " is an unsupported command");
			Sys.println("use \"" + prog + " help\" to know all supported commands");
			Sys.exit(1);
		}
	}
}
