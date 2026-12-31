#!/usr/bin/env racket
#lang racket/base

; Date : 2022-07-01
; A script to compile Library cgraph in Unix-like and Windows Platforms
; gets source files iteratively from Directory src

(require racket/file
         racket/list
         racket/path
         racket/string
         racket/system)

(define pro "cgraph")
(define inc "include")
(define src "src")
(define src-type "src/type")
(define tst "tests")
(define lib "lib")

(define windows? (eq? (system-type 'os) 'windows))
(define lib-shared
  (path->string (build-path lib
                (string-append "lib" pro (if windows? ".dll" ".so")))))
(define lib-static
  (path->string (build-path lib
                (string-append "lib" pro (if windows? ".lib" ".a")))))
(define test-ext (if windows? ".exe" ""))

(define (env-or name default)
  (define value (getenv name))
  (if (and value (not (string=? value ""))) value default))

(define (split-words value)
  (define text (string-trim value))
  (if (string=? text "") '() (string-split text)))

(define cc (env-or "CC" "cc"))
(define ar (env-or "AR" "ar"))
(define mode (env-or "MODE" "debug"))
(define cc-words (split-words cc))
(define ar-words (split-words ar))
(define csflags (split-words (env-or "CSFLAGS" "-shared")))
(define arflags (split-words (env-or "ARFLAGS" "-rcs")))
(define is-tcc? (regexp-match? #rx"tcc" cc))
(define cflags
  (append '("-std=c99" "-Wall" "-pedantic" "-fPIC" "-fgnu89-inline")
          (split-words (env-or "CFLAGS" ""))
          (if is-tcc? '() '("-pedantic-errors"))
          (cond
            [(string=? mode "debug") '("-g" "-DDEBUG" "-O0")]
            [(string=? mode "release") '("-O2")]
            [else '()])))

(define (find-c-files root)
  (if (directory-exists? root)
      (sort
       (apply append
              (for/list ([entry (in-list (directory-list root))])
                (define name (path->string entry))
                (define full (path->string (build-path root entry)))
                (cond
                  [(string-prefix? name ".") '()]
                  [(directory-exists? full) (find-c-files full)]
                  [(and (file-exists? full) (string-suffix? name ".c")) (list full)]
                  [else '()])))
       string<?)
      '()))

(define (run-command exe args cwd)
  (define resolved (find-executable-path exe))
  (if (not resolved)
      (begin
        (displayln (string-append "cannot find executable " exe))
        #f)
      (with-handlers ([exn:fail? (lambda (e)
                                   (displayln (exn-message e))
                                   #f)])
        (parameterize ([current-directory (if cwd cwd (current-directory))])
          (zero? (apply system*/exit-code resolved args))))))

(define (run-program words args)
  (if (null? words)
      #f
      (run-command (car words) (append (cdr words) args) #f)))

(define (remove-quiet path)
  (when (file-exists? path)
    (with-handlers ([exn:fail? (lambda (e) (void))])
      (delete-file path))))

(define (replace-c-suffix file ext)
  (string-append (substring file 0 (- (string-length file) 2)) ext))

(define (build-library)
  (make-directory* lib)
  (let loop ([files (find-c-files src)] [objs '()])
    (cond
      [(null? files)
       (displayln (string-append "compile " lib-shared))
       (if (not (run-program cc-words
                             (append csflags
                                     (list "-o" lib-shared)
                                     (reverse objs)
                                     '("-lm"))))
           #f
           (begin
             (displayln (string-append "compile " lib-static))
             (remove-quiet lib-static)
             (run-program ar-words
                          (append arflags (list lib-static) (reverse objs)))))]
      [else
       (let* ([file (car files)]
              [obj (replace-c-suffix file ".o")]
              [dep (replace-c-suffix file ".d")])
         (displayln (string-append "compile " file " to " obj))
         (if (run-program cc-words
                          (append cflags
                                  (list (string-append "-I" inc)
                                        (string-append "-I" src-type)
                                        "-c" file "-o" obj "-MD" "-MF" dep)))
             (loop (cdr files) (cons obj objs))
             #f))])))

(define (test-target file)
  (replace-c-suffix file test-ext))

(define (build-test file)
  (define target (test-target file))
  (define link-args
    (if is-tcc?
        (list lib-static "-lm")
        (list (string-append "-L" lib)
              "-static"
              (string-append "-l" pro)
              "-lm")))
  (displayln (string-append "compile " file " to " target))
  (define ok
    (run-program cc-words
                 (append cflags
                         (list (string-append "-I" inc)
                               (string-append "-I" src-type)
                               "-o" target file)
                         link-args)))
  (if ok target #f))

(define (test-all)
  (define files (find-c-files tst))
  (define results
    (for/list ([file (in-list files)])
      (build-test file)))
  (define compiled (filter (lambda (x) x) results))
  (define compile-ok (= (length compiled) (length files)))
  (define run-results
    (for/list ([target (in-list compiled)])
      (displayln (string-append "test " target))
      (run-command (path->string (path->complete-path target)) '() tst)))
  (and compile-ok (andmap values run-results)))

(define (clean-files)
  (for ([file (in-list (find-c-files src))])
    (let* ([obj (replace-c-suffix file ".o")]
           [dep (replace-c-suffix file ".d")])
      (displayln (string-append "clean " obj))
      (remove-quiet obj)
      (displayln (string-append "clean " dep))
      (remove-quiet dep)))
  (displayln (string-append "clean " lib-shared))
  (remove-quiet lib-shared)
  (displayln (string-append "clean " lib-static))
  (remove-quiet lib-static)
  (for ([file (in-list (find-c-files tst))])
    (let ([target (test-target file)])
      (displayln (string-append "clean " target))
      (remove-quiet target))))

(define (print-help program)
  (displayln (string-append program " <target>"))
  (displayln "<target>: ")
  (displayln "                    compile cgraph")
  (displayln "          all       compile cgraph")
  (displayln "          test      test cgraph")
  (displayln "          clean     clean all the generated files")
  (displayln "          distclean clean all the generated files and directories")
  (displayln "          help      commands to this program"))

(define program (path->string (find-system-path 'run-file)))
(define args (vector->list (current-command-line-arguments)))
(define target (if (null? args) "all" (car args)))

(cond
  [(string=? target "all")
   (unless (build-library) (exit 1))]
  [(string=? target "test")
   (unless (build-library) (exit 1))
   (unless (test-all) (exit 1))]
  [(string=? target "clean")
   (clean-files)]
  [(string=? target "distclean")
   (clean-files)
   (displayln (string-append "clean " lib))
   (when (directory-exists? lib)
     (with-handlers ([exn:fail? (lambda (e) (void))])
       (delete-directory/files lib)))]
  [(member target '("help" "--help" "-h"))
   (print-help program)]
  [else
   (displayln (string-append target " is an unsupported command"))
   (displayln (string-append "use \"" program " help\" to know all supported commands"))
   (exit 1)])
