// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src
// Run from the repository root with: java --source 11 compile.java <target>

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Compile {
  // project
  private static final String PRO = "cgraph";

  // directory tree
  private static final String DIR = ".";
  private static final String INC = DIR + File.separator + "include";
  private static final String SRC = DIR + File.separator + "src";
  private static final String SRC_TYPE = SRC + File.separator + "type";
  private static final String TST = DIR + File.separator + "tests";
  private static final String LIB = DIR + File.separator + "lib";

  // compiler configuration
  private static String CC;
  private static String CFLAGS;
  private static String CSFLAGS;
  private static String AR;
  private static String ARFLAGS;

  // target files
  private static String LIBSHARED;
  private static String LIBSTATIC;
  private static String TSTSUFFIX;

  // source files
  private static List<File> CFILES;
  private static List<File> TSTFILES;

  private static String getenv(String name, String fallback) {
    String value = System.getenv(name);
    return (value == null || value.isEmpty()) ? fallback : value;
  }

  private static List<String> splitArgs(String text) {
    List<String> result = new ArrayList<String>();
    if (text == null) {
      return result;
    }
    String trimmed = text.trim();
    if (trimmed.isEmpty()) {
      return result;
    }
    for (String part : trimmed.split("\\s+")) {
      if (!part.isEmpty()) {
        result.add(part);
      }
    }
    return result;
  }

  private static void collectFiles(File dir, String suffix, List<File> found) {
    File[] items = dir.listFiles();
    if (items == null) {
      return;
    }
    Arrays.sort(items, (a, b) -> a.getName().compareTo(b.getName()));
    for (File item : items) {
      String name = item.getName();
      if (name.startsWith(".")) {
        continue;
      }
      if (item.isDirectory()) {
        collectFiles(item, suffix, found);
      } else if (item.isFile() && name.endsWith(suffix)) {
        found.add(item);
      }
    }
  }

  private static List<File> findFiles(String root, String suffix) {
    List<File> found = new ArrayList<File>();
    collectFiles(new File(root), suffix, found);
    found.sort((a, b) -> a.getPath().compareTo(b.getPath()));
    return found;
  }

  private static String replaceSuffix(String path, String suffix) {
    return path.substring(0, path.length() - 2) + suffix;
  }

  private static boolean run(List<String> command, File directory) {
    try {
      ProcessBuilder builder = new ProcessBuilder(command);
      builder.inheritIO();
      if (directory != null) {
        builder.directory(directory);
      }
      Process process = builder.start();
      return process.waitFor() == 0;
    } catch (IOException | InterruptedException e) {
      System.out.println("ERROR: " + e.getMessage());
      if (e instanceof InterruptedException) {
        Thread.currentThread().interrupt();
      }
      return false;
    }
  }

  private static void init() {
    CC = getenv("CC", "cc");
    AR = getenv("AR", "ar");
    String MODE = getenv("MODE", "debug");
    CSFLAGS = getenv("CSFLAGS", "-shared");
    ARFLAGS = getenv("ARFLAGS", "-rcs");
    String extra = getenv("CFLAGS", "");

    StringBuilder flags = new StringBuilder("-std=c99 -Wall -pedantic -fPIC -fgnu89-inline");
    if (!extra.isEmpty()) {
      flags.append(" ").append(extra);
    }
    if (!CC.contains("tcc")) {
      flags.append(" -pedantic-errors");
    }
    if (MODE.equals("debug")) {
      flags.append(" -g -DDEBUG -O0");
    } else if (MODE.equals("release")) {
      flags.append(" -O2");
    }
    CFLAGS = flags.toString();

    String OS = System.getProperty("os.name");
    boolean windows = OS.matches("^[Ww]in.*");
    LIBSHARED = LIB + File.separator + "lib" + PRO + (windows ? ".dll" : ".so");
    LIBSTATIC = LIB + File.separator + "lib" + PRO + (windows ? ".lib" : ".a");
    TSTSUFFIX = windows ? ".exe" : "";

    CFILES = findFiles(SRC, ".c");
    TSTFILES = findFiles(TST, ".c");
  }

  private static boolean buildLibrary() {
    new File(LIB).mkdirs();
    List<String> ofiles = new ArrayList<String>();
    for (File file : CFILES) {
      String path = file.getPath();
      String obj = replaceSuffix(path, ".o");
      String dep = replaceSuffix(path, ".d");
      System.out.println("compile " + path + " to " + obj);
      List<String> command = new ArrayList<String>();
      command.addAll(splitArgs(CC));
      command.addAll(splitArgs(CFLAGS));
      command.addAll(Arrays.asList("-I" + INC, "-I" + SRC_TYPE, "-c", path, "-o", obj, "-MD", "-MF", dep));
      if (!run(command, null)) {
        return false;
      }
      ofiles.add(obj);
    }
    System.out.println("compile " + LIBSHARED);
    List<String> shared = new ArrayList<String>();
    shared.addAll(splitArgs(CC));
    shared.addAll(splitArgs(CSFLAGS));
    shared.add("-o");
    shared.add(LIBSHARED);
    shared.addAll(ofiles);
    shared.add("-lm");
    if (!run(shared, null)) {
      return false;
    }
    System.out.println("compile " + LIBSTATIC);
    new File(LIBSTATIC).delete();
    List<String> archive = new ArrayList<String>();
    archive.addAll(splitArgs(AR));
    archive.addAll(splitArgs(ARFLAGS));
    archive.add(LIBSTATIC);
    archive.addAll(ofiles);
    if (!run(archive, null)) {
      return false;
    }
    return true;
  }

  private static boolean runTests() {
    boolean status = true;
    for (File file : TSTFILES) {
      String path = file.getPath();
      String target = replaceSuffix(path, TSTSUFFIX);
      System.out.println("compile " + path + " to " + target);
      List<String> command = new ArrayList<String>();
      command.addAll(splitArgs(CC));
      command.addAll(splitArgs(CFLAGS));
      command.addAll(Arrays.asList("-I" + INC, "-I" + SRC_TYPE, "-o", target, path));
      if (CC.contains("tcc")) {
        command.add(LIBSTATIC);
        command.add("-lm");
      } else {
        command.add("-L" + LIB);
        command.add("-static");
        command.add("-l" + PRO);
        command.add("-lm");
      }
      if (!run(command, null)) {
        status = false;
        continue;
      }
      String prefix = TST + File.separator;
      String relative = target.startsWith(prefix) ? target.substring(prefix.length()) : target;
      System.out.println("test " + target);
      if (!run(Arrays.asList("." + File.separator + relative), new File(TST))) {
        status = false;
      }
    }
    return status;
  }

  private static void cleanFiles() {
    for (File file : CFILES) {
      String path = file.getPath();
      String obj = replaceSuffix(path, ".o");
      String dep = replaceSuffix(path, ".d");
      System.out.println("clean " + obj);
      new File(obj).delete();
      System.out.println("clean " + dep);
      new File(dep).delete();
    }
    System.out.println("clean " + LIBSHARED);
    new File(LIBSHARED).delete();
    System.out.println("clean " + LIBSTATIC);
    new File(LIBSTATIC).delete();
    for (File file : TSTFILES) {
      String target = replaceSuffix(file.getPath(), TSTSUFFIX);
      System.out.println("clean " + target);
      new File(target).delete();
    }
  }

  private static void deleteTree(File file) {
    if (!file.exists()) {
      return;
    }
    File[] children = file.listFiles();
    if (children != null) {
      for (File child : children) {
        deleteTree(child);
      }
    }
    file.delete();
  }

  private static void printHelp(String name) {
    System.out.println(name + " <target>");
    System.out.println("<target>: ");
    System.out.println("                    compile cgraph");
    System.out.println("          all       compile cgraph");
    System.out.println("          test      test cgraph");
    System.out.println("          clean     clean all the generated files");
    System.out.println("          distclean clean all the generated files and directories");
    System.out.println("          help      commands to this program");
  }

  public static void main(String[] args) {
    init();
    String SCRIPT_NAME = Thread.currentThread().getStackTrace()[1].getFileName();
    String target = args.length > 0 ? args[0] : "all";
    boolean ok = true;
    if (target.equals("all")) {
      ok = buildLibrary();
    } else if (target.equals("test")) {
      ok = buildLibrary() && runTests();
    } else if (target.equals("clean")) {
      cleanFiles();
    } else if (target.equals("distclean")) {
      cleanFiles();
      System.out.println("clean " + LIB);
      deleteTree(new File(LIB));
    } else if (target.equals("help") || target.equals("--help") || target.equals("-h")) {
      printHelp(SCRIPT_NAME);
    } else {
      System.out.println(target + " is an unsupported command");
      System.out.println("use \"" + SCRIPT_NAME + " help\" to know all supported commands");
      ok = false;
    }
    if (!ok) {
      System.exit(1);
    }
  }
}
