#!/usr/bin/clisp

;; Date : 2022-07-01
;; A script to compile Library cgraph in Unix-like and Windows Platforms
;; gets source files iteratively from Directory src

(defparameter *pro* "cgraph")
(defparameter *inc* "include")
(defparameter *src* "src")
(defparameter *src-type* "src/type")
(defparameter *tst* "tests")
(defparameter *lib* "lib")

(defun env-or (name default)
  (let ((value (ext:getenv name)))
    (if (or (null value) (string= value ""))
        default
        value)))

(defun split-words (value)
  (let ((words nil) (start nil) (len (length value)))
    (loop for i from 0 below len
          for c = (char value i)
          do (if (member c '(#\Space #\Tab #\Newline #\Return))
                 (when start
                   (push (subseq value start i) words)
                   (setf start nil))
                 (unless start (setf start i)))
          finally (when start (push (subseq value start len) words)))
    (nreverse words)))

(defparameter *mode* (env-or "MODE" "debug"))
(defparameter *cc* (env-or "CC" "cc"))
(defparameter *cc-words* (split-words *cc*))
(defparameter *ar* (env-or "AR" "ar"))
(defparameter *ar-words* (split-words *ar*))
(defparameter *is-tcc* (not (null (search "tcc" *cc*))))
(defparameter *cflags*
  (append '("-std=c99" "-Wall" "-pedantic" "-fPIC" "-fgnu89-inline")
          (split-words (env-or "CFLAGS" ""))
          (if *is-tcc* nil '("-pedantic-errors"))
          (cond ((string= *mode* "debug") '("-g" "-DDEBUG" "-O0"))
                ((string= *mode* "release") '("-O2"))
                (t nil))))
(defparameter *csflags* (split-words (env-or "CSFLAGS" "-shared")))
(defparameter *arflags* (split-words (env-or "ARFLAGS" "-rcs")))

(defparameter *is-windows*
  (not (null (or (member :win32 *features*) (member :windows *features*)))))
(defparameter *libshared*
  (concatenate 'string *lib* "/lib" *pro* (if *is-windows* ".dll" ".so")))
(defparameter *libstatic*
  (concatenate 'string *lib* "/lib" *pro* (if *is-windows* ".lib" ".a")))
(defparameter *testext* (if *is-windows* ".exe" ""))

(defun relative-path (path)
  (let* ((absolute (namestring path))
         (cwd (namestring (ext:cd))))
    (if (and (>= (length absolute) (length cwd))
             (string= cwd absolute :end1 (length cwd) :end2 (length cwd)))
        (subseq absolute (length cwd))
        absolute)))

(defun hidden-path-p (path)
  (or (and (> (length path) 0) (char= (char path 0) #\.))
      (not (null (search "/." path)))
      (not (null (search "\\." path)))))

(defun directory-p (path)
  (let ((with-slash (if (and (> (length path) 0)
                            (or (char= (char path (1- (length path))) #\/)
                                (char= (char path (1- (length path))) #\\)))
                        path
                        (concatenate 'string path "/"))))
    (not (null (ignore-errors (ext:probe-directory with-slash))))))

(defun collect-c-files (root)
  (if (not (directory-p root))
      nil
      (let* ((pattern (make-pathname :directory (list :relative root :wild-inferiors)
                                     :name :wild :type "c"))
             (paths (ignore-errors (directory pattern))))
        (sort (loop for path in paths
                    for rel = (relative-path path)
                    unless (or (hidden-path-p rel) (directory-p rel))
                    collect rel)
              #'string<))))

(defparameter *cfiles* (collect-c-files *src*))
(defparameter *tstfiles* (collect-c-files *tst*))

(defun run-words (words args)
  (if (null words)
      127
      (handler-case
          (let ((result (ext:run-program (first words)
                                         :arguments (append (rest words) args)
                                         :wait t)))
            (if (null result) 0 result))
        (error () 127))))

(defun run-in-dir (dir words args)
  (let ((old (ext:cd)))
    (unwind-protect
        (progn
          (ext:cd dir)
          (run-words words args))
      (ext:cd old))))

(defun ensure-directory (path)
  (unless (directory-p path)
    (ignore-errors
      (ext:make-directory
       (if (and (> (length path) 0)
                (or (char= (char path (1- (length path))) #\/)
                    (char= (char path (1- (length path))) #\\)))
           path
           (concatenate 'string path "/"))))))

(defun remove-file-quiet (path)
  (ignore-errors (delete-file path)))

(defun remove-tree (path)
  (when (directory-p path)
    (let ((file-pattern (concatenate 'string path "/*"))
          (dir-pattern (concatenate 'string path "/*/")))
      (dolist (entry (ignore-errors (directory file-pattern)))
        (remove-file-quiet (namestring entry)))
      (dolist (entry (ignore-errors (directory dir-pattern)))
        (remove-tree (string-right-trim "/" (namestring entry)))))
    (ignore-errors
      (ext:delete-directory
       (if (and (> (length path) 0)
                (or (char= (char path (1- (length path))) #\/)
                    (char= (char path (1- (length path))) #\\)))
           path
           (concatenate 'string path "/"))))))

(defun chop-c (file)
  (subseq file 0 (- (length file) 2)))

(defun build-library ()
  (ensure-directory *lib*)
  (let ((objects nil) (failed nil))
    (dolist (file *cfiles*)
      (unless failed
        (let* ((base (chop-c file))
               (obj (concatenate 'string base ".o"))
               (dep (concatenate 'string base ".d")))
          (format t "compile ~a to ~a~%" file obj)
          (finish-output)
          (let ((status (run-words *cc-words*
                                   (append *cflags*
                                           (list (concatenate 'string "-I" *inc*)
                                                 (concatenate 'string "-I" *src-type*)
                                                 "-c" file "-o" obj "-MD" "-MF" dep)))))
            (if (/= status 0)
                (setf failed t)
                (push obj objects))))))
    (if failed
        nil
        (let ((ordered (nreverse objects)))
          (format t "compile ~a~%" *libshared*)
          (finish-output)
          (if (/= (run-words *cc-words*
                             (append *csflags* (list "-o" *libshared*)
                                     ordered (list "-lm")))
                  0)
              nil
              (progn
                (format t "compile ~a~%" *libstatic*)
                (finish-output)
                (remove-file-quiet *libstatic*)
                (= (run-words *ar-words*
                              (append *arflags* (list *libstatic*) ordered))
                   0)))))))

(defun test-target (file)
  (concatenate 'string (chop-c file) *testext*))

(defun build-test (file)
  (let* ((target (test-target file))
         (link (if *is-tcc*
                   (list *libstatic* "-lm")
                   (list (concatenate 'string "-L" *lib*)
                         "-static"
                         (concatenate 'string "-l" *pro*)
                         "-lm"))))
    (format t "compile ~a to ~a~%" file target)
    (finish-output)
    (let ((status (run-words *cc-words*
                             (append *cflags*
                                     (list (concatenate 'string "-I" *inc*)
                                           (concatenate 'string "-I" *src-type*)
                                           "-o" target file)
                                     link))))
      (values (= status 0) target))))

(defun run-tests ()
  (let ((status 0) (compiled nil))
    (dolist (file *tstfiles*)
      (multiple-value-bind (ok target) (build-test file)
        (if ok
            (push target compiled)
            (setf status 1))))
    (let ((prefix (concatenate 'string *tst* "/")))
      (dolist (target (nreverse compiled))
        (format t "test ~a~%" target)
        (finish-output)
        (let* ((rel (if (and (> (length target) (length prefix))
                             (string= prefix target :end1 (length prefix) :end2 (length prefix)))
                        (subseq target (length prefix))
                        (file-name-nondirectory target)))
               (exe (if *is-windows*
                        (concatenate 'string ".\\" rel)
                        (concatenate 'string "./" rel))))
          (when (/= (run-in-dir *tst* (list exe) nil) 0)
            (setf status 1)))))
    (= status 0)))

(defun clean-files ()
  (dolist (file *cfiles*)
    (let* ((base (chop-c file))
           (obj (concatenate 'string base ".o"))
           (dep (concatenate 'string base ".d")))
      (format t "clean ~a~%" obj)
      (remove-file-quiet obj)
      (format t "clean ~a~%" dep)
      (remove-file-quiet dep)))
  (format t "clean ~a~%" *libshared*)
  (remove-file-quiet *libshared*)
  (format t "clean ~a~%" *libstatic*)
  (remove-file-quiet *libstatic*)
  (dolist (file *tstfiles*)
    (let ((target (test-target file)))
      (format t "clean ~a~%" target)
      (remove-file-quiet target))))

(defparameter *program-name*
  (if *load-pathname* (namestring *load-pathname*) "compile.lisp"))

(defun print-help (program)
  (format t "~a <target>~%" program)
  (format t "<target>: ~%")
  (format t "                    compile cgraph~%")
  (format t "          all       compile cgraph~%")
  (format t "          test      test cgraph~%")
  (format t "          clean     clean all the generated files~%")
  (format t "          distclean clean all the generated files and directories~%")
  (format t "          help      commands to this program~%")
  (finish-output))

(let ((args ext:*args*))
  (let ((target (if (null args) "all" (first args))))
    (cond
      ((string= target "all")
       (unless (build-library) (ext:exit 1)))
      ((string= target "test")
       (if (build-library)
           (unless (run-tests) (ext:exit 1))
           (ext:exit 1)))
      ((string= target "clean")
       (clean-files))
      ((string= target "distclean")
       (clean-files)
       (format t "clean ~a~%" *lib*)
       (finish-output)
       (remove-tree *lib*))
      ((member target '("help" "--help" "-h") :test #'string=)
       (print-help *program-name*))
      (t
       (format t "~a is an unsupported command~%" target)
       (format t "use \"~a help\" to know all supported commands~%" *program-name*)
       (finish-output)
       (ext:exit 1)))))
