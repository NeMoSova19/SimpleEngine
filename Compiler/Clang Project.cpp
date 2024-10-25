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
#include <Engine/System/Logger.hpp>

bool runClangToolOnFiles(const std::string& sourcePaths, CompilationDatabase& Compilations) {
    ClangTool Tool(Compilations, sourcePaths);
    Logger::LogInfo("Start compile " + sourcePaths);
    try {
        Tool.run(newFrontendActionFactory<AnalyzeAndRewriteAction>().get());
    }
    catch (...) {
        return false;
    }
    Logger::LogInfo("End compile " + sourcePaths);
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
//    //argv[1] = "Projects/Project1/Components/";
//    //argv[2] = "Projects/Project1/Temp/Components/";
//    //argv[3] = "Engine/Includes/";
//
//    argv[1] = "external/local-path";
//    argv[2] = "external/local-path";
//    argv[3] = "Engine/Includes/";
//
//    if (argc < 3) {
//        std::cout << R"(Error!
//STool.exe "InputPath" "ExitPath" __VA_ARGS__ )";
//        return 1;
//    }
//
//    fs::path input_path(argv[1]);
//    fs::path output_path(argv[2]);
//
//    if (!fs::exists(input_path)) {
//        std::cout << "Error! \nInput path is incorrect ";
//        return 1;
//    }
//
//    if (fs::exists(output_path)) {
//        fs::remove_all(output_path);
//    }
//    fs::create_directories(output_path);
//
//    fs::copy(input_path, output_path, fs::copy_options::recursive);
//
//    std::vector<std::string> hpp_files;
//
//    for (auto& u : fs::recursive_directory_iterator(output_path)) {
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
//        Logger::LogErr("Error!\nSTool.exe \"InputPath\" \"ExitPath\" __VA_ARGS__");
//        return 1;
//    }
//
//    fs::path input_path(argv[1]);
//    fs::path output_path(argv[2]);
//
//
//    if (!fs::exists(input_path)) {
//        Logger::LogErr("Error! \nInput path is incorrect");
//        return 1;
//    }
//
//    if (fs::exists(output_path)) {
//        fs::remove_all(output_path);
//    }
//    fs::create_directories(output_path); 
//
//    fs::copy(input_path, output_path, fs::copy_options::recursive);
//
//    std::vector<std::string> hpp_files;
//
//    for (auto& u : std::filesystem::recursive_directory_iterator(output_path)) {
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
//    std::vector<std::string> sourcePaths = { hpp_files };
//    ClangTool Tool(Compilations, sourcePaths);
//
//    try
//    {
//        Tool.run(newFrontendActionFactory<AnalyzeAndRewriteAction>().get());
//    }
//    catch (const std::exception& e)
//    {
//        Logger::LogErr(e.what());
//        return 1;
//    }
//
//    UpdateCppFiles();
//
//    return 0;
//}






















#include <clang/Tooling/CommonOptionsParser.h>
#include <clang/Tooling/Tooling.h>
#include <clang/Rewrite/Core/Rewriter.h>
#include <clang/Frontend/FrontendActions.h>
#include <clang/Frontend/CompilerInstance.h>
#include <clang/Lex/Preprocessor.h>
#include <clang/Basic/Diagnostic.h>
#include <llvm/Support/raw_ostream.h>

using namespace clang;
using namespace clang::tooling;
using namespace llvm;

class MacroReplacer : public PPCallbacks {
public:
    explicit MacroReplacer(Rewriter& R) : TheRewriter(R) {}

    void MacroExpands(const Token& MacroNameTok, const MacroDefinition& MD, SourceRange Range, const MacroArgs* Args) override {
        StringRef MacroName = MacroNameTok.getIdentifierInfo()->getName();
        if (MacroName == "__MY_LINE__") {
            SourceLocation StartLoc = Range.getBegin();
            unsigned LineNumber = TheRewriter.getSourceMgr().getSpellingLineNumber(StartLoc);
            std::string ReplacementText = std::to_string(LineNumber);
            TheRewriter.ReplaceText(Range, ReplacementText);
            outs() << "Replaced macro __MY_LINE__ with line number: " << ReplacementText << "\n";
        }
    }

private:
    Rewriter& TheRewriter;
};

class MacroAction : public ASTFrontendAction {
public:
    void EndSourceFileAction() override {
        TheRewriter.getEditBuffer(TheRewriter.getSourceMgr().getMainFileID()).write(outs());
    }

    std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance& CI, StringRef) override {
        TheRewriter.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
        CI.getPreprocessor().addPPCallbacks(std::make_unique<MacroReplacer>(TheRewriter));
        return std::make_unique<ASTConsumer>();
    }

private:
    Rewriter TheRewriter;
};

int main(int argc, const char** argv) {
    // Используем CommonOptionsParser для обработки аргументов командной строки
    auto ExpectedParser = CommonOptionsParser::create(argc, argv, llvm::cl::getGeneralCategory());
    if (!ExpectedParser) {
        errs() << "Error creating CommonOptionsParser: " << toString(ExpectedParser.takeError()) << "\n";
        return 1;
    }

    CommonOptionsParser& OptionsParser = ExpectedParser.get();
    ClangTool Tool(OptionsParser.getCompilations(), OptionsParser.getSourcePathList());

    return Tool.run(newFrontendActionFactory<MacroAction>().get());
}

/*


#include "clang/AST/ASTConsumer.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/FrontendAction.h"
#include "clang/Tooling/Tooling.h"
#include "clang/Rewrite/Core/Rewriter.h"

using namespace clang;
using namespace clang::tooling;

class ClassNameMacroVisitor : public RecursiveASTVisitor<ClassNameMacroVisitor> {
public:
    explicit ClassNameMacroVisitor(Rewriter& R) : TheRewriter(R) {}

    bool VisitCXXRecordDecl(CXXRecordDecl* Declaration) {
        // Проверяем, является ли это определением класса
        if (Declaration->isThisDeclarationADefinition()) {
            // Получаем имя класса
            std::string ClassName = Declaration->getNameAsString();
            auto Loc = Declaration->getBeginLoc();
            auto& _sm = TheRewriter.getSourceMgr();

            clang::FullSourceLoc FullLoc(Loc, _sm);
            clang::PresumedLoc PLoc = FullLoc.getPresumedLoc();

            std::string path = PLoc.getFilename();
            uint32_t line = PLoc.getLine();
            uint32_t column = PLoc.getColumn();

            // Ищем использование макроса __CLASS_NAME__ внутри этого класса
            replaceMacroInFunction(Declaration, "__CLASS_NAME__", "\"" + ClassName + "\"");
            replaceMacroInFunction(Declaration, "__CLASS_LINE__", std::to_string(line));
            replaceMacroInFunction(Declaration, "__CLASS_VAR__", ClassName);
        }
        return true;
    }

private:
    void replaceMacroInFunction(CXXRecordDecl* FD, const std::string& macro, const std::string& replacedText) {

        std::string BodyStr = Lexer::getSourceText(
            CharSourceRange::getTokenRange(FD->getSourceRange()),
            TheRewriter.getSourceMgr(),
            TheRewriter.getLangOpts()
        ).str();


        // Заменяем __CLASS_NAME__ на имя класса
        size_t pos = BodyStr.find(macro);
        while (pos != std::string::npos) {
            TheRewriter.ReplaceText(
                FD->getBeginLoc().getLocWithOffset(pos),
                strlen(macro.c_str()),
                replacedText
            );
            pos = BodyStr.find(macro, pos + 1);
        }
    }

    Rewriter& TheRewriter;
};

class ClassNameMacroConsumer : public ASTConsumer {
public:
    explicit ClassNameMacroConsumer(Rewriter& R) : Visitor(R) {}

    void HandleTranslationUnit(ASTContext& Context) override {
        Visitor.TraverseDecl(Context.getTranslationUnitDecl());
    }

private:
    ClassNameMacroVisitor Visitor;
};

class ClassNameMacroAction : public ASTFrontendAction {
public:
    void EndSourceFileAction() override {
        TheRewriter.getEditBuffer(TheRewriter.getSourceMgr().getMainFileID()).write(llvm::outs());
    }

    std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance& CI, StringRef file) override {
        TheRewriter.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
        return std::make_unique<ClassNameMacroConsumer>(TheRewriter);
    }

private:
    Rewriter TheRewriter;
};

int main(int argc, const char** argv) {
    auto ExpectedParser = CommonOptionsParser::create(argc, argv, llvm::cl::getGeneralCategory());
    if (!ExpectedParser) {
        llvm::errs() << ExpectedParser.takeError();
        return 1;
    }
    CommonOptionsParser& OptionsParser = ExpectedParser.get();
    ClangTool Tool(OptionsParser.getCompilations(), OptionsParser.getSourcePathList());

    return Tool.run(newFrontendActionFactory<ClassNameMacroAction>().get());
}

*/