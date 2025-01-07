#include "Analysis.hpp"

int UpdateCppFiles() {
    
    for (auto& u : Analysis::classes) {
        //Logger::LogDbg(u.second.path + ' ' + u.second.name);
        if (!u.second.isRewrite) continue;
        //Logger::LogInfo("isRewrite");

        fs::path p(u.second.path);
        p.replace_extension("cpp");
        
        std::ofstream output(p.string(), std::ios_base::app);

        std::string ClassName = u.second.name;
        std::list<Analysis::Field> AllVariables;
        Analysis::GetVarsFromClass(AllVariables, ClassName);
        std::string GetFieldNames;
        for (auto& u : AllVariables) {
            GetFieldNames += "\t\t \"" + u.name + "\", \n";
        }
        auto GetInitializer = [](Analysis::Field& u) { if (u.isPointer || u.isReference) { if (u.isPointer && u.initializer.empty()) { return std::string("nullptr"); } return u.initializer; } else { return u.type + '(' + u.initializer + ')'; } };
        
        output << R"(

BasicClass* )" + ClassName + R"(::New() { return new )" + ClassName + R"((); }      
BasicClass* )" + ClassName + R"(::Copy() { return new )" + ClassName + R"((*this); }

std::string )" + ClassName + R"(::GetName() { return ")" + ClassName + R"("; }
size_t )" + ClassName + R"(::GetHash() { return typeid()" + ClassName + R"().hash_code(); }

void )" + ClassName + R"(::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
)";
        for (auto& u : AllVariables) {
            if (u.isConst) continue;
            output << "\t\t" << u.name << " = " << GetInitializer(u) << ";\n";
        }
        output << R"(
        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
)";
        for (auto& u : AllVariables) {
            if (u.isConst) continue;
            output << "\t\t" << "{ \"" << u.name << "\", [&]() { " << u.name << " = " << GetInitializer(u) << "; }},\n";
        }
        output << R"(
    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> )" + ClassName + R"(::GetFields()
{
    return 
	{
)";
        for (auto& u : AllVariables) {
            output << "\t\t" << "{ \"" << u.name << "\", SVariable(" << u.name << ")},\n";
        }
        output << R"(
    };
}
SVariable )" + ClassName + R"(::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
)";
        for (auto& u : AllVariables) {
            output << "\t\t" << "{ \"" << u.name << "\", [&]() { return SVariable(" << u.name << "); " << "}},\n";
        }
        output << R"(
    } [name] ();
}

std::vector<std::string> const& )" + ClassName + R"(::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
)";
        for (auto& u : AllVariables) {
            output << "\t\t" << "\"" << u.name << "\",\n";
        }
        output << R"(
    };
    return v;
}

bool )" + ClassName + R"(::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
)" + GetFieldNames + R"(  
    };
    return v.contains(name);
}



Json )" + ClassName + R"(::Serialize()
{
    return "";
}

void )" + ClassName + R"(::Deserialize(Json const& json)
{
}

)" + ClassName + R"(::_::_() {
    Bridge::componentTable[typeid()" + ClassName + R"().hash_code()].name = ")" + ClassName + R"(";
    Bridge::componentTable[typeid()" + ClassName + R"().hash_code()].variables = 
    {
)" + GetFieldNames + R"(  
    };
    Bridge::componentTable[typeid()" + ClassName + R"().hash_code()].get = []() { return std::make_shared<)" + ClassName + R"(>(); };
}
)" + ClassName + R"(::_::~_() {
    Bridge::componentTable.erase(typeid()" + ClassName + R"().hash_code());
}
)";

        output.close();
    }

    for (auto& u : Analysis::enums) {
        fs::path p(u.second.path);
        p.replace_extension("cpp");

        std::ofstream output(p.string(), std::ios_base::app);

        std::string normalizedName = u.second.name;
        for (auto& v : normalizedName) {
            if (v == ':') v = '_';
        }
        std::string type_id = "typeid(" + u.second.name + ").hash_code()";

        output << R"(
static inline struct __EnumInfoBase_)" + normalizedName + R"(
{
	__EnumInfoBase_)" + normalizedName + R"(()
	{
		Bridge::enumTable[)"+type_id+R"(].name = ")" + normalizedName + R"(";
		Bridge::enumTable[)" + type_id + R"(].GetKeyValueMap =
		{
)";
        for (auto& v : u.second.fields) {
            output << "\t\t\t{(size_t)" << u.second.name << "::" << v << ", \"" << v << "\"},\n";
        }
        output << R"(		};
		Bridge::enumTable[)" + type_id + R"(].GetValueKeyMap =
		{
)";
        for (auto& v : u.second.fields) {
            output << "\t\t\t{\"" << v << "\", (size_t)" << u.second.name << "::" << v << "}, \n";
        }
        output << R"(       };
	}
	~__EnumInfoBase_)" + normalizedName + R"(()
	{
		Bridge::enumTable.erase()" + type_id + R"();
	}
} __enumInfoBase_)" + normalizedName + R"(;
)";

        output.close();
    }
    return 0;
}

#include <future>
//#include <Engine/System/Logger.hpp>

bool runClangToolOnFiles(const std::string& sourcePaths, CompilationDatabase& Compilations) {
    ClangTool Tool(Compilations, sourcePaths);
    //Logger::LogInfo("Start compile " + sourcePaths);
    try {
        Tool.run(newFrontendActionFactory<AnalyzeAndRewriteAction>().get());
    }
    catch (...) {
        return false;
    }
    //Logger::LogInfo("End compile " + sourcePaths);
    return true;
}
//
//int main(int argc, const char** argv) {
//
//    setlocale(0, "ru");
//
//    argc = 4;
//    argv = new const char* [4];
//    argv[0] = "exe";
//    argv[1] = "Projects/Project1/Components/";
//    argv[2] = "Projects/Project1/Temp/Components/";
//    argv[3] = "Engine/Includes/";
//
//    if (argc < 3) {
//        std::cout << R"(Error!
//STool.exe "InputPath" "ExitPath" __VA_ARGS__ )";
//        return 1;
//    }
//
//    fs::path input_path(argv[1]);
//    //fs::path output_path(argv[2]);
//
//    if (!fs::exists(input_path)) {
//        std::cout << "Error! \nInput path is incorrect ";
//        return 1;
//    }
//
//    //if (fs::exists(output_path)) {
//    //    fs::remove_all(output_path);
//    //}
//    //fs::create_directories(output_path);
//
//    //fs::copy(input_path, output_path, fs::copy_options::recursive);
//
//    std::vector<std::string> hpp_files;
//
//    for (auto& u : fs::recursive_directory_iterator(input_path)) {
//        if (u.path().extension() == ".hpp") {
//            hpp_files.emplace_back(u.path().string());
//        }
//    }
//
//    std::vector<std::string> commandLineArgs = {
//        "-std=c++2c",
//        "-Wno-unused-value"
//    };
//
//    for (int i = 3; i < argc; i++) {
//        commandLineArgs.push_back("-I" + std::string(argv[i]));
//    }
//
//    FixedCompilationDatabase Compilations(".", commandLineArgs);
//
//    // Реализуем многопоточность
//    std::vector<std::future<bool>> futures;
//
//    for (auto& f : hpp_files) {
//        futures.push_back(std::async(std::launch::async, runClangToolOnFiles, std::ref(f), std::ref(Compilations)));
//    }
//
//    // Ждем завершения всех потоков
//    bool result = true;
//    for (auto& f : futures) {
//        result &= f.get();
//    }
//    if (!result) return 1;
//
//    UpdateCppFiles();  // Обновляем файлы после анализа
//
//    return 0;
//}






















int main(int argc, const char** argv) {

    setlocale(0, "ru");

    argc = 3;
    argv = new const char* [3];
    argv[0] = "exe";
    argv[1] = "Projects/Project1/Temp/Components/";
    argv[2] = "Engine/Includes";

    if (argc < 2) {
        //Logger::LogErr("Error!\nSTool.exe \"CompilePath\" __VA_ARGS__");
        return 1;
    }

    fs::path output_path(argv[1]);


    if (!fs::exists(output_path)) {
        //Logger::LogErr("Error! \nInput path is incorrect");
        return 1;
    }

    //if (fs::exists(output_path)) {
    //    fs::remove_all(output_path);
    //}
    //fs::create_directories(output_path); 

    //fs::copy(input_path, output_path, fs::copy_options::recursive);

    std::vector<std::string> hpp_files;
    std::vector<std::string> cpp_files;

    for (auto& u : std::filesystem::recursive_directory_iterator(output_path)) {
        if (u.path().extension() == ".hpp" || u.path().extension() == ".h") {
            hpp_files.emplace_back(u.path().string());
        }
        else if (u.path().extension() == ".cpp" || u.path().extension() == ".c") {
            cpp_files.emplace_back(u.path().string());
        }
    }

    std::vector<std::string> commandLineArgs = {
        "-std=c++2c",
        "-Wno-unused-value"
    };

    for (int i = 2; i < argc; i++) {
        commandLineArgs.push_back("-I" + std::string(argv[i]));
    }

    FixedCompilationDatabase Compilations(".", commandLineArgs);

    std::vector<std::string> sourcePaths = { cpp_files };
    ClangTool Tool(Compilations, sourcePaths);

    try
    {
        Tool.run(newFrontendActionFactory<AnalyzeAndRewriteAction>().get());
    }
    catch (const std::exception& e)
    {
        //Logger::LogErr(e.what());
        std::cout << e.what() << '\n';
        return 1;
    }

    UpdateCppFiles();

    return 0;
}