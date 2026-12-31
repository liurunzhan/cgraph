#!/bin/sh
exec ceylon run "$0" "$@"
!#

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like Platforms
// gets source files iteratively from Directory src

import ceylon.collection {
    ArrayList
}
import ceylon.file {
    parsePath,
    Path,
    Resource,
    ExistingResource,
    Directory,
    File,
    Nil
}
import ceylon.process {
    createProcess
}

String PRO = "cgraph";
String DIR = ".";
String INC = DIR + "/include";
String SRC = DIR + "/src";
String SRC_TYPE = SRC + "/type";
String TST = DIR + "/tests";
String LIB = DIR + "/lib";

value builtTests = ArrayList<String>();

String envOr(String name, String def) {
    if (exists v = process.environmentVariableValue(name)) {
        if (!v.empty) {
            return v;
        }
    }
    return def;
}

Integer runCommand(String exe, {String*} args) {
    return createProcess(exe, args).waitForExit();
}

{String*} discover(String dir) {
    value result = ArrayList<String>();
    if (is Directory d = parsePath(dir).resource) {
        for (ExistingResource child in d.children()) {
            if (is File f = child) {
                if (!f.name.startsWith(".") && f.name.endsWith(".c")) {
                    result.add(dir + "/" + f.name);
                }
            } else if (is Directory sub = child) {
                if (!sub.name.startsWith(".")) {
                    result.addAll(discover(dir + "/" + sub.name));
                }
            }
        }
    }
    return result;
}

Boolean containsString({String*} strings, String value) {
    for (s in strings) {
        if (s == value) {
            return true;
        }
    }
    return false;
}

void deleteIfExists(String path) {
    Resource resource = parsePath(path).resource;
    if (is ExistingResource existing = resource) {
        existing.delete();
    }
}

void removeTree(Path path) {
    Resource resource = path.resource;
    if (is Directory dir = resource) {
        for (ExistingResource child in dir.children()) {
            removeTree(child.path);
        }
        dir.delete();
    } else if (is ExistingResource existing = resource) {
        existing.delete();
    }
}

Boolean buildLibrary() {
    if (is Nil absent = parsePath(LIB).resource) {
        absent.createDirectory(true);
    }
    value objs = ArrayList<String>();
    for (file in cFiles) {
        value base = file.initial(file.size - 2);
        value obj = base + ".o";
        value dep = base + ".d";
        print("compile ``file`` to ``obj``");
        value args = ArrayList<String>();
        args.addAll(cflagWords);
        args.add("-I" + INC);
        args.add("-I" + SRC_TYPE);
        args.add("-c");
        args.add(file);
        args.add("-o");
        args.add(obj);
        args.add("-MD");
        args.add("-MF");
        args.add(dep);
        if (runCommand(CC, args) != 0) {
            return false;
        }
        objs.add(obj);
    }
    print("compile ``LIBSHARED``");
    value linkArgs = ArrayList<String>();
    linkArgs.addAll(csflagWords);
    linkArgs.add("-o");
    linkArgs.add(LIBSHARED);
    linkArgs.addAll(objs);
    linkArgs.add("-lm");
    if (runCommand(CC, linkArgs) != 0) {
        return false;
    }
    print("compile ``LIBSTATIC``");
    if (is ExistingResource oldStatic = parsePath(LIBSTATIC).resource) {
        oldStatic.delete();
    }
    value arArgs = ArrayList<String>();
    arArgs.addAll(arflagWords);
    arArgs.add(LIBSTATIC);
    arArgs.addAll(objs);
    if (runCommand(AR, arArgs) != 0) {
        return false;
    }
    return true;
}

Boolean buildTests() {
    variable value ok = true;
    for (file in tstFiles) {
        value target = file.initial(file.size - 2);
        print("compile ``file`` to ``target``");
        value args = ArrayList<String>();
        args.addAll(cflagWords);
        args.add("-I" + INC);
        args.add("-I" + SRC_TYPE);
        args.add("-o");
        args.add(target);
        args.add(file);
        if (CC.contains("tcc")) {
            args.add(LIBSTATIC);
        } else {
            args.add("-L" + LIB);
            args.add("-static");
            args.add("-l" + PRO);
        }
        args.add("-lm");
        if (runCommand(CC, args) == 0) {
            builtTests.add(target);
        } else {
            ok = false;
        }
    }
    return ok;
}

Boolean runTests() {
    variable value ok = true;
    value testsPath = parsePath(TST);
    for (file in tstFiles) {
        value target = file.initial(file.size - 2);
        if (containsString(builtTests, target)) {
            value name = target.removeInitial(TST + "/");
            print("test ``target``");
            if (createProcess("./" + name, {}, testsPath).waitForExit() != 0) {
                ok = false;
            }
        }
    }
    return ok;
}

void cleanFiles() {
    for (file in cFiles) {
        value base = file.initial(file.size - 2);
        value obj = base + ".o";
        value dep = base + ".d";
        print("clean ``obj``");
        deleteIfExists(obj);
        print("clean ``dep``");
        deleteIfExists(dep);
    }
    print("clean ``LIBSHARED``");
    deleteIfExists(LIBSHARED);
    print("clean ``LIBSTATIC``");
    deleteIfExists(LIBSTATIC);
    for (file in tstFiles) {
        value target = file.initial(file.size - 2);
        print("clean ``target``");
        deleteIfExists(target);
    }
}

void printHelp(String prog) {
    print(prog + " <target>");
    print("<target>: ");
    print("                    compile cgraph");
    print("          all       compile cgraph");
    print("          test      test cgraph");
    print("          clean     clean all the generated files");
    print("          distclean clean all the generated files and directories");
    print("          help      commands to this program");
}

String LIBSHARED = LIB + "/lib" + PRO + ".so";
String LIBSTATIC = LIB + "/lib" + PRO + ".a";
String CC = envOr("CC", "cc");
String AR = envOr("AR", "ar");
String MODE = envOr("MODE", "debug");
String extra = envOr("CFLAGS", "");
String CFLAGS =
    "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
    + (if (extra.empty) then "" else " " + extra)
    + (if (CC.contains("tcc")) then "" else " -pedantic-errors")
    + (if (MODE == "debug") then " -g -DDEBUG -O0"
       else if (MODE == "release") then " -O2"
       else "");
String CSFLAGS = envOr("CSFLAGS", "-shared");
String ARFLAGS = envOr("ARFLAGS", "-rcs");
value cflagWords = CFLAGS.split();
value csflagWords = CSFLAGS.split();
value arflagWords = ARFLAGS.split();
value cFiles = discover(SRC);
value tstFiles = discover(TST);

shared void run() {
    String target = if (exists first = process.arguments[0]) then first else "all";
    if (target == "all") {
        if (!buildLibrary()) {
            process.exit(1);
        }
    } else if (target == "test") {
        if (!buildLibrary()) {
            process.exit(1);
        }
        value testsOk = buildTests();
        value runOk = runTests();
        if (!testsOk || !runOk) {
            process.exit(1);
        }
    } else if (target == "clean") {
        cleanFiles();
    } else if (target == "distclean") {
        cleanFiles();
        print("clean ``LIB``");
        removeTree(parsePath(LIB));
    } else if (target == "help" || target == "--help" || target == "-h") {
        printHelp("compile.ceylon");
    } else {
        print(target + " is an unsupported command");
        print("use \"compile.ceylon help\" to know all supported commands");
        process.exit(1);
    }
}
