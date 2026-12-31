-- premake.lua

workspace "cgraph"
	configurations { "Debug", "Release" }

local cc = os.getenv("CC") or "cc"
local is_tcc = cc:match("tcc") ~= nil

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
	language "C"
	includedirs { "include", "src/type" }
	buildoptions(common_flags)
	filter "configurations:Debug"
		defines { "DEBUG" }
		symbols "On"
		optimize "Off"
		buildoptions { "-g", "-O0" }
	filter "configurations:Release"
		optimize "On"
		buildoptions { "-O2" }
	filter {}
end

-- Discover C sources/tests at generation time so adding or removing files
-- does not require editing this script.
local function discover_c_files(pattern)
	local list = os.matchfiles(pattern)
	table.sort(list)
	return list
end

local sources = discover_c_files("src/**.c")
local test_files = discover_c_files("tests/**.c")

project "cgraph_static"
	kind "StaticLib"
	language "C"
	targetdir "lib"
	targetname "cgraph"
	files(sources)
	configure_common()

project "cgraph_shared"
	kind "SharedLib"
	language "C"
	targetdir "lib"
	targetname "cgraph"
	files(sources)
	links { "m" }
	configure_common()

for _, file in ipairs(test_files) do
	local name = path.getbasename(file)
	project("test_" .. name)
		kind "ConsoleApp"
		language "C"
		targetdir "tests"
		targetname(name)
		files { file }
		links { "cgraph_static", "m" }
		configure_common()
		if not is_tcc then
			filter "system:linux"
				linkoptions { "-static" }
			filter {}
		end
end
