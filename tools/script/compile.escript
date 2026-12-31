#!/usr/bin/env escript

%% Date : 2022-07-01
%% A script to compile Library cgraph in Unix-like and Windows Platforms
%% gets source files iteratively from Directory src

main(Args) ->
    Prog = escript:script_name(),
    Target = case Args of
        [] -> "all";
        [First | _] -> First
    end,
    Config = load_config("cgraph"),
    case Target of
        "all" ->
            case build_library(Config) of
                {ok, _} -> ok;
                {error, _} -> halt(1)
            end;
        "test" ->
            case build_library(Config) of
                {ok, _} ->
                    case run_tests(Config) of
                        ok -> ok;
                        {error, _} -> halt(1)
                    end;
                {error, _} -> halt(1)
            end;
        "clean" ->
            clean_files(Config);
        "distclean" ->
            clean_files(Config),
            io:format("clean ~s~n", [maps:get(lib, Config)]),
            remove_tree(maps:get(lib, Config));
        "help" -> print_help(Prog);
        "--help" -> print_help(Prog);
        "-h" -> print_help(Prog);
        Other ->
            io:format("~s is an unsupported command~n", [Other]),
            io:format("use \"~s help\" to know all supported commands~n", [Prog]),
            halt(1)
    end.

load_config(Pro) ->
    Cc = env_or("CC", "cc"),
    Ar = env_or("AR", "ar"),
    Mode = env_or("MODE", "debug"),
    IsTcc = string:find(Cc, "tcc") =/= nomatch,
    Pedantic = case IsTcc of
        true -> [];
        false -> ["-pedantic-errors"]
    end,
    ModeFlags = case Mode of
        "debug" -> ["-g", "-DDEBUG", "-O0"];
        "release" -> ["-O2"];
        _ -> []
    end,
    CFlags = ["-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline"]
        ++ split_words(env_or("CFLAGS", ""))
        ++ Pedantic
        ++ ModeFlags,
    IsWindows = case os:type() of
        {win32, _} -> true;
        _ -> false
    end,
    Lib = "lib",
    SharedExt = case IsWindows of true -> ".dll"; false -> ".so" end,
    StaticExt = case IsWindows of true -> ".lib"; false -> ".a" end,
    LibShared = filename:join(Lib, "lib" ++ Pro ++ SharedExt),
    LibStatic = filename:join(Lib, "lib" ++ Pro ++ StaticExt),
    #{
        pro => Pro,
        inc => "include",
        src => "src",
        src_type => "src/type",
        tst => "tests",
        lib => Lib,
        cc_words => split_words(Cc),
        ar_words => split_words(Ar),
        cflags => CFlags,
        csflags => split_words(env_or("CSFLAGS", "-shared")),
        arflags => split_words(env_or("ARFLAGS", "-rcs")),
        is_tcc => IsTcc,
        is_windows => IsWindows,
        lib_shared => LibShared,
        lib_static => LibStatic,
        src_files => find_c_files("src"),
        tst_files => find_c_files("tests")
    }.

env_or(Name, Default) ->
    case os:getenv(Name) of
        false -> Default;
        "" -> Default;
        Value -> Value
    end.

split_words(Value) ->
    case string:trim(Value) of
        "" -> [];
        Text -> string:lexemes(Text, " \t\n\r")
    end.

find_c_files(Root) ->
    case filelib:is_dir(Root) of
        true -> lists:sort(collect_c_files(Root));
        false -> []
    end.

collect_c_files(Dir) ->
    case file:list_dir(Dir) of
        {ok, Names} ->
            lists:flatmap(fun(Name) ->
                case lists:prefix(".", Name) of
                    true -> [];
                    false ->
                        Full = filename:join(Dir, Name),
                        case filelib:is_dir(Full) of
                            true -> collect_c_files(Full);
                            false ->
                                case filelib:is_regular(Full) andalso lists:suffix(".c", Name) of
                                    true -> [Full];
                                    false -> []
                                end
                        end
                end
            end, Names);
        {error, _} -> []
    end.

run_words([], _Args, _Cwd) ->
    io:format("cannot run empty command~n"),
    {error, 1};
run_words([Exe | Extra], Args, Cwd) ->
    case os:find_executable(Exe) of
        false ->
            io:format("cannot find executable ~s~n", [Exe]),
            {error, 1};
        ExePath ->
            run_port(ExePath, Extra ++ Args, Cwd)
    end.

run_port(ExePath, Args, Cwd) ->
    BaseOpts = [exit_status, binary, stderr_to_stdout, {args, Args}],
    Opts = case Cwd of
        undefined -> BaseOpts;
        _ -> [{cd, Cwd} | BaseOpts]
    end,
    try open_port({spawn_executable, ExePath}, Opts) of
        Port -> collect_port(Port)
    catch
        _:Reason ->
            io:format("failed to run ~s: ~p~n", [ExePath, Reason]),
            {error, 1}
    end.

collect_port(Port) ->
    receive
        {Port, {data, Data}} ->
            io:put_chars(Data),
            collect_port(Port);
        {Port, {exit_status, 0}} ->
            {ok, 0};
        {Port, {exit_status, Status}} ->
            {error, Status}
    end.

build_library(Config) ->
    Lib = maps:get(lib, Config),
    _ = filelib:ensure_dir(filename:join(Lib, "placeholder")),
    SrcFiles = maps:get(src_files, Config),
    case compile_sources(SrcFiles, Config, []) of
        {error, Status} -> {error, Status};
        {ok, Objects} ->
            LibShared = maps:get(lib_shared, Config),
            io:format("compile ~s~n", [LibShared]),
            SharedArgs = maps:get(csflags, Config) ++ ["-o", LibShared] ++ Objects ++ ["-lm"],
            case run_words(maps:get(cc_words, Config), SharedArgs, undefined) of
                {error, _} -> {error, 1};
                {ok, _} ->
                    LibStatic = maps:get(lib_static, Config),
                    io:format("compile ~s~n", [LibStatic]),
                    _ = file:delete(LibStatic),
                    StaticArgs = maps:get(arflags, Config) ++ [LibStatic] ++ Objects,
                    case run_words(maps:get(ar_words, Config), StaticArgs, undefined) of
                        {error, _} -> {error, 1};
                        {ok, _} -> {ok, Objects}
                    end
            end
    end.

compile_sources([], _Config, Objects) ->
    {ok, lists:reverse(Objects)};
compile_sources([File | Rest], Config, Objects) ->
    Obj = filename:rootname(File) ++ ".o",
    Dep = filename:rootname(File) ++ ".d",
    io:format("compile ~s to ~s~n", [File, Obj]),
    Args = maps:get(cflags, Config)
        ++ ["-I" ++ maps:get(inc, Config),
            "-I" ++ maps:get(src_type, Config),
            "-c", File, "-o", Obj, "-MD", "-MF", Dep],
    case run_words(maps:get(cc_words, Config), Args, undefined) of
        {ok, _} -> compile_sources(Rest, Config, [Obj | Objects]);
        {error, _} -> {error, 1}
    end.

test_target(File, IsWindows) ->
    Base = filename:rootname(File),
    case IsWindows of
        true -> Base ++ ".exe";
        false -> Base
    end.

run_tests(Config) ->
    TstFiles = maps:get(tst_files, Config),
    {Compiled, CompileStatus} = lists:foldl(fun(File, {Targets, Status}) ->
        Target = test_target(File, maps:get(is_windows, Config)),
        io:format("compile ~s to ~s~n", [File, Target]),
        LinkArgs = case maps:get(is_tcc, Config) of
            true -> [File, maps:get(lib_static, Config), "-lm"];
            false -> [File, "-L" ++ maps:get(lib, Config), "-static", "-l" ++ maps:get(pro, Config), "-lm"]
        end,
        Args = maps:get(cflags, Config)
            ++ ["-I" ++ maps:get(inc, Config),
                "-I" ++ maps:get(src_type, Config),
                "-o", Target] ++ LinkArgs,
        case run_words(maps:get(cc_words, Config), Args, undefined) of
            {ok, _} -> {[Target | Targets], Status};
            {error, _} -> {Targets, 1}
        end
    end, {[], 0}, TstFiles),
    RunStatus = lists:foldl(fun(Target, Status) ->
        io:format("test ~s~n", [Target]),
        AbsTarget = filename:absname(Target),
        case run_port(AbsTarget, [], maps:get(tst, Config)) of
            {ok, _} -> Status;
            {error, _} -> 1
        end
    end, 0, lists:reverse(Compiled)),
    case CompileStatus =:= 0 andalso RunStatus =:= 0 of
        true -> ok;
        false -> {error, 1}
    end.

clean_files(Config) ->
    lists:foreach(fun(File) ->
        Obj = filename:rootname(File) ++ ".o",
        Dep = filename:rootname(File) ++ ".d",
        io:format("clean ~s~n", [Obj]),
        _ = file:delete(Obj),
        io:format("clean ~s~n", [Dep]),
        _ = file:delete(Dep)
    end, maps:get(src_files, Config)),
    LibShared = maps:get(lib_shared, Config),
    LibStatic = maps:get(lib_static, Config),
    io:format("clean ~s~n", [LibShared]),
    _ = file:delete(LibShared),
    io:format("clean ~s~n", [LibStatic]),
    _ = file:delete(LibStatic),
    lists:foreach(fun(File) ->
        Target = test_target(File, maps:get(is_windows, Config)),
        io:format("clean ~s~n", [Target]),
        _ = file:delete(Target)
    end, maps:get(tst_files, Config)),
    ok.

remove_tree(Path) ->
    case file:list_dir(Path) of
        {ok, Names} ->
            lists:foreach(fun(Name) ->
                Full = filename:join(Path, Name),
                case filelib:is_dir(Full) of
                    true -> remove_tree(Full);
                    false ->
                        _ = file:delete(Full),
                        ok
                end
            end, Names),
            _ = file:del_dir(Path),
            ok;
        {error, _} ->
            ok
    end.

print_help(Prog) ->
    io:format("~s <target>~n", [Prog]),
    io:format("<target>: ~n"),
    io:format("                    compile cgraph~n"),
    io:format("          all       compile cgraph~n"),
    io:format("          test      test cgraph~n"),
    io:format("          clean     clean all the generated files~n"),
    io:format("          distclean clean all the generated files and directories~n"),
    io:format("          help      commands to this program~n").
