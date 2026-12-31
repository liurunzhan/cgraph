#!/usr/bin/env elixir

# Date : 2022-07-01
# A script to compile Library cgraph in Unix-like and Windows Platforms
# gets source files iteratively from Directory src

defmodule CgraphBuild do
  @pro "cgraph"
  @inc "include"
  @src "src"
  @src_type "src/type"
  @tst "tests"
  @lib "lib"

  def main(args) do
    prog = Path.relative_to_cwd(__ENV__.file)
    cc = env_or("CC", "cc")
    ar = env_or("AR", "ar")
    mode = env_or("MODE", "debug")
    is_tcc = String.contains?(cc, "tcc")

    cflags =
      ["-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline"] ++
        split_flags(env_or("CFLAGS", "")) ++
        (if is_tcc, do: [], else: ["-pedantic-errors"]) ++
        mode_flags(mode)

    is_windows = match?({:win32, _}, :os.type())
    test_ext = if is_windows, do: ".exe", else: ""
    shared_ext = if is_windows, do: ".dll", else: ".so"
    static_ext = if is_windows, do: ".lib", else: ".a"

    cfg = %{
      pro: @pro,
      inc: @inc,
      src_type: @src_type,
      tst: @tst,
      lib: @lib,
      cc_words: split_flags(cc),
      ar_words: split_flags(ar),
      cflags: cflags,
      csflags: split_flags(env_or("CSFLAGS", "-shared")),
      arflags: split_flags(env_or("ARFLAGS", "-rcs")),
      is_tcc: is_tcc,
      is_windows: is_windows,
      test_ext: test_ext,
      lib_shared: Path.join(@lib, "lib" <> @pro <> shared_ext),
      lib_static: Path.join(@lib, "lib" <> @pro <> static_ext),
      src_files: find_c_files(@src),
      tst_files: find_c_files(@tst)
    }

    target =
      case args do
        [] -> "all"
        [first | _] -> first
      end

    case target do
      "all" ->
        unless build_library(cfg), do: System.halt(1)
      "test" ->
        unless build_library(cfg), do: System.halt(1)
        unless run_tests(cfg), do: System.halt(1)
      "clean" ->
        clean_files(cfg)
      "distclean" ->
        clean_files(cfg)
        IO.puts("clean " <> @lib)
        File.rm_rf(@lib)
      value when value in ["help", "--help", "-h"] ->
        print_help(prog)
      other ->
        IO.puts("#{other} is an unsupported command")
        IO.puts("use \"#{prog} help\" to know all supported commands")
        System.halt(1)
    end
  end

  defp env_or(name, default) do
    case System.get_env(name) do
      nil -> default
      "" -> default
      value -> value
    end
  end

  defp split_flags(value) do
    case String.trim(value) do
      "" -> []
      text -> String.split(text)
    end
  end

  defp mode_flags("debug"), do: ["-g", "-DDEBUG", "-O0"]
  defp mode_flags("release"), do: ["-O2"]
  defp mode_flags(_), do: []

  defp find_c_files(root) do
    if File.dir?(root) do
      root |> walk() |> Enum.sort()
    else
      []
    end
  end

  defp walk(dir) do
    case File.ls(dir) do
      {:ok, names} ->
        Enum.flat_map(names, fn name ->
          if String.starts_with?(name, ".") do
            []
          else
            full = Path.join(dir, name)
            cond do
              File.dir?(full) -> walk(full)
              String.ends_with?(name, ".c") and File.regular?(full) -> [full]
              true -> []
            end
          end
        end)
      {:error, _} -> []
    end
  end

  defp run(words, args, opts \\ []) do
    case words do
      [exe | extra] ->
        try do
          {output, status} = System.cmd(exe, extra ++ args, [stderr_to_stdout: true] ++ opts)
          IO.write(output)
          status
        rescue
          error ->
            IO.puts(:stderr, "failed to run #{exe}: #{Exception.message(error)}")
            1
        end
      [] ->
        1
    end
  end

  defp build_library(cfg) do
    File.mkdir_p(@lib)

    compiled =
      Enum.reduce_while(cfg.src_files, {:ok, []}, fn file, {:ok, objects} ->
        obj = String.replace_suffix(file, ".c", ".o")
        dep = String.replace_suffix(file, ".c", ".d")
        IO.puts("compile #{file} to #{obj}")
        args =
          cfg.cflags ++
            [
              "-I" <> cfg.inc,
              "-I" <> cfg.src_type,
              "-c",
              file,
              "-o",
              obj,
              "-MD",
              "-MF",
              dep
            ]
        case run(cfg.cc_words, args) do
          0 -> {:cont, {:ok, [obj | objects]}}
          _ -> {:halt, :error}
        end
      end)

    case compiled do
      :error ->
        false
      {:ok, reversed_objects} ->
        objects = Enum.reverse(reversed_objects)
        IO.puts("compile #{cfg.lib_shared}")
        if run(cfg.cc_words, cfg.csflags ++ ["-o", cfg.lib_shared] ++ objects ++ ["-lm"]) != 0 do
          false
        else
          IO.puts("compile #{cfg.lib_static}")
          File.rm(cfg.lib_static)
          run(cfg.ar_words, cfg.arflags ++ [cfg.lib_static] ++ objects) == 0
        end
    end
  end

  defp test_target(file, test_ext) do
    String.replace_suffix(file, ".c", test_ext)
  end

  defp run_tests(cfg) do
    results =
      Enum.map(cfg.tst_files, fn file ->
        target = test_target(file, cfg.test_ext)
        IO.puts("compile #{file} to #{target}")
        link_args =
          if cfg.is_tcc do
            [file, cfg.lib_static, "-lm"]
          else
            [file, "-L" <> cfg.lib, "-static", "-l" <> cfg.pro, "-lm"]
          end
        args =
          cfg.cflags ++
            ["-I" <> cfg.inc, "-I" <> cfg.src_type, "-o", target] ++ link_args
        case run(cfg.cc_words, args) do
          0 -> {:ok, target}
          _ -> :error
        end
      end)

    compile_ok = Enum.all?(results, fn result -> result != :error end)
    run_ok =
      Enum.reduce(results, true, fn result, status ->
        case result do
          {:ok, target} ->
            IO.puts("test #{target}")
            ok = run([Path.expand(target)], [], cd: cfg.tst) == 0
            ok and status
          :error ->
            status
        end
      end)
    compile_ok and run_ok
  end

  defp clean_files(cfg) do
    Enum.each(cfg.src_files, fn file ->
      obj = String.replace_suffix(file, ".c", ".o")
      dep = String.replace_suffix(file, ".c", ".d")
      IO.puts("clean #{obj}")
      File.rm(obj)
      IO.puts("clean #{dep}")
      File.rm(dep)
    end)
    IO.puts("clean #{cfg.lib_shared}")
    File.rm(cfg.lib_shared)
    IO.puts("clean #{cfg.lib_static}")
    File.rm(cfg.lib_static)
    Enum.each(cfg.tst_files, fn file ->
      target = test_target(file, cfg.test_ext)
      IO.puts("clean #{target}")
      File.rm(target)
    end)
  end

  defp print_help(program) do
    IO.puts("#{program} <target>")
    IO.puts("<target>: ")
    IO.puts("                    compile cgraph")
    IO.puts("          all       compile cgraph")
    IO.puts("          test      test cgraph")
    IO.puts("          clean     clean all the generated files")
    IO.puts("          distclean clean all the generated files and directories")
    IO.puts("          help      commands to this program")
  end
end

CgraphBuild.main(System.argv())
