#include <Engine/MST/Compiler.hpp>
#include <Engine/System/Logger.hpp>
#include <fstream>
#include <iostream>

using fsdi = fs::directory_iterator;

void Compiler::SetProject(fs::path const& _PathToProject, std::vector<fs::path> const& _IncludePaths, std::vector<fs::path> const& _LibPaths, std::vector<std::string> const& _Libs)
{
	PathToProject = _PathToProject.lexically_normal();

	IncludePaths.resize(_IncludePaths.size());
	LibPaths.resize(_LibPaths.size());

	for (size_t i = 0; i < _IncludePaths.size(); i++) {
		IncludePaths[i] = _IncludePaths[i].lexically_normal();
	}

	for (size_t i = 0; i < _LibPaths.size(); i++) {
		LibPaths[i] = _LibPaths[i].lexically_normal();
	}

	Libs = _Libs;
}

int Compiler::CreateReflection()
{
	std::ofstream file("command.bat");
	std::string str = "@echo off\n";
	str += "\"Engine\Bin\STool.exe\"";
	str += " \"";
	str += Normalize(PathToProject / "Components") ;
	str += "\" \"";
	str += Normalize(PathToProject / "Temp" / "Components") ;
	str += "\"";
	for (auto& u : IncludePaths) {
		str += " \"";
		str += Normalize(u) ;
		str += "\"";
	}

	file << str;
	file.close();
	int ret = std::system("command.bat");
	fs::remove("command.bat");

	return ret;
}

fs::path Compiler::CompileProject() {
	fs::path
		path_to_temp = PathToProject / "Temp",
		path_to_components = path_to_temp / "Components",
		path_to_temp_temp = path_to_temp / "Temp",
		path_to_binaries = PathToProject / "Binaries";


	if (!fs::exists(path_to_temp_temp)) {
		fs::create_directories(path_to_temp_temp);
	}
	if (!fs::exists(path_to_binaries)) {
		fs::create_directories(path_to_binaries);
	}
	if (!fs::exists(path_to_components)) {
		fs::create_directories(path_to_components);
	}

	Compiler::Compile();

	return path_to_binaries / "components.dll";
}

void Compiler::Compile()
{
	std::ofstream file("command.bat");
	std::string includes;
	std::string libs;
	std::string dynbase;
	std::string temp = (PathToProject / "Temp" / "Temp/" ).string();
	std::string out = (PathToProject / "Binaries" / "components.dll").string();
	std::string cpp_files = "\""+Normalize(PathToProject / "Temp" / "Components" / "*.cpp")+"\" ";

	// Здесь мы начнем собирать файлы рекурсивно
	for (const auto& entry : std::filesystem::recursive_directory_iterator(PathToProject / "Temp" / "Components")) {
		if (entry.is_directory()) {
			cpp_files += "\"" + Normalize(entry.path() / "*.cpp") + "\" ";
		}
	}

	auto include_paths = IncludePaths;
	auto lib_paths = LibPaths;
	auto dynamic_base = Libs;

	include_paths.push_back(VC_IncludePath);
	include_paths.push_back(WindowsSDK_IncludePath_ucrt);
	include_paths.push_back(WindowsSDK_IncludePath_um);
	include_paths.push_back(WindowsSDK_IncludePath_shared);

	lib_paths.push_back(VC_LibraryPath_x64);
	lib_paths.push_back(WindowsSDK_LibraryPath_um_x64);
	lib_paths.push_back(WindowsSDK_LibraryPath_ucrt_x64);

	dynamic_base.push_back("user32.lib");
	dynamic_base.push_back("shell32.lib");

	for (auto& u : include_paths) {
		includes += "/I\"";
		includes += u.string();
		includes += "\" ";
	}

	for (auto& u : lib_paths) {
		libs += "/LIBPATH:\"";
		libs += u.string();
		libs += "\" ";
	}

	for (auto& u : dynamic_base) {
		dynbase += "\"";
		dynbase += u;
		dynbase += "\" ";
	}

	std::string str;

	if (projConf == ProjConf::Release) 
	{
		str = format(R"(@echo off
"{}" /permissive- /LD /EHa /GS /GL /W3 /Gy /Zc:wchar_t /Zc:inline /Gm- /O2 /Ot /sdl /Fo"{}" /Gd /Oi /MD /MP /std:c++latest /FC /nologo {} {} {} /link /LTCG /NXCOMPAT /DYNAMICBASE /DLL /MACHINE:X64 /OPT:ICF /OPT:REF /MANIFESTUAC:"level='asInvoker' uiAccess='false'" {} /OUT:"{}")",
	ConsolePath, temp, includes, cpp_files, dynbase, libs, out);
	}
	else
	{
		str = format(R"(@echo off
"{}" /permissive- /LD /EHa /GS /W3 /Zc:wchar_t /Gm- /Od /RTC1 /Zi /Fo"{}" /Gd /MDd /MP /std:c++latest /FC /nologo {} {} {} /link /INCREMENTAL /NXCOMPAT /DYNAMICBASE /DLL /MACHINE:X64 /MANIFESTUAC:"level='asInvoker' uiAccess='false'" {} /OUT:"{}")",
	ConsolePath, temp, includes, cpp_files, dynbase, libs, out);

	}

	file << str;
	file.close();
	std::system("command.bat");

	std::string _out = (PathToProject / "Binaries").string();
	std::string c = R"(cd ")" + _out + R"(" & del "*.pdb" "*.ipdb" "*.iobj" "*.ilk")";
	
	std::system(c.c_str());
	fs::remove("command.bat");
	//fs::remove_all(temp);
}

void TestPath(std::string_view path) {
	if (!fs::exists(path)) {
		Logger::LogErr(std::string("Path doesn't exists ") + std::string(path));
		throw(std::exception());
	}
}

std::string TryGetNextFolder(std::string_view path) {
	TestPath(path);
	fs::directory_iterator it = fsdi(path);

	if (it._At_end()) {
		Logger::LogErr(std::string("Not found compiler in ") + std::string(path));
		throw(std::exception());
		return "";
	}
	return it->path().filename().string();
}

// Структура для хранения версии
struct MSVC_Version {
	int alpha{ 0 };
	int beta{ 0 };
	int gamma{ 0 };

	// Парсинг строки версии через sscanf
	static MSVC_Version parse(const std::string& version_str) {
		MSVC_Version v;
		int _ = sscanf_s(version_str.c_str(), "%d.%d.%d", &v.alpha, &v.beta, &v.gamma);
		return v;
	}

	// Функция для сравнения двух версий
	bool operator<(const MSVC_Version& other) const {
		if (alpha != other.alpha) return alpha < other.alpha;
		if (beta != other.beta) return beta < other.beta;
		return gamma < other.gamma;
	}

	// Преобразование версии обратно в строку
	std::string toString() const {
		return std::to_string(alpha) + "." + std::to_string(beta) + "." + std::to_string(gamma);
	}
};

std::string TryGetLastVersion(std::string_view path) {
	TestPath(path);
	fs::directory_iterator it = fsdi(path);

	if (it._At_end()) {
		Logger::LogErr(std::string("Not found compiler in ") + std::string(path));
		throw(std::exception());
		return "";
	}
	
	MSVC_Version last_vers, now_vers;
	for (auto& u : it) {
		now_vers = MSVC_Version::parse(u.path().filename().string());
		if (last_vers < now_vers) {
			last_vers = now_vers;
		}
	}

	return last_vers.toString();
}

const char Compiler::__init_function__() {
	std::string MSVC_Ver;
	std::string WinK_ver;

	VC_VersionPath = "external/visual-studio/";
	VC_VersionPath += TryGetNextFolder(VC_VersionPath) + '/'; // 2022 // поиск самого последнего года
	VC_VersionPath += TryGetNextFolder(VC_VersionPath) + '/'; // Community
	VC_VersionPath += "VC/Tools/MSVC/";
	VC_VersionPath += (MSVC_Ver = TryGetLastVersion(VC_VersionPath)) + '/';

	// Для логгера сделать покраску другим способом

	VC_LibraryPath_x64 = VC_VersionPath + "lib/x64/";
	VC_IncludePath = VC_VersionPath + "include/";
	ConsolePath = VC_VersionPath + "bin/Hostx64/x64/cl.exe";

	WindowsSDK = "external/local-path)/Windows Kits/10/";
 	WinK_ver = TryGetNextFolder(WindowsSDK+"Lib/");
	WindowsSDK_LibraryPath_um_x64 = WindowsSDK + "Lib/" + WinK_ver + "/um/x64/";
	WindowsSDK_LibraryPath_ucrt_x64 = WindowsSDK + "Lib/" + WinK_ver + "/ucrt/x64/";
	WindowsSDK_IncludePath_ucrt = WindowsSDK + "include/" + WinK_ver + "/ucrt/";
	WindowsSDK_IncludePath_um = WindowsSDK + "include/" + WinK_ver + "/um/";
	WindowsSDK_IncludePath_shared = WindowsSDK + "include/" + WinK_ver + "/shared/";

	TestPath(VC_IncludePath);
	TestPath(VC_LibraryPath_x64);
	TestPath(ConsolePath);
	TestPath(WindowsSDK_LibraryPath_um_x64);
	TestPath(WindowsSDK_LibraryPath_ucrt_x64);
	TestPath(WindowsSDK_IncludePath_ucrt);
	TestPath(WindowsSDK_IncludePath_um);
	TestPath(WindowsSDK_IncludePath_shared);

	Logger::LogInfo("MSVC version = " + MSVC_Ver);
	Logger::LogInfo("Windows kits version = " + WinK_ver);

	return 0;
};