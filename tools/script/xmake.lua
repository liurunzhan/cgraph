set_project("cgraph")
set_version("0.0.0")

add_rules("mode.debug", "mode.release")

local cc = os.getenv("CC")
if (not cc or cc == "") and type(get_config) == "function" then
  cc = get_config("cc")
end
cc = cc or "cc"
local is_tcc = cc:find("tcc", 1, true) ~= nil

local common_flags = {
  "-std=c99",
  "-Wall",
  "-pedantic",
  "-fPIC",
  "-fgnu89-inline",
}
if not is_tcc then
  table.insert(common_flags, "-pedantic-errors")
end

local function configure_common()
  add_includedirs("include", "src/type")
  add_cflags(common_flags, {force = true})
  if is_mode("debug") then
    add_cflags("-g", "-DDEBUG", "-O0", {force = true})
  elseif is_mode("release") then
    add_cflags("-O2", {force = true})
  end
end

-- Discover C sources and tests at script evaluation time so adding or removing
-- files does not require editing this script.
local sources = os.files("src/**.c")
table.sort(sources)

local tests = {}
for _, file in ipairs(os.files("tests/**.c")) do
  tests[#tests + 1] = { name = path.basename(file), file = file }
end
table.sort(tests, function(a, b) return a.name < b.name end)

target("cgraph_static")
  set_kind("static")
  set_basename("cgraph")
  add_files(sources)
  configure_common()
target_end()

target("cgraph_shared")
  set_kind("shared")
  set_basename("cgraph")
  add_files(sources)
  configure_common()
  if not is_plat("windows") then
    add_links("m")
  end
target_end()

for _, test in ipairs(tests) do
  target("test_" .. test.name)
    set_kind("binary")
    set_basename(test.name)
    add_files(test.file)
    add_deps("cgraph_static")
    configure_common()
    if not is_plat("windows") then
      add_links("m")
    end
    if not is_tcc and not is_plat("windows") then
      add_ldflags("-static", {force = true})
    end
  target_end()
end
