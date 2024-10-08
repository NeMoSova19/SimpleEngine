#pragma once
#include <filesystem>
#include <vector>
#include <string>

namespace fs = std::filesystem;

#include <nlohmann/json.hpp>

class Compiler
{
public:

	enum class ProjConf : bool
	{
		Debug = false,
		Release = true
	};

	static void SetProject(fs::path const& _PathToProject, std::vector<fs::path> const& _IncludePaths, std::vector<fs::path> const& _LibPaths, std::vector<std::string> const& _Libs);
	static int CreateReflection();
	static fs::path CompileProject();
	static inline ProjConf projConf{ 
		#ifdef NDEBUG
			ProjConf::Release 
		#else
			ProjConf::Debug
		#endif
	};

private:
	static inline std::string Normalize(fs::path path) {
		return path.string();
	}
	static void Compile();

	static inline fs::path				PathToProject;
	static inline std::vector<fs::path> IncludePaths;
	static inline std::vector<fs::path> LibPaths;
	static inline std::vector<std::string> Libs;

	static inline std::string VC_VersionPath;
	static inline std::string VC_LibraryPath_x64;
	static inline std::string VC_IncludePath;
	static inline std::string ConsolePath;
	static inline std::string WindowsSDK;
	static inline std::string WindowsSDK_LibraryPath_um_x64;
	static inline std::string WindowsSDK_LibraryPath_ucrt_x64;
	static inline std::string WindowsSDK_IncludePath_ucrt;
	static inline std::string WindowsSDK_IncludePath_um;
	static inline std::string WindowsSDK_IncludePath_shared;

	static const char __init_function__();
	static inline char __init_variable__{ __init_function__() };
};