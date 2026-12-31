#!/usr/bin/env lein-exec

;; Date : 2022-07-01
;; A script to compile Library cgraph in Unix-like and Windows Platforms
;; gets source files iteratively from Directory src

(require '[clojure.java.io :as io]
         '[clojure.string :as str])
(import '(java.io File)
        '(java.lang ProcessBuilder))

;; project
(def PRO "cgraph")

;; directory tree
(def DIR ".")
(def INC (str DIR File/separator "include"))
(def SRC (str DIR File/separator "src"))
(def SRC_TYPE (str SRC File/separator "type"))
(def TST (str DIR File/separator "tests"))
(def LIB (str DIR File/separator "lib"))

(defn getenv [name fallback]
  (let [value (System/getenv name)]
    (if (or (nil? value) (empty? value)) fallback value)))

;; compiler configuration
(def CC (getenv "CC" "cc"))
(def AR (getenv "AR" "ar"))
(def MODE (getenv "MODE" "debug"))
(def CSFLAGS (getenv "CSFLAGS" "-shared"))
(def ARFLAGS (getenv "ARFLAGS" "-rcs"))
(def EXTRA_CFLAGS (getenv "CFLAGS" ""))

(def CFLAGS
  (str "-std=c99 -Wall -pedantic -fPIC -fgnu89-inline"
       (if (empty? EXTRA_CFLAGS) "" (str " " EXTRA_CFLAGS))
       (if (str/includes? CC "tcc") "" " -pedantic-errors")
       (cond
         (= MODE "debug") " -g -DDEBUG -O0"
         (= MODE "release") " -O2"
         :else "")))

;; target files
(def IS_WINDOWS (boolean (re-matches #"(?i)^win.*" (System/getProperty "os.name"))))
(def TSTSUFFIX (if IS_WINDOWS ".exe" ""))
(def LIBSHARED (str LIB File/separator "lib" PRO (if IS_WINDOWS ".dll" ".so")))
(def LIBSTATIC (str LIB File/separator "lib" PRO (if IS_WINDOWS ".lib" ".a")))

(defn split-args [text]
  (if (str/blank? text)
    []
    (vec (str/split (str/trim text) #"\s+"))))

(defn replace-suffix [path suffix]
  (str (subs path 0 (- (count path) 2)) suffix))

(defn run-command [command directory]
  (try
    (let [builder (ProcessBuilder. ^java.util.List (vec command))]
      (.inheritIO builder)
      (when directory
        (.directory builder ^File directory))
      (let [process (.start builder)]
        (zero? (.waitFor process))))
    (catch Exception e
      (println (str "ERROR: " (.getMessage e)))
      false)))

(defn collect-files [dir suffix found]
  (when-let [items (.listFiles ^File dir)]
    (doseq [item (sort-by #(.getName ^File %) items)]
      (let [name (.getName ^File item)]
        (when-not (str/starts-with? name ".")
          (cond
            (.isDirectory ^File item) (collect-files item suffix found)
            (and (.isFile ^File item) (str/ends-with? name suffix))
            (.add found item)))))))

(defn find-files [root suffix]
  (let [found (java.util.ArrayList.)]
    (collect-files (File. root) suffix found)
    (sort-by #(.getPath ^File %) (vec found))))

;; source files
(def CFILES (find-files SRC ".c"))
(def TSTFILES (find-files TST ".c"))

(defn build-library []
  (.mkdirs (File. LIB))
  (let [result
        (loop [files CFILES
               objects []]
          (if-let [^File file (first files)]
            (let [path (.getPath file)
                  obj (replace-suffix path ".o")
                  dep (replace-suffix path ".d")
                  command (concat (split-args CC) (split-args CFLAGS)
                                  [(str "-I" INC) (str "-I" SRC_TYPE)
                                   "-c" path "-o" obj "-MD" "-MF" dep])]
              (println (str "compile " path " to " obj))
              (if (run-command command nil)
                (recur (rest files) (conj objects obj))
                false))
            objects))]
    (if (false? result)
      false
      (let [objects result]
        (println (str "compile " LIBSHARED))
        (if-not (run-command
                  (concat (split-args CC) (split-args CSFLAGS)
                          ["-o" LIBSHARED] objects ["-lm"])
                  nil)
          false
          (do
            (println (str "compile " LIBSTATIC))
            (.delete (File. LIBSTATIC))
            (run-command
              (concat (split-args AR) (split-args ARFLAGS) [LIBSTATIC] objects)
              nil)))))))

(defn run-tests []
  (let [status (atom true)]
    (doseq [^File file TSTFILES]
      (let [path (.getPath file)
            target (replace-suffix path TSTSUFFIX)
            command (concat (split-args CC) (split-args CFLAGS)
                            [(str "-I" INC) (str "-I" SRC_TYPE) "-o" target path]
                            (if (str/includes? CC "tcc")
                              [LIBSTATIC "-lm"]
                              [(str "-L" LIB) "-static" (str "-l" PRO) "-lm"]))]
        (println (str "compile " path " to " target))
        (if (run-command command nil)
          (let [prefix (str TST File/separator)
                relative (if (str/starts-with? target prefix)
                           (subs target (count prefix))
                           target)]
            (println (str "test " target))
            (when-not (run-command [(str "." File/separator relative)] (File. TST))
              (reset! status false)))
          (reset! status false))))
    @status))

(defn clean-files []
  (doseq [^File file CFILES]
    (let [path (.getPath file)
          obj (replace-suffix path ".o")
          dep (replace-suffix path ".d")]
      (println (str "clean " obj))
      (.delete (File. obj))
      (println (str "clean " dep))
      (.delete (File. dep))))
  (println (str "clean " LIBSHARED))
  (.delete (File. LIBSHARED))
  (println (str "clean " LIBSTATIC))
  (.delete (File. LIBSTATIC))
  (doseq [^File file TSTFILES]
    (let [target (replace-suffix (.getPath file) TSTSUFFIX)]
      (println (str "clean " target))
      (.delete (File. target)))))

(defn delete-tree [^File file]
  (when (.exists file)
    (when (.isDirectory file)
      (doseq [child (or (.listFiles file) [])]
        (delete-tree child)))
    (.delete file)))

(defn print-help [name]
  (println (str name " <target>"))
  (println "<target>: ")
  (println "                    compile cgraph")
  (println "          all       compile cgraph")
  (println "          test      test cgraph")
  (println "          clean     clean all the generated files")
  (println "          distclean clean all the generated files and directories")
  (println "          help      commands to this program"))

(let [SCRIPT_NAME (or *file* "compile.clj")
      argv (vec *command-line-args*)
      command (if (empty? argv) "all" (first argv))
      ok (cond
           (= command "all") (build-library)
           (= command "test") (and (build-library) (run-tests))
           (= command "clean") (do (clean-files) true)
           (= command "distclean") (do
                                     (clean-files)
                                     (println (str "clean " LIB))
                                     (delete-tree (File. LIB))
                                     true)
           (or (= command "help") (= command "--help") (= command "-h"))
           (do (print-help SCRIPT_NAME) true)
           :else (do
                   (println (str command " is an unsupported command"))
                   (println (str "use \"" SCRIPT_NAME " help\" to know all supported commands"))
                   false))]
  (when-not ok
    (System/exit 1)))
