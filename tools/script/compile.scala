#!/bin/sh
exec scala "$0" "$@"
!#

// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src

import java.io.File
import scala.collection.mutable.ArrayBuffer

object Compile {
  def getenv(name: String, fallback: String): String = {
    sys.env.get(name) match {
      case Some(value) if value.nonEmpty => value
      case _ => fallback
    }
  }

  def splitArgs(text: String): Seq[String] = {
    val trimmed = text.trim
    if (trimmed.isEmpty) Seq.empty[String]
    else trimmed.split("\\s+").filter(_.nonEmpty).toSeq
  }

  def replaceSuffix(path: String, suffix: String): String = {
    path.substring(0, path.length - 2) + suffix
  }

  def run(command: Seq[String], directory: File): Boolean = {
    try {
      val builder = new ProcessBuilder(command: _*)
      builder.inheritIO()
      if (directory != null) {
        builder.directory(directory)
      }
      val process = builder.start()
      process.waitFor() == 0
    } catch {
      case e: Exception =>
        println("ERROR: " + e.getMessage)
        false
    }
  }

  def collectFiles(directory: File, suffix: String, found: ArrayBuffer[File]): Unit = {
    val items = directory.listFiles()
    if (items != null) {
      items.sortBy(_.getName).foreach { item =>
        val name = item.getName
        if (!name.startsWith(".")) {
          if (item.isDirectory) {
            collectFiles(item, suffix, found)
          } else if (item.isFile && name.endsWith(suffix)) {
            found += item
          }
        }
      }
    }
  }

  def findFiles(root: String, suffix: String): Seq[File] = {
    val found = ArrayBuffer[File]()
    collectFiles(new File(root), suffix, found)
    found.sortBy(_.getPath).toSeq
  }

  def deleteTree(file: File): Unit = {
    if (file.isDirectory) {
      val children = file.listFiles()
      if (children != null) {
        children.foreach(deleteTree)
      }
    }
    file.delete()
  }

  def printHelp(name: String): Unit = {
    println(name + " <target>")
    println("<target>: ")
    println("                    compile cgraph")
    println("          all       compile cgraph")
    println("          test      test cgraph")
    println("          clean     clean all the generated files")
    println("          distclean clean all the generated files and directories")
    println("          help      commands to this program")
  }

  def main(args: Array[String]): Unit = {
    // project
    val PRO: String = "cgraph"

    // directory tree
    val DIR: String = "."
    val INC: String = DIR + File.separator + "include"
    val SRC: String = DIR + File.separator + "src"
    val SRC_TYPE: String = SRC + File.separator + "type"
    val TST: String = DIR + File.separator + "tests"
    val LIB: String = DIR + File.separator + "lib"

    // compiler configuration
    val CC: String = getenv("CC", "cc")
    val AR: String = getenv("AR", "ar")
    val MODE: String = getenv("MODE", "debug")
    val CSFLAGS: String = getenv("CSFLAGS", "-shared")
    val ARFLAGS: String = getenv("ARFLAGS", "-rcs")
    val EXTRA_CFLAGS: String = getenv("CFLAGS", "")

    var CFLAGS: String = "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
    if (EXTRA_CFLAGS.nonEmpty) {
      CFLAGS += " " + EXTRA_CFLAGS
    }
    if (!CC.contains("tcc")) {
      CFLAGS += " -pedantic-errors"
    }
    if (MODE == "debug") {
      CFLAGS += " -g -DDEBUG -O0"
    } else if (MODE == "release") {
      CFLAGS += " -O2"
    }

    // target files
    val OS: String = System.getProperty("os.name")
    val IS_WINDOWS: Boolean = OS.matches("^[Ww]in.*")
    val LIBSHARED: String = LIB + File.separator + "lib" + PRO + (if (IS_WINDOWS) ".dll" else ".so")
    val LIBSTATIC: String = LIB + File.separator + "lib" + PRO + (if (IS_WINDOWS) ".lib" else ".a")
    val TSTSUFFIX: String = if (IS_WINDOWS) ".exe" else ""

    // source files
    val CFILES: Seq[File] = findFiles(SRC, ".c")
    val TSTFILES: Seq[File] = findFiles(TST, ".c")

    val SCRIPT_NAME: String = "compile.scala"

    def buildLibrary(): Boolean = {
      new File(LIB).mkdirs()
      val ofiles = ArrayBuffer[String]()
      for (file <- CFILES) {
        val path = file.getPath
        val obj = replaceSuffix(path, ".o")
        val dep = replaceSuffix(path, ".d")
        ofiles += obj
        println("compile " + path + " to " + obj)
        val command = splitArgs(CC) ++ splitArgs(CFLAGS) ++
          Seq("-I" + INC, "-I" + SRC_TYPE, "-c", path, "-o", obj, "-MD", "-MF", dep)
        if (!run(command, null)) {
          return false
        }
      }
      val objects = ofiles.toSeq
      println("compile " + LIBSHARED)
      val shared = splitArgs(CC) ++ splitArgs(CSFLAGS) ++ Seq("-o", LIBSHARED) ++ objects ++ Seq("-lm")
      if (!run(shared, null)) {
        return false
      }
      println("compile " + LIBSTATIC)
      new File(LIBSTATIC).delete()
      val archive = splitArgs(AR) ++ splitArgs(ARFLAGS) ++ Seq(LIBSTATIC) ++ objects
      if (!run(archive, null)) {
        return false
      }
      true
    }

    def runTests(): Boolean = {
      var status = true
      for (file <- TSTFILES) {
        val path = file.getPath
        val target = replaceSuffix(path, TSTSUFFIX)
        println("compile " + path + " to " + target)
        var command = splitArgs(CC) ++ splitArgs(CFLAGS) ++
          Seq("-I" + INC, "-I" + SRC_TYPE, "-o", target, path)
        if (CC.contains("tcc")) {
          command = command ++ Seq(LIBSTATIC, "-lm")
        } else {
          command = command ++ Seq("-L" + LIB, "-static", "-l" + PRO, "-lm")
        }
        if (!run(command, null)) {
          status = false
        } else {
          val prefix = TST + File.separator
          val relative = if (target.startsWith(prefix)) target.substring(prefix.length) else target
          println("test " + target)
          if (!run(Seq("." + File.separator + relative), new File(TST))) {
            status = false
          }
        }
      }
      status
    }

    def cleanFiles(): Unit = {
      for (file <- CFILES) {
        val path = file.getPath
        val obj = replaceSuffix(path, ".o")
        val dep = replaceSuffix(path, ".d")
        println("clean " + obj)
        new File(obj).delete()
        println("clean " + dep)
        new File(dep).delete()
      }
      println("clean " + LIBSHARED)
      new File(LIBSHARED).delete()
      println("clean " + LIBSTATIC)
      new File(LIBSTATIC).delete()
      for (file <- TSTFILES) {
        val target = replaceSuffix(file.getPath, TSTSUFFIX)
        println("clean " + target)
        new File(target).delete()
      }
    }

    val command = if (args.length == 0) "all" else args(0)
    var ok = true
    if (command == "all") {
      ok = buildLibrary()
    } else if (command == "test") {
      ok = buildLibrary() && runTests()
    } else if (command == "clean") {
      cleanFiles()
    } else if (command == "distclean") {
      cleanFiles()
      println("clean " + LIB)
      deleteTree(new File(LIB))
    } else if (command == "help" || command == "--help" || command == "-h") {
      printHelp(SCRIPT_NAME)
    } else {
      println(command + " is an unsupported command")
      println("use \"" + SCRIPT_NAME + " help\" to know all supported commands")
      ok = false
    }
    if (!ok) {
      System.exit(1)
    }
  }
}
