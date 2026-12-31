// Date : 2022-07-01
// A script to compile Library cgraph in Unix-like and Windows Platforms
// gets source files iteratively from Directory src
// Run from the repository root with: go run compile.go <target>

package main

import (
	"fmt"
	"io/fs"
	"os"
	"os/exec"
	"path/filepath"
	"runtime"
	"sort"
	"strings"
)

var (
	PRO      = "cgraph"
	INC      = "include"
	SRC      = "src"
	SRC_TYPE = "src/type"
	TST      = "tests"
	LIB      = "lib"

	CC        string
	AR        string
	CSFLAGS   []string
	ARFLAGS   []string
	CFLAGS    []string
	MODE      string
	isTcc     bool
	libShared string
	libStatic string
	testExt   string
)

func envOr(key, def string) string {
	if value := os.Getenv(key); value != "" {
		return value
	}
	return def
}

func isTccCompiler(cc string) bool {
	return strings.Contains(strings.ToLower(filepath.Base(cc)), "tcc")
}

func concat(parts ...[]string) []string {
	var result []string
	for _, part := range parts {
		result = append(result, part...)
	}
	return result
}

func initConfig() {
	CC = envOr("CC", "cc")
	AR = envOr("AR", "ar")
	MODE = envOr("MODE", "debug")
	CSFLAGS = strings.Fields(envOr("CSFLAGS", "-shared"))
	ARFLAGS = strings.Fields(envOr("ARFLAGS", "-rcs"))
	flags := "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
	if extra := envOr("CFLAGS", ""); extra != "" {
		flags += " " + extra
	}
	isTcc = isTccCompiler(CC)
	if !isTcc {
		flags += " -pedantic-errors"
	}
	if MODE == "debug" {
		flags += " -g -DDEBUG -O0"
	} else if MODE == "release" {
		flags += " -O2"
	}
	CFLAGS = strings.Fields(flags)
	if runtime.GOOS == "windows" {
		libShared = filepath.Join(LIB, "lib"+PRO+".dll")
		libStatic = filepath.Join(LIB, "lib"+PRO+".lib")
		testExt = ".exe"
	} else {
		libShared = filepath.Join(LIB, "lib"+PRO+".so")
		libStatic = filepath.Join(LIB, "lib"+PRO+".a")
		testExt = ""
	}
}

func findC(root string) ([]string, error) {
	var files []string
	err := filepath.WalkDir(root, func(p string, d fs.DirEntry, err error) error {
		if err != nil {
			return err
		}
		if p == root {
			return nil
		}
		name := d.Name()
		if strings.HasPrefix(name, ".") {
			if d.IsDir() {
				return filepath.SkipDir
			}
			return nil
		}
		if d.IsDir() {
			return nil
		}
		if strings.HasSuffix(name, ".c") {
			files = append(files, p)
		}
		return nil
	})
	sort.Strings(files)
	return files, err
}

func run(program string, args []string) error {
	cmd := exec.Command(program, args...)
	cmd.Stdin = os.Stdin
	cmd.Stdout = os.Stdout
	cmd.Stderr = os.Stderr
	return cmd.Run()
}

func runTest(target string) error {
	abs, err := filepath.Abs(target)
	if err != nil {
		return err
	}
	cmd := exec.Command(abs)
	cmd.Dir = TST
	cmd.Stdin = os.Stdin
	cmd.Stdout = os.Stdout
	cmd.Stderr = os.Stderr
	return cmd.Run()
}

func buildLibrary() error {
	if err := os.MkdirAll(LIB, 0777); err != nil {
		return err
	}
	files, err := findC(SRC)
	if err != nil {
		return err
	}
	var objects []string
	for _, file := range files {
		obj := strings.TrimSuffix(file, ".c") + ".o"
		dep := strings.TrimSuffix(file, ".c") + ".d"
		objects = append(objects, obj)
		fmt.Printf("compile %s to %s\n", file, obj)
		args := concat(CFLAGS, []string{"-I" + INC, "-I" + SRC_TYPE, "-c", file, "-o", obj, "-MD", "-MF", dep})
		if err := run(CC, args); err != nil {
			return err
		}
	}
	fmt.Printf("compile %s\n", libShared)
	args := concat(CSFLAGS, []string{"-o", libShared}, objects, []string{"-lm"})
	if err := run(CC, args); err != nil {
		return err
	}
	fmt.Printf("compile %s\n", libStatic)
	if err := os.Remove(libStatic); err != nil && !os.IsNotExist(err) {
		return err
	}
	args = concat(ARFLAGS, []string{libStatic}, objects)
	return run(AR, args)
}

func testTarget(file string) string {
	return strings.TrimSuffix(file, ".c") + testExt
}

func buildAndRunTests() error {
	files, err := findC(TST)
	if err != nil {
		return err
	}
	failed := false
	var compiled []string
	for _, file := range files {
		target := testTarget(file)
		fmt.Printf("compile %s to %s\n", file, target)
		var link []string
		if isTcc {
			link = []string{"-I" + INC, "-I" + SRC_TYPE, "-o", target, file, libStatic, "-lm"}
		} else {
			link = []string{"-I" + INC, "-I" + SRC_TYPE, "-o", target, file, "-L" + LIB, "-static", "-l" + PRO, "-lm"}
		}
		args := concat(CFLAGS, link)
		if err := run(CC, args); err != nil {
			fmt.Fprintln(os.Stderr, err)
			failed = true
			continue
		}
		compiled = append(compiled, target)
	}
	for _, target := range compiled {
		fmt.Printf("test %s\n", target)
		if err := runTest(target); err != nil {
			fmt.Fprintln(os.Stderr, err)
			failed = true
		}
	}
	if failed {
		return fmt.Errorf("tests failed")
	}
	return nil
}

func removeFile(path string) {
	if err := os.Remove(path); err != nil && !os.IsNotExist(err) {
		fmt.Fprintln(os.Stderr, err)
	}
}

func cleanFiles() {
	files, _ := findC(SRC)
	for _, file := range files {
		obj := strings.TrimSuffix(file, ".c") + ".o"
		dep := strings.TrimSuffix(file, ".c") + ".d"
		fmt.Printf("clean %s\n", obj)
		removeFile(obj)
		fmt.Printf("clean %s\n", dep)
		removeFile(dep)
	}
	fmt.Printf("clean %s\n", libShared)
	removeFile(libShared)
	fmt.Printf("clean %s\n", libStatic)
	removeFile(libStatic)
	testFiles, _ := findC(TST)
	for _, file := range testFiles {
		target := testTarget(file)
		fmt.Printf("clean %s\n", target)
		removeFile(target)
	}
}

func distclean() {
	cleanFiles()
	fmt.Printf("clean %s\n", LIB)
	if err := os.RemoveAll(LIB); err != nil {
		fmt.Fprintln(os.Stderr, err)
	}
}

func printHelp(program string) {
	fmt.Printf("%s <target>\n", program)
	fmt.Printf("<target>: \n")
	fmt.Printf("                    compile cgraph\n")
	fmt.Printf("          all       compile cgraph\n")
	fmt.Printf("          test      test cgraph\n")
	fmt.Printf("          clean     clean all the generated files\n")
	fmt.Printf("          distclean clean all the generated files and directories\n")
	fmt.Printf("          help      commands to this program\n")
}

func main() {
	initConfig()
	target := "all"
	if len(os.Args) > 1 {
		target = os.Args[1]
	}
	program := os.Args[0]
	switch target {
	case "all":
		if err := buildLibrary(); err != nil {
			fmt.Fprintln(os.Stderr, err)
			os.Exit(1)
		}
	case "test":
		if err := buildLibrary(); err != nil {
			fmt.Fprintln(os.Stderr, err)
			os.Exit(1)
		}
		if err := buildAndRunTests(); err != nil {
			fmt.Fprintln(os.Stderr, err)
			os.Exit(1)
		}
	case "clean":
		cleanFiles()
	case "distclean":
		distclean()
	case "help", "--help", "-h":
		printHelp(program)
	default:
		fmt.Printf("%s is an unsupported command\n", target)
		fmt.Printf("use \"%s help\" to know all supported commands\n", program)
		os.Exit(1)
	}
}
