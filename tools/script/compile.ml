#!/usr/bin/ocaml

(* Date : 2022-07-01
   A script to compile Library cgraph in Unix-like and Windows Platforms
   gets source files iteratively from Directory src *)

#load "unix.cma";;

let _PRO = "cgraph";;
let _INC = "include";;
let _SRC = "src";;
let _SRC_TYPE = "src/type";;
let _TST = "tests";;
let _LIB = "lib";;

let env_or name default =
  match Sys.getenv_opt name with
  | Some value when value <> "" -> value
  | _ -> default;;

let split_ws value =
  let len = String.length value in
  let is_space c = c = ' ' || c = '\t' || c = '\n' || c = '\r' in
  let rec skip i = if i < len && is_space value.[i] then skip (i + 1) else i in
  let rec collect i acc =
    let i = skip i in
    if i >= len then List.rev acc
    else begin
      let j = ref i in
      while !j < len && not (is_space value.[!j]) do incr j done;
      collect !j (String.sub value i (!j - i) :: acc)
    end
  in
  collect 0 [];;

let contains_sub text sub =
  let lt = String.length text and ls = String.length sub in
  let rec loop i =
    if i + ls > lt then false
    else if String.sub text i ls = sub then true
    else loop (i + 1)
  in
  if ls = 0 then true else loop 0;;

let _MODE = env_or "MODE" "debug";;
let _CC = env_or "CC" "cc";;
let _CC_WORDS = split_ws _CC;;
let _AR = env_or "AR" "ar";;
let _AR_WORDS = split_ws _AR;;
let _IS_TCC = contains_sub _CC "tcc";;

let _CFLAGS =
  ["-std=c99"; "-Wall"; "-pedantic"; "-fPIC"; "-fgnu89-inline"]
  @ split_ws (env_or "CFLAGS" "")
  @ (if _IS_TCC then [] else ["-pedantic-errors"])
  @ (match _MODE with
     | "debug" -> ["-g"; "-DDEBUG"; "-O0"]
     | "release" -> ["-O2"]
     | _ -> []);;

let _CSFLAGS = split_ws (env_or "CSFLAGS" "-shared");;
let _ARFLAGS = split_ws (env_or "ARFLAGS" "-rcs");;

let _IS_WIN = Sys.win32;;
let _LIBSHARED = Filename.concat _LIB ("lib" ^ _PRO ^ (if _IS_WIN then ".dll" else ".so"));;
let _LIBSTATIC = Filename.concat _LIB ("lib" ^ _PRO ^ (if _IS_WIN then ".lib" else ".a"));;
let _TESTEXT = if _IS_WIN then ".exe" else "";;

let rec collect_c_files root =
  let entries = try Array.to_list (Sys.readdir root) with Sys_error _ -> [] in
  List.concat (List.map (fun name ->
    if String.length name > 0 && name.[0] = '.' then []
    else
      let full = Filename.concat root name in
      let is_dir = try Sys.is_directory full with Sys_error _ -> false in
      if is_dir then collect_c_files full
      else if Filename.check_suffix name ".c" then [full]
      else []
  ) entries);;

let _CFILES = List.sort String.compare (collect_c_files _SRC);;
let _TSTFILES = List.sort String.compare (collect_c_files _TST);;

let chop_c file = String.sub file 0 (String.length file - 2);;
let obj_of file = chop_c file ^ ".o";;
let dep_of file = chop_c file ^ ".d";;
let target_of file = chop_c file ^ _TESTEXT;;

let run_words words args =
  match words with
  | [] -> 127
  | command :: rest ->
      let argv = Array.of_list (command :: rest @ args) in
      let pid =
        Unix.create_process command argv Unix.stdin Unix.stdout Unix.stderr
      in
      let rec wait () =
        match Unix.waitpid [] pid with
        | _, Unix.WEXITED code -> code
        | _, Unix.WSIGNALED _ -> 127
        | _, Unix.WSTOPPED _ -> wait ()
      in
      (try wait () with Unix.Unix_error _ -> 127);;

let run_in_dir dir words args =
  let old = Sys.getcwd () in
  Sys.chdir dir;
  let status = run_words words args in
  Sys.chdir old;
  status;;

let ensure_dir path =
  if not (Sys.file_exists path) then
    (try Sys.mkdir path 0o755 with Sys_error _ -> ());;

let remove_quiet path =
  (try Sys.remove path with Sys_error _ -> ());;

let rec remove_tree path =
  if Sys.file_exists path then
    let is_dir = try Sys.is_directory path with Sys_error _ -> false in
    if is_dir then begin
      let entries = try Sys.readdir path with Sys_error _ -> [||] in
      Array.iter (fun name -> remove_tree (Filename.concat path name)) entries;
      (try Sys.rmdir path with Sys_error _ -> ())
    end else
      (try Sys.remove path with Sys_error _ -> ());;

let build_library () =
  ensure_dir _LIB;
  let rec compile files acc =
    match files with
    | [] -> Some (List.rev acc)
    | file :: rest ->
        let obj = obj_of file in
        let dep = dep_of file in
        Printf.printf "compile %s to %s\n%!" file obj;
        let args = _CFLAGS @ ["-I" ^ _INC; "-I" ^ _SRC_TYPE; "-c"; file; "-o"; obj; "-MD"; "-MF"; dep] in
        if run_words _CC_WORDS args <> 0 then None
        else compile rest (obj :: acc)
  in
  match compile _CFILES [] with
  | None -> false
  | Some objs ->
      Printf.printf "compile %s\n%!" _LIBSHARED;
      let shared_args = _CSFLAGS @ ["-o"; _LIBSHARED] @ objs @ ["-lm"] in
      if run_words _CC_WORDS shared_args <> 0 then false
      else begin
        Printf.printf "compile %s\n%!" _LIBSTATIC;
        remove_quiet _LIBSTATIC;
        let ar_args = _ARFLAGS @ [_LIBSTATIC] @ objs in
        run_words _AR_WORDS ar_args = 0
      end;;

let build_test file =
  let target = target_of file in
  Printf.printf "compile %s to %s\n%!" file target;
  let link =
    if _IS_TCC then [_LIBSTATIC; "-lm"]
    else ["-L" ^ _LIB; "-static"; "-l" ^ _PRO; "-lm"]
  in
  let args = _CFLAGS @ ["-I" ^ _INC; "-I" ^ _SRC_TYPE; "-o"; target; file] @ link in
  run_words _CC_WORDS args = 0, target;;

let run_tests () =
  let status = ref 0 in
  let compiled = ref [] in
  List.iter (fun file ->
    let ok, target = build_test file in
    if ok then compiled := target :: !compiled else status := 1
  ) _TSTFILES;
  let sep = Filename.dir_sep in
  let prefix = _TST ^ sep in
  List.iter (fun target ->
    Printf.printf "test %s\n%!" target;
    let rel =
      if String.length target > String.length prefix
         && String.sub target 0 (String.length prefix) = prefix
      then String.sub target (String.length prefix) (String.length target - String.length prefix)
      else Filename.basename target
    in
    let exe = (if _IS_WIN then ".\\" else "./") ^ rel in
    if run_in_dir _TST [exe] [] <> 0 then status := 1
  ) (List.rev !compiled);
  !status = 0;;

let clean_files () =
  List.iter (fun file ->
    let obj = obj_of file and dep = dep_of file in
    Printf.printf "clean %s\n" obj;
    remove_quiet obj;
    Printf.printf "clean %s\n" dep;
    remove_quiet dep
  ) _CFILES;
  Printf.printf "clean %s\n" _LIBSHARED;
  remove_quiet _LIBSHARED;
  Printf.printf "clean %s\n" _LIBSTATIC;
  remove_quiet _LIBSTATIC;
  List.iter (fun file ->
    let target = target_of file in
    Printf.printf "clean %s\n" target;
    remove_quiet target
  ) _TSTFILES;;

let print_help program =
  Printf.printf "%s <target>\n" program;
  print_endline "<target>: ";
  print_endline "                    compile cgraph";
  print_endline "          all       compile cgraph";
  print_endline "          test      test cgraph";
  print_endline "          clean     clean all the generated files";
  print_endline "          distclean clean all the generated files and directories";
  print_endline "          help      commands to this program";;

let () =
  let args = List.tl (Array.to_list Sys.argv) in
  let target = match args with [] -> "all" | first :: _ -> first in
  let program = Sys.argv.(0) in
  match target with
  | "all" -> if not (build_library ()) then exit 1
  | "test" ->
      if not (build_library ()) then exit 1;
      if not (run_tests ()) then exit 1
  | "clean" -> clean_files ()
  | "distclean" ->
      clean_files ();
      Printf.printf "clean %s\n" _LIB;
      remove_tree _LIB
  | "help" | "--help" | "-h" -> print_help program
  | other ->
      Printf.printf "%s is an unsupported command\n" other;
      Printf.printf "use \"%s help\" to know all supported commands\n" program;
      exit 1;;
